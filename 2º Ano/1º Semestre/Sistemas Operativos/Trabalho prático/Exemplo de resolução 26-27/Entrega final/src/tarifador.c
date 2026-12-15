#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#include "tarifador.h"
#include "consts.h"

int tarifador_iniciar(Tarifador *t, const char *bindir) {
    int ida[2];   /* central -> stdin do tarifador */
    int volta[2]; /* stdout do tarifador -> central */
    char caminho[TAM_LINHA_CMD];
    double distancia, valor;

    snprintf(caminho, sizeof(caminho), "%s/%s", bindir, NOME_EXEC_TARIFADOR);

    if (pipe(ida) < 0 || pipe(volta) < 0) {
        perror("pipe");
        return -1;
    }

    t->pid = fork();
    if (t->pid < 0) {
        perror("fork");
        return -1;
    }

    if (t->pid == 0) {
        /* O Ctrl+C chega tambem ao filho; ignorado, so termina com o EOF. */
        signal(SIGINT, SIG_IGN);
        dup2(ida[0], STDIN_FILENO);
        dup2(volta[1], STDOUT_FILENO);
        close(ida[0]); close(ida[1]);
        close(volta[0]); close(volta[1]);
        execl(caminho, NOME_EXEC_TARIFADOR, (char *) NULL);
        perror(caminho);
        _exit(1);
    }

    close(ida[0]);
    close(volta[1]);
    t->fd_para_ele = ida[1];
    t->fd_dele = volta[0];

    /* Pergunta de teste: se o execl falhou, nao ha resposta. */
    if (tarifador_consultar(t, "a", "b", 1, &distancia, &valor) != 0) {
        tarifador_terminar(t);
        return -1;
    }
    return 0;
}

int tarifador_consultar(Tarifador *t, const char *origem, const char *destino,
                        double peso, double *distancia, double *valor) {
    char linha[TAM_LINHA_CMD];
    char c;
    size_t i = 0;

    int n = snprintf(linha, sizeof(linha), "%s %s %g\n", origem, destino, peso);
    if (write(t->fd_para_ele, linha, n) != n) return -1;

    /* Le a resposta, um carater de cada vez, ate ao fim da linha. */
    while (i < sizeof(linha) - 1 && read(t->fd_dele, &c, 1) == 1 && c != '\n') {
        linha[i++] = c;
    }
    linha[i] = '\0';

    if (sscanf(linha, "%lf %lf", distancia, valor) != 2) return -1;
    return 0;
}

void tarifador_terminar(Tarifador *t) {
    close(t->fd_para_ele); /* o tarifador recebe EOF e termina */
    waitpid(t->pid, NULL, 0);
    close(t->fd_dele);
}
