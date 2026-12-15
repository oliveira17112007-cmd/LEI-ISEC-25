

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <fcntl.h>
#include <sys/file.h>

#include "consts.h"
#include "config.h"
#include "tarifador.h"
#include "pedidos.h"

#define FICHEIRO_LOCK "/tmp/entrega_so_central.lock"

static volatile sig_atomic_t pedido_encerramento = 0;

static void handler_sigint(int sig) {
    (void) sig;
    pedido_encerramento = 1;
}

static int instalar_handler_sigint(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = handler_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    return sigaction(SIGINT, &sa, NULL);
}

static int ignorar_sigpipe(void) {
    struct sigaction sa;
    memset(&sa, 0, sizeof(sa));
    sa.sa_handler = SIG_IGN;
    sigemptyset(&sa.sa_mask);
    return sigaction(SIGPIPE, &sa, NULL);
}

static int obter_lock_instancia_unica(void) {
    int fd = open(FICHEIRO_LOCK, O_CREAT | O_RDWR, 0644);
    if (fd < 0) {
        perror("open");
        return -1;
    }
    if (flock(fd, LOCK_EX | LOCK_NB) < 0) {
        if (errno == EWOULDBLOCK) {
            fprintf(stderr, "central: ja existe uma instancia em execucao.\n");
        } else {
            perror("flock");
        }
        close(fd);
        return -1;
    }
    return fd;
}

static void libertar_lock_instancia_unica(int fd_lock) {
    if (fd_lock >= 0) {
        flock(fd_lock, LOCK_UN);
        close(fd_lock);
    }
}

static char buffer_entrada[TAM_LINHA_CMD];
static int  buffer_inicio = 0;
static int  buffer_fim = 0;

static int ler_linha_stdin(char *linha, size_t tamanho_max) {
    size_t pos = 0;
    for (;;) {
        while (buffer_inicio < buffer_fim) {
            char c = buffer_entrada[buffer_inicio++];
            if (c == '\n') {
                linha[pos] = '\0';
                return (int) pos;
            }
            if (pos + 1 < tamanho_max) {
                linha[pos++] = c;
            }
        }
        ssize_t n = read(STDIN_FILENO, buffer_entrada, sizeof(buffer_entrada));
        if (n < 0) {
            if (errno == EINTR) return -2;
            return -1;
        }
        if (n == 0) {
            if (pos > 0) { linha[pos] = '\0'; return (int) pos; }
            return 0;
        }
        buffer_inicio = 0;
        buffer_fim = (int) n;
    }
}

static void aparar_linha(char *linha) {
    size_t len = strlen(linha);
    while (len > 0 && (linha[len - 1] == '\n' || linha[len - 1] == '\r' ||
                        linha[len - 1] == ' ' || linha[len - 1] == '\t')) {
        linha[--len] = '\0';
    }
}

static void cmd_pedido(Tarifador *tarifador, GestorPedidos *gestor, const char *resto) {
    char origem[TAM_LOCAL];
    char destino[TAM_LOCAL];
    double peso;

    if (sscanf(resto, "%15s %15s %lf", origem, destino, &peso) != 3) {
        printf("Erro: uso correto e 'pedido <origem> <destino> <peso>'.\n");
        return;
    }
    if (peso <= 0) {
        printf("Erro: o peso tem de ser um valor positivo.\n");
        return;
    }

    double distancia_km, valor_euros;
    if (tarifador_consultar(tarifador, origem, destino, peso, &distancia_km, &valor_euros) != 0) {
        printf("Erro: falha na comunicacao com o tarifador.\n");
        return;
    }

    int id = gestor_pedidos_adicionar(gestor, origem, destino, peso, distancia_km, valor_euros);
    if (id < 0) {
        printf("Pedido tarifado (%.1f km, %.2f EUR) mas DESCARTADO: lista cheia.\n",
               distancia_km, valor_euros);
        return;
    }

    printf("Pedido #%d tarifado e registado 'por atribuir': %s -> %s, %.2f kg, "
           "%.1f km, %.2f EUR\n", id, origem, destino, peso, distancia_km, valor_euros);
}

static void encerrar_central(Tarifador *tarifador, int fd_lock) {
    printf("\nA encerrar a central...\n");
    tarifador_terminar(tarifador);
    libertar_lock_instancia_unica(fd_lock);
    printf("Central terminada de forma ordeira.\n");
}

static void processar_comando(char *linha, Tarifador *tarifador, GestorPedidos *gestor,
                               int *deve_encerrar) {
    aparar_linha(linha);
    if (linha[0] == '\0') return;

    char comando[32];
    int consumidos = 0;
    if (sscanf(linha, "%31s%n", comando, &consumidos) != 1) {
        printf("Comando desconhecido.\n");
        return;
    }
    char *resto = linha + consumidos;
    while (*resto == ' ' || *resto == '\t') resto++;

    if (strcmp(comando, "pedido") == 0) {
        cmd_pedido(tarifador, gestor, resto);
    } else if (strcmp(comando, "stats") == 0) {
        gestor_pedidos_imprimir_stats(gestor);
    } else if (strcmp(comando, "encerra") == 0) {
        *deve_encerrar = 1;
    } else {
        printf("Comando desconhecido ou parametros invalidos: \"%s\".\n", comando);
    }
}

int main(int argc, char *argv[]) {
    ConfigCentral cfg;
    config_definir_omissao(&cfg);
    if (config_ler_ambiente(&cfg) != 0) {
        fprintf(stderr, "central: configuracao invalida.\n");
        return EXIT_FAILURE;
    }
    if (config_processar_argumentos(&cfg, argc, argv) != 0) {
        fprintf(stderr, "central: argumentos invalidos.\n");
        return EXIT_FAILURE;
    }

    if (ignorar_sigpipe() < 0) {
        perror("sigaction(SIGPIPE)");
        return EXIT_FAILURE;
    }

    int fd_lock = obter_lock_instancia_unica();
    if (fd_lock < 0) {
        return EXIT_FAILURE;
    }

    config_imprimir(&cfg);

    Tarifador tarifador;
    if (tarifador_iniciar(&tarifador, cfg.bindir) != 0) {
        fprintf(stderr, "central: nao foi possivel lancar o tarifador.\n");
        libertar_lock_instancia_unica(fd_lock);
        return EXIT_FAILURE;
    }
    printf("Tarifador lancado com sucesso (pid=%d).\n", (int) tarifador.pid);

    if (instalar_handler_sigint() < 0) {
        perror("sigaction(SIGINT)");
        tarifador_terminar(&tarifador);
        libertar_lock_instancia_unica(fd_lock);
        return EXIT_FAILURE;
    }

    GestorPedidos gestor;
    gestor_pedidos_inicializar(&gestor);

    printf("\nCentral pronta. Comandos: pedido <origem> <destino> <peso> | stats | encerra\n\n");

    char linha[TAM_LINHA_CMD];
    int deve_encerrar = 0;

    while (!deve_encerrar && !pedido_encerramento) {
        printf("central> ");
        fflush(stdout);

        int n = ler_linha_stdin(linha, sizeof(linha));
        if (n == -2) continue;
        if (n < 0) { perror("read"); break; }
        if (n == 0) { printf("\nEntrada terminada (EOF). A encerrar...\n"); break; }

        processar_comando(linha, &tarifador, &gestor, &deve_encerrar);
    }

    encerrar_central(&tarifador, fd_lock);
    return EXIT_SUCCESS;
}
