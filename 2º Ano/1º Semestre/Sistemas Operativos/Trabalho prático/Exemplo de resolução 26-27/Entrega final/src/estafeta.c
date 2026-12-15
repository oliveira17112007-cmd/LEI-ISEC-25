#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <fcntl.h>
#include <pthread.h>
#include <signal.h>
#include <unistd.h>
#include <sys/select.h>
#include <sys/stat.h>

#include "config.h"
#include "mensagens.h"

static int fd_leitura; /* central -> estafeta */
static int fd_escrita; /* estafeta -> central */

/* Le o resto de uma mensagem de texto (o tipo ja foi lido). */
static int ler_texto(char *texto) {
    return read(fd_leitura, texto, TAM_TEXTO) == TAM_TEXTO;
}

/* Mostra o que chega da central. Quando a central termina, termina o programa.
 * Usa _exit porque a main pode estar presa no fgets. */
static void *thread_central(void *arg) {
    char tipo[TAM_TIPO_MSG];
    char texto[TAM_TEXTO];
    (void) arg;

    while (read(fd_leitura, tipo, sizeof(tipo)) == sizeof(tipo)) {
        if (strcmp(tipo, MSG_AVISO) == 0) {
            MsgAviso a;
            if (read(fd_leitura, (char *) &a + TAM_TIPO_MSG, sizeof(a) - TAM_TIPO_MSG)
                != sizeof(a) - TAM_TIPO_MSG) break;
            printf("[novo pedido %d] %s -> %s, %.1f kg, %.2f EUR, %d s para aceitar\n",
                   a.id, a.origem, a.destino, a.peso, a.valor, a.segundos);
        } else {
            if (!ler_texto(texto)) break;
            printf("%s\n", texto);
            if (strcmp(tipo, MSG_ENCERRA) == 0) _exit(0);
        }
    }
    /* read devolveu 0: a central fechou o pipe sem avisar */
    printf("A central desapareceu. A terminar.\n");
    _exit(1);
}

static void enviar_simples(const char *tipo) {
    MsgSimples msg;
    memset(&msg, 0, sizeof(msg));
    strcpy(msg.tipo, tipo);
    write(fd_escrita, &msg, sizeof(msg));
}

static void enviar_aceita(int id) {
    MsgAceita msg;
    memset(&msg, 0, sizeof(msg));
    strcpy(msg.tipo, MSG_ACEITA);
    msg.id = id;
    write(fd_escrita, &msg, sizeof(msg));
}

/* Cria os dois pipes, regista-se na central e espera pela resposta.
 * Devolve 0 se foi aceite. */
static int registar(const char *username, const char *central_pipe) {
    MsgRegisto reg;
    char tipo[TAM_TIPO_MSG], texto[TAM_TEXTO];

    /* Com O_NONBLOCK, o open falha logo se a central nao estiver a correr. */
    int fd_central = open(central_pipe, O_WRONLY | O_NONBLOCK);
    if (fd_central < 0) {
        fprintf(stderr, "estafeta: a central nao esta em funcionamento.\n");
        return -1;
    }

    memset(&reg, 0, sizeof(reg));
    strcpy(reg.tipo, MSG_REGISTO);
    strcpy(reg.username, username);
    sprintf(reg.pipe_para_estafeta, "/tmp/estafeta_%d_le", (int) getpid());
    sprintf(reg.pipe_para_central, "/tmp/estafeta_%d_escreve", (int) getpid());

    if ((mkfifo(reg.pipe_para_estafeta, 0600) < 0 && errno != EEXIST) ||
        (mkfifo(reg.pipe_para_central, 0600) < 0 && errno != EEXIST)) {
        perror("mkfifo");
        unlink(reg.pipe_para_estafeta);
        return -1;
    }

    /* Abrir so para leitura bloqueava ate a central abrir o outro lado. Com o
     * fd_tmp (leitura e escrita) ja ha um escritor e nao bloqueia. */
    int fd_tmp = open(reg.pipe_para_estafeta, O_RDWR);
    fd_leitura = open(reg.pipe_para_estafeta, O_RDONLY);
    fd_escrita = open(reg.pipe_para_central, O_RDWR);

    write(fd_central, &reg, sizeof(reg));
    close(fd_central);

    /* Espera pela resposta, mas nao para sempre: a central pode ter terminado agora. */
    fd_set fds;
    struct timeval espera = { ESPERA_REGISTO, 0 };
    FD_ZERO(&fds);
    FD_SET(fd_leitura, &fds);
    if (select(fd_leitura + 1, &fds, NULL, NULL, &espera) <= 0) {
        fprintf(stderr, "estafeta: a central nao respondeu.\n");
        unlink(reg.pipe_para_estafeta);
        unlink(reg.pipe_para_central);
        return -1;
    }

    /* A central ja abriu os pipes (e apagou os nomes). Sem o fd_tmp, ela passa a
     * ser o unico escritor: quando terminar, o nosso read devolve 0. */
    close(fd_tmp);

    if (read(fd_leitura, tipo, sizeof(tipo)) != sizeof(tipo) || !ler_texto(texto)) return -1;
    printf("%s\n", texto);
    return strcmp(tipo, MSG_REG_OK) == 0 ? 0 : -1;
}

int main(int argc, char *argv[]) {
    char linha[TAM_LINHA_CMD], cmd[TAM_LINHA_CMD], param[TAM_LINHA_CMD], extra;
    pthread_t t;

    if (argc != 2 || argv[1][0] == '\0' || strlen(argv[1]) >= TAM_USERNAME) {
        fprintf(stderr, "uso: %s <username>   (ate %d carateres)\n", argv[0], TAM_USERNAME - 1);
        return 1;
    }
    char *central_pipe = getenv("CENTRAL_PIPE");
    if (central_pipe == NULL) {
        fprintf(stderr, "estafeta: falta a variavel CENTRAL_PIPE.\n");
        return 1;
    }

    setbuf(stdout, NULL);     /* mostrar tudo de imediato */
    signal(SIGPIPE, SIG_IGN); /* a central pode desaparecer a meio de um write */

    if (registar(argv[1], central_pipe) != 0) return 1;
    printf("Comandos: aceita <id> | entregue | estado | ganhos | sai\n");

    if (pthread_create(&t, NULL, thread_central, NULL) != 0) {
        fprintf(stderr, "estafeta: erro ao criar a thread.\n");
        return 1;
    }

    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        /* n = numero de palavras; "extra" apanha parametros a mais */
        int n = sscanf(linha, "%s %s %c", cmd, param, &extra);
        if (n < 1) continue; /* linha vazia */

        if (strcmp(cmd, "aceita") == 0 && n == 2 && ler_positivo(param) > 0) {
            enviar_aceita(ler_positivo(param));
        } else if (strcmp(cmd, "entregue") == 0 && n == 1) {
            enviar_simples(MSG_ENTREGUE);
        } else if (strcmp(cmd, "estado") == 0 && n == 1) {
            enviar_simples(MSG_ESTADO);
        } else if (strcmp(cmd, "ganhos") == 0 && n == 1) {
            enviar_simples(MSG_GANHOS);
        } else if (strcmp(cmd, "sai") == 0 && n == 1) {
            break;
        } else {
            printf("Comando desconhecido ou parametros invalidos.\n");
        }
    }

    /* "sai" ou Ctrl+D: a central confirma com "Encerra" e a thread termina o programa. */
    enviar_simples(MSG_SAI);
    pthread_join(t, NULL);
    return 0;
}
