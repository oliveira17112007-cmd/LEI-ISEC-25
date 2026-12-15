#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <fcntl.h>
#include <signal.h>
#include <unistd.h>

#include "config.h"
#include "mensagens.h"

#define ID_MAX     1000000 /* para id * 1000 caber num int */
#define NUM_LOCAIS 8

static const char *locais[NUM_LOCAIS] = {
    "isec", "estadio", "farmacia", "restaurante", "hospital", "estacao", "mercado", "biblioteca"
};

int main(int argc, char *argv[]) {
    int meu_id = -1, min = OMISSAO_INTMIN, max = OMISSAO_INTMAX;
    char *v;

    if (argc == 2) meu_id = ler_positivo(argv[1]);
    if (meu_id < 1 || meu_id > ID_MAX) {
        fprintf(stderr, "uso: %s <o-meu-id>   (inteiro entre 1 e %d)\n", argv[0], ID_MAX);
        return 1;
    }
    if ((v = getenv("INTMIN")) != NULL) min = ler_positivo(v);
    if ((v = getenv("INTMAX")) != NULL) max = ler_positivo(v);
    if (min < 1 || max < min) {
        fprintf(stderr, "gerador: INTMIN e INTMAX tem de ser positivos, com INTMIN <= INTMAX.\n");
        return 1;
    }
    if ((v = getenv("CENTRAL_PIPE")) == NULL) {
        fprintf(stderr, "gerador: falta a variavel CENTRAL_PIPE.\n");
        return 1;
    }

    /* Com O_NONBLOCK, o open falha logo se ninguem tiver o pipe aberto para leitura. */
    int fd = open(v, O_WRONLY | O_NONBLOCK);
    if (fd < 0) {
        fprintf(stderr, "gerador: a central nao esta em funcionamento.\n");
        return 1;
    }

    /* Passa a background: o pai termina e liberta a consola. */
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return 1;
    }
    if (pid > 0) {
        printf("gerador %d a correr em background (pid %d)\n", meu_id, (int) pid);
        return 0;
    }

    signal(SIGPIPE, SIG_IGN); /* se a central desaparecer, o write da erro */
    srand(time(NULL) + getpid());

    for (int n = 1; ; n++) {
        int origem = rand() % NUM_LOCAIS;
        int destino = (origem + 1 + rand() % (NUM_LOCAIS - 1)) % NUM_LOCAIS; /* sempre diferente */
        double peso = (1 + rand() % 100) / 10.0; /* 0.1 a 10.0 kg */

        MsgPedido msg;
        memset(&msg, 0, sizeof(msg));
        strcpy(msg.tipo, MSG_PEDIDO);
        snprintf(msg.corpo, sizeof(msg.corpo), "%d %s %s %.1f",
                 meu_id * 1000 + n, locais[origem], locais[destino], peso);

        if (write(fd, &msg, sizeof(msg)) != sizeof(msg)) break; /* a central terminou */
        sleep(min + rand() % (max - min + 1));
    }
    close(fd);
    return 0;
}
