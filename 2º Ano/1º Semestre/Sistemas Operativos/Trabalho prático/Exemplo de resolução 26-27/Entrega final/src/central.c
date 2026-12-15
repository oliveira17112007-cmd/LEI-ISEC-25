#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
#include <sys/file.h>
#include <sys/stat.h>

#include "consts.h"
#include "config.h"
#include "mensagens.h"
#include "pedidos.h"
#include "tarifador.h"

#define FICHEIRO_LOCK "/tmp/entrega_so_central.lock"

typedef struct {
    int ligado;
    char nome[TAM_USERNAME];
    int fd;          /* pipe central -> estafeta */
    Pedido *entrega; /* entrega em curso; NULL = livre */
    int entregas;
    double ganhos;
} Estafeta;

/* Estado da central, partilhado pelas threads: so se usa com o mutex fechado. */
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static ConfigCentral cfg;
static Tarifador tarifador;
static GestorPedidos gestor;
static Estafeta estafetas[LIMITE_MAX_ESTAFETAS];

static int fd_central;      /* named pipe da central */
static int pipe_encerra[2]; /* pipe anonimo: um byte aqui acorda a main para encerrar */

/* ---------- Auxiliares ---------- */

static void pedir_encerramento(void) {
    write(pipe_encerra[1], "x", 1);
}

static void handler_sigint(int sig) {
    (void) sig;
    pedir_encerramento(); /* so faz um write, que e permitido num handler */
}

static int lancar_thread(void *(*funcao)(void *), void *arg) {
    pthread_t t;
    if (pthread_create(&t, NULL, funcao, arg) != 0) {
        printf("Erro: nao foi possivel criar uma thread.\n");
        return -1;
    }
    pthread_detach(t); /* ninguem vai fazer join */
    return 0;
}

static void enviar_texto(int fd, const char *tipo, const char *texto) {
    MsgTexto msg;
    memset(&msg, 0, sizeof(msg));
    strcpy(msg.tipo, tipo);
    strcpy(msg.texto, texto);
    write(fd, &msg, sizeof(msg));
}

static void enviar_aviso(int fd, const Pedido *p) {
    MsgAviso msg;
    memset(&msg, 0, sizeof(msg));
    strcpy(msg.tipo, MSG_AVISO);
    msg.id = p->id;
    strcpy(msg.origem, p->origem);
    strcpy(msg.destino, p->destino);
    msg.peso = p->peso;
    msg.valor = p->valor;
    msg.segundos = p->fim - time(NULL);
    write(fd, &msg, sizeof(msg));
}

/* ---------- Pedidos ---------- */

/* Uma thread por anuncio: dorme ate ao fim do prazo e ve se o pedido continua por
 * atribuir. Se o prazo entretanto mudou (estafeta que saiu), volta a dormir. */
static void *thread_prazo(void *arg) {
    Pedido *p = arg;

    pthread_mutex_lock(&mutex);
    while (p->estado == ESTADO_POR_ATRIBUIR) {
        int falta = p->fim - time(NULL);
        if (falta <= 0) {
            p->estado = ESTADO_EXPIRADO;
            gestor.stats.expirados++;
            printf("Pedido %d expirou.\n", p->id);
        } else {
            pthread_mutex_unlock(&mutex);
            sleep(falta);
            pthread_mutex_lock(&mutex);
        }
    }
    pthread_mutex_unlock(&mutex);
    return NULL;
}

/* Daqui ate thread_estafeta, as funcoes sao chamadas com o mutex ja fechado. */

static void anunciar(Pedido *p) {
    int n = 0;
    for (int i = 0; i < LIMITE_MAX_ESTAFETAS; i++) {
        if (estafetas[i].ligado && estafetas[i].entrega == NULL) {
            enviar_aviso(estafetas[i].fd, p);
            n++;
        }
    }
    printf("Pedido %d anunciado a %d estafeta(s).\n", p->id, n);
    lancar_thread(thread_prazo, p);
}

static void novo_pedido(int id, const char *origem, const char *destino, double peso) {
    double distancia, valor;

    gestor.stats.recebidos++;
    if (pedidos_por_atribuir(&gestor) >= LIMITE_MAX_PEDIDOS_POR_ATRIBUIR) {
        printf("Pedido %d descartado: ja existem %d por atribuir.\n",
               id, LIMITE_MAX_PEDIDOS_POR_ATRIBUIR);
        return;
    }
    Pedido *p = pedidos_procurar(&gestor, id);
    if (p != NULL && pedido_ativo(p)) {
        printf("Pedido %d descartado: ja existe um pedido ativo com esse id.\n", id);
        return;
    }
    if (tarifador_consultar(&tarifador, origem, destino, peso, &distancia, &valor) != 0) {
        printf("Pedido %d descartado: falha na comunicacao com o tarifador.\n", id);
        return;
    }
    printf("Pedido %d recebido: %s -> %s, %.1f kg, %.1f km, %.2f EUR\n",
           id, origem, destino, peso, distancia, valor);
    anunciar(pedidos_adicionar(&gestor, id, origem, destino, peso, valor, cfg.prazo_aceitacao));
}

/* ---------- Estafetas ---------- */

/* Responde ao estafeta. Devolve NULL se ele nao puder entrar. */
static Estafeta *registar_estafeta(const char *nome, int fd) {
    Estafeta *e = NULL;
    int ligados = 0;

    for (int i = 0; i < LIMITE_MAX_ESTAFETAS; i++) {
        if (!estafetas[i].ligado) {
            e = &estafetas[i]; /* posicao livre */
        } else if (strcmp(estafetas[i].nome, nome) == 0) {
            enviar_texto(fd, MSG_REG_ERRO, "Ja existe um estafeta com esse nome.");
            return NULL;
        } else {
            ligados++;
        }
    }
    if (ligados >= cfg.max_estafetas) {
        enviar_texto(fd, MSG_REG_ERRO, "Numero maximo de estafetas atingido.");
        return NULL;
    }

    memset(e, 0, sizeof(*e));
    e->ligado = 1;
    strcpy(e->nome, nome);
    e->fd = fd;
    printf("Estafeta %s entrou.\n", nome);
    enviar_texto(fd, MSG_REG_OK, "Ligado a central.");

    for (int i = 0; i < MAX_PEDIDOS; i++) {
        if (gestor.lista[i].estado == ESTADO_POR_ATRIBUIR) enviar_aviso(fd, &gestor.lista[i]);
    }
    return e;
}

static void tratar_aceita(Estafeta *e, int id) {
    char texto[TAM_TEXTO];
    Pedido *p = pedidos_procurar(&gestor, id);

    if (e->entrega != NULL) {
        snprintf(texto, sizeof(texto), "Nao pode aceitar: tem a entrega %d em curso.", e->entrega->id);
    } else if (p == NULL) {
        snprintf(texto, sizeof(texto), "O pedido %d nao existe.", id);
    } else if (p->estado == ESTADO_EXPIRADO) {
        snprintf(texto, sizeof(texto), "O pedido %d expirou.", id);
    } else if (p->estado != ESTADO_POR_ATRIBUIR) {
        snprintf(texto, sizeof(texto), "O pedido %d ja foi atribuido.", id);
    } else {
        p->estado = ESTADO_EM_CURSO;
        p->restante = p->fim - time(NULL);
        e->entrega = p;
        gestor.stats.atribuidos++;
        printf("Pedido %d atribuido a %s.\n", id, e->nome);
        snprintf(texto, sizeof(texto), "O pedido %d e seu: %s -> %s.", id, p->origem, p->destino);
    }
    enviar_texto(e->fd, MSG_RESPOSTA, texto);
}

static void tratar_entregue(Estafeta *e) {
    char texto[TAM_TEXTO];
    Pedido *p = e->entrega;

    if (p == NULL) {
        enviar_texto(e->fd, MSG_RESPOSTA, "Nao tem nenhuma entrega em curso.");
        return;
    }
    p->estado = ESTADO_CONCLUIDO;
    e->entrega = NULL;
    e->entregas++;
    e->ganhos += p->valor;
    gestor.stats.concluidos++;
    gestor.stats.valor_total += p->valor;
    printf("Pedido %d entregue por %s.\n", p->id, e->nome);
    snprintf(texto, sizeof(texto), "Entrega %d concluida: ganhou %.2f EUR.", p->id, p->valor);
    enviar_texto(e->fd, MSG_RESPOSTA, texto);
}

static void tratar_estado(Estafeta *e) {
    char texto[TAM_TEXTO] = "Livre.";
    Pedido *p = e->entrega;

    if (p != NULL) {
        snprintf(texto, sizeof(texto), "Ocupado com o pedido %d: %s -> %s, %.1f kg, %.2f EUR.",
                 p->id, p->origem, p->destino, p->peso, p->valor);
    }
    enviar_texto(e->fd, MSG_RESPOSTA, texto);
}

static void tratar_ganhos(Estafeta *e) {
    char texto[TAM_TEXTO];
    snprintf(texto, sizeof(texto), "%d entrega(s) concluida(s), %.2f EUR.", e->entregas, e->ganhos);
    enviar_texto(e->fd, MSG_RESPOSTA, texto);
}

/* saiu = 1: usou o comando "sai"; saiu = 0: desapareceu sem avisar. */
static void remover_estafeta(Estafeta *e, int saiu) {
    Pedido *p = e->entrega;

    printf("Estafeta %s %s.\n", e->nome, saiu ? "saiu" : "desapareceu");
    if (saiu) enviar_texto(e->fd, MSG_ENCERRA, "Saiu do sistema.");
    e->ligado = 0;
    close(e->fd);

    if (p != NULL && saiu) {
        p->estado = ESTADO_POR_ATRIBUIR;
        p->fim = time(NULL) + p->restante; /* o prazo continua onde estava */
        anunciar(p);
    } else if (p != NULL) {
        p->estado = ESTADO_PERDIDO;
        gestor.stats.perdidos++;
        printf("Pedido %d perdido.\n", p->id);
    }
}

/* Uma thread por estafeta: trata o registo e depois le os comandos dele. */
static void *thread_estafeta(void *arg) {
    MsgRegisto reg = *(MsgRegisto *) arg;
    char tipo[TAM_TIPO_MSG];
    int id = 0, saiu = 0;
    free(arg);

    /* O estafeta ja abriu os seus lados. Com O_NONBLOCK, se ele entretanto morreu o
     * open falha, e se nunca ler as mensagens o write falha em vez de prender a central.
     * O fd_tmp garante que abrir para leitura nao bloqueia; ao fecha-lo, o estafeta
     * fica como unico escritor e, se morrer, o nosso read devolve 0. */
    int fd_escrita = open(reg.pipe_para_estafeta, O_WRONLY | O_NONBLOCK);
    int fd_tmp = open(reg.pipe_para_central, O_RDWR);
    int fd_leitura = open(reg.pipe_para_central, O_RDONLY);
    close(fd_tmp);

    /* Com os pipes abertos os nomes ja nao sao precisos: assim nunca ficam em /tmp. */
    unlink(reg.pipe_para_estafeta);
    unlink(reg.pipe_para_central);

    Estafeta *e = NULL;
    if (fd_escrita >= 0 && fd_leitura >= 0) {
        pthread_mutex_lock(&mutex);
        e = registar_estafeta(reg.username, fd_escrita);
        pthread_mutex_unlock(&mutex);
    }
    if (e == NULL) {
        close(fd_escrita);
        close(fd_leitura);
        return NULL;
    }

    while (!saiu && read(fd_leitura, tipo, sizeof(tipo)) == sizeof(tipo)) {
        if (strcmp(tipo, MSG_ACEITA) == 0) read(fd_leitura, &id, sizeof(id));

        pthread_mutex_lock(&mutex);
        if (strcmp(tipo, MSG_ACEITA) == 0) tratar_aceita(e, id);
        else if (strcmp(tipo, MSG_ENTREGUE) == 0) tratar_entregue(e);
        else if (strcmp(tipo, MSG_ESTADO) == 0) tratar_estado(e);
        else if (strcmp(tipo, MSG_GANHOS) == 0) tratar_ganhos(e);
        else if (strcmp(tipo, MSG_SAI) == 0) saiu = 1;
        pthread_mutex_unlock(&mutex);
    }

    pthread_mutex_lock(&mutex);
    remover_estafeta(e, saiu);
    pthread_mutex_unlock(&mutex);
    close(fd_leitura);
    return NULL;
}

/* ---------- Named pipe da central: pedidos e registos ---------- */

static void *thread_pipe(void *arg) {
    char tipo[TAM_TIPO_MSG + 1];
    (void) arg;

    for (;;) {
        memset(tipo, 0, sizeof(tipo));
        if (read(fd_central, tipo, TAM_TIPO_MSG) != TAM_TIPO_MSG) continue; /* lixo */

        if (strcmp(tipo, MSG_PEDIDO) == 0) {
            char corpo[TAM_CORPO_PEDIDO + 1] = "";
            char origem[TAM_LOCAL], destino[TAM_LOCAL];
            int id;
            double peso;

            read(fd_central, corpo, TAM_CORPO_PEDIDO);
            if (sscanf(corpo, "%d %15s %15s %lf", &id, origem, destino, &peso) != 4 ||
                !(peso > 0 && peso <= PESO_MAX)) {
                printf("Pedido invalido ignorado.\n");
                continue;
            }
            pthread_mutex_lock(&mutex);
            novo_pedido(id, origem, destino, peso);
            pthread_mutex_unlock(&mutex);

        } else if (strcmp(tipo, MSG_REGISTO) == 0) {
            MsgRegisto *reg = malloc(sizeof(*reg)); /* a thread faz o free */
            if (reg == NULL) continue;
            read(fd_central, (char *) reg + TAM_TIPO_MSG, sizeof(*reg) - TAM_TIPO_MSG);
            if (lancar_thread(thread_estafeta, reg) != 0) free(reg);

        } else {
            printf("Mensagem de tipo desconhecido ignorada.\n");
        }
    }
    return NULL;
}

/* ---------- Consola do administrador (chamadas com o mutex ja fechado) ---------- */

static void cmd_pedido(const char *origem, const char *destino, const char *texto_peso) {
    double peso;
    char lixo;

    if (strlen(origem) >= TAM_LOCAL || strlen(destino) >= TAM_LOCAL) {
        printf("Erro: origem e destino tem no maximo %d carateres.\n", TAM_LOCAL - 1);
        return;
    }
    /* Se "lixo" for lido, havia algo depois do numero (ex.: 2.4xyz). */
    if (sscanf(texto_peso, "%lf%c", &peso, &lixo) != 1 || !(peso > 0 && peso <= PESO_MAX)) {
        printf("Erro: o peso tem de ser um numero positivo, ate %d kg.\n", PESO_MAX);
        return;
    }
    novo_pedido(++gestor.ultimo_id, origem, destino, peso);
}

static void cmd_estafetas(void) {
    int n = 0;
    for (int i = 0; i < LIMITE_MAX_ESTAFETAS; i++) {
        Estafeta *e = &estafetas[i];
        if (!e->ligado) continue;
        n++;
        printf("  %s: %s, %d entrega(s), %.2f EUR\n", e->nome,
               e->entrega == NULL ? "livre" : "ocupado", e->entregas, e->ganhos);
    }
    printf("Total: %d estafeta(s) ligado(s).\n", n);
}

static void cmd_pedidos(void) {
    printf("Por atribuir:\n");
    for (int i = 0; i < MAX_PEDIDOS; i++) {
        Pedido *p = &gestor.lista[i];
        if (p->estado == ESTADO_POR_ATRIBUIR) {
            printf("  %d: %s -> %s, expira em %d s\n",
                   p->id, p->origem, p->destino, (int) (p->fim - time(NULL)));
        }
    }
    printf("Em curso:\n");
    for (int i = 0; i < LIMITE_MAX_ESTAFETAS; i++) {
        Pedido *p = estafetas[i].entrega;
        if (estafetas[i].ligado && p != NULL) {
            printf("  %d: %s -> %s, com %s\n", p->id, p->origem, p->destino, estafetas[i].nome);
        }
    }
}

static void cmd_stats(void) {
    printf("Pedidos recebidos:  %d\n", gestor.stats.recebidos);
    printf("Pedidos atribuidos: %d\n", gestor.stats.atribuidos);
    printf("Pedidos concluidos: %d\n", gestor.stats.concluidos);
    printf("Pedidos expirados:  %d\n", gestor.stats.expirados);
    printf("Pedidos perdidos:   %d\n", gestor.stats.perdidos);
    printf("Valor total:        %.2f EUR\n", gestor.stats.valor_total);
}

static void *thread_consola(void *arg) {
    char linha[TAM_LINHA_CMD];
    char cmd[TAM_LINHA_CMD], p1[TAM_LINHA_CMD], p2[TAM_LINHA_CMD], p3[TAM_LINHA_CMD], extra;
    (void) arg;

    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        /* n = numero de palavras; "extra" apanha parametros a mais */
        int n = sscanf(linha, "%s %s %s %s %c", cmd, p1, p2, p3, &extra);
        if (n < 1) continue; /* linha vazia */
        if (strcmp(cmd, "encerra") == 0 && n == 1) break;

        pthread_mutex_lock(&mutex);
        if (strcmp(cmd, "pedido") == 0 && n == 4) {
            cmd_pedido(p1, p2, p3);
        } else if (strcmp(cmd, "estafetas") == 0 && n == 1) {
            cmd_estafetas();
        } else if (strcmp(cmd, "pedidos") == 0 && n == 1) {
            cmd_pedidos();
        } else if (strcmp(cmd, "stats") == 0 && n == 1) {
            cmd_stats();
        } else if (strcmp(cmd, "prazo") == 0 && n == 2 && ler_positivo(p1) > 0) {
            cfg.prazo_aceitacao = ler_positivo(p1);
            printf("Prazo dos proximos pedidos: %d s.\n", cfg.prazo_aceitacao);
        } else {
            printf("Comando desconhecido ou parametros invalidos.\n");
        }
        pthread_mutex_unlock(&mutex);
    }
    pedir_encerramento(); /* "encerra" ou fim do stdin */
    return NULL;
}

/* ---------- Arranque e encerramento ---------- */

/* Devolve o descritor do ficheiro bloqueado, ou -1 se ja houver outra central. */
static int obter_lock(void) {
    int fd = open(FICHEIRO_LOCK, O_CREAT | O_RDWR, 0600);
    if (fd < 0) {
        perror("open");
        return -1;
    }
    if (flock(fd, LOCK_EX | LOCK_NB) < 0) {
        fprintf(stderr, "central: ja existe uma instancia em execucao.\n");
        close(fd);
        return -1;
    }
    return fd;
}

static void libertar_lock(int fd) {
    unlink(FICHEIRO_LOCK);
    close(fd);
}

static int criar_pipe_central(void) {
    if (mkfifo(cfg.central_pipe, 0600) == 0) return 0;
    if (errno != EEXIST) {
        perror(cfg.central_pipe);
        return -1;
    }
    /* Ja existe. Se for um pipe sem leitores (ENXIO), ficou de uma central que foi
     * morta e pode ser reutilizado. Se o open resultar, esta em uso ou e um ficheiro. */
    int fd = open(cfg.central_pipe, O_WRONLY | O_NONBLOCK);
    if (fd < 0 && errno == ENXIO) return 0;
    close(fd);
    fprintf(stderr, "central: %s ja esta em uso ou nao e um named pipe.\n", cfg.central_pipe);
    return -1;
}

int main(int argc, char *argv[]) {
    char c;

    if (config_ler(&cfg, argc, argv) != 0) return EXIT_FAILURE;

    setbuf(stdout, NULL);     /* mostrar tudo de imediato */
    signal(SIGPIPE, SIG_IGN); /* escrever para quem morreu da erro em vez de matar a central */

    if (pipe(pipe_encerra) < 0) {
        perror("pipe");
        return EXIT_FAILURE;
    }
    /* SA_RESTART: o Ctrl+C nao interrompe as leituras das threads. */
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handler_sigint;
    sa.sa_flags = SA_RESTART;
    sigaction(SIGINT, &sa, NULL);

    int fd_lock = obter_lock();
    if (fd_lock < 0) return EXIT_FAILURE;

    if (criar_pipe_central() != 0) {
        libertar_lock(fd_lock);
        return EXIT_FAILURE;
    }
    if (tarifador_iniciar(&tarifador, cfg.bindir) != 0) {
        fprintf(stderr, "central: nao foi possivel lancar o tarifador.\n");
        unlink(cfg.central_pipe);
        libertar_lock(fd_lock);
        return EXIT_FAILURE;
    }

    /* Leitura e escrita: o open nao bloqueia, e o read nao devolve 0 quando nao ha geradores. */
    fd_central = open(cfg.central_pipe, O_RDWR);

    printf("Central pronta (max. estafetas: %d, prazo: %d s, pipe: %s)\n",
           cfg.max_estafetas, cfg.prazo_aceitacao, cfg.central_pipe);
    printf("Comandos: estafetas | pedidos | stats | prazo <n> | "
           "pedido <origem> <destino> <peso> | encerra\n");

    if (fd_central < 0 || lancar_thread(thread_pipe, NULL) != 0 ||
        lancar_thread(thread_consola, NULL) != 0) {
        pedir_encerramento();
    }

    /* A main fica aqui ate alguem pedir o encerramento. */
    read(pipe_encerra[0], &c, 1);

    /* O mutex nao volta a ser aberto: mais nenhuma thread mexe em nada. */
    pthread_mutex_lock(&mutex);
    printf("A encerrar a central...\n");
    for (int i = 0; i < LIMITE_MAX_ESTAFETAS; i++) {
        if (estafetas[i].ligado) enviar_texto(estafetas[i].fd, MSG_ENCERRA, "A central encerrou.");
    }
    tarifador_terminar(&tarifador);
    unlink(cfg.central_pipe);
    libertar_lock(fd_lock);

    /* _exit e nao return: a thread da consola pode estar presa no fgets. */
    _exit(EXIT_SUCCESS);
}
