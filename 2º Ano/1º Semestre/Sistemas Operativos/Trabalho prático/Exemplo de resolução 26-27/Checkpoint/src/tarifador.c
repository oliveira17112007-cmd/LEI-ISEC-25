#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <errno.h>

#include "tarifador.h"
#include "consts.h"


static int escrever_tudo(int fd, const char *buffer, size_t tamanho) {
    size_t escritos = 0;
    while (escritos < tamanho) {
        ssize_t n = write(fd, buffer + escritos, tamanho - escritos);
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        escritos += (size_t) n;
    }
    return 0;
}

static int ler_linha(int fd, char *linha, size_t tamanho_max) {
    size_t pos = 0;
    while (pos + 1 < tamanho_max) {
        char c;
        ssize_t n = read(fd, &c, 1);
        if (n < 0) {
            if (errno == EINTR) continue;
            return -1;
        }
        if (n == 0) break;
        if (c == '\n') break;
        linha[pos++] = c;
    }
    linha[pos] = '\0';
    return (int) pos;
}

int tarifador_iniciar(Tarifador *t, const char *bindir) {
    int pipe_in[2];  /* central -> stdin do tarifador */
    int pipe_out[2]; /* stdout do tarifador -> central */

    if (pipe(pipe_in) < 0 || pipe(pipe_out) < 0) {
        perror("tarifador_iniciar: pipe");
        return -1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("tarifador_iniciar: fork");
        return -1;
    }

    if (pid == 0) {
        dup2(pipe_in[0], STDIN_FILENO);
        dup2(pipe_out[1], STDOUT_FILENO);
        close(pipe_in[0]); close(pipe_in[1]);
        close(pipe_out[0]); close(pipe_out[1]);

        char caminho[TAM_LINHA_CMD];
        snprintf(caminho, sizeof(caminho), "%s/%s", bindir, NOME_EXEC_TARIFADOR);
        execl(caminho, NOME_EXEC_TARIFADOR, (char *) NULL);

        fprintf(stderr, "tarifador_iniciar: nao foi possivel executar \"%s\": %s\n",
                caminho, strerror(errno));
        _exit(1);
    }

    close(pipe_in[0]);
    close(pipe_out[1]);


    usleep(50000);
    int estado;
    if (waitpid(pid, &estado, WNOHANG) != 0) {
        fprintf(stderr, "tarifador_iniciar: o tarifador nao arrancou.\n");
        close(pipe_in[1]);
        close(pipe_out[0]);
        return -1;
    }

    t->pid = pid;
    t->fd_para_ele = pipe_in[1];
    t->fd_dele = pipe_out[0];
    return 0;
}

int tarifador_consultar(Tarifador *t, const char *origem, const char *destino,
                         double peso, double *distancia_km, double *valor_euros) {
    char linha_pedido[TAM_LOCAL * 2 + 32];
    int tamanho = snprintf(linha_pedido, sizeof(linha_pedido), "%s %s %g\n",
                            origem, destino, peso);
    if (tamanho < 0 || (size_t) tamanho >= sizeof(linha_pedido)) {
        return -1;
    }
    if (escrever_tudo(t->fd_para_ele, linha_pedido, (size_t) tamanho) != 0) {
        return -1;
    }

    char linha_resposta[128];
    if (ler_linha(t->fd_dele, linha_resposta, sizeof(linha_resposta)) <= 0) {
        return -1;
    }
    if (sscanf(linha_resposta, "%lf %lf", distancia_km, valor_euros) != 2) {
        return -1;
    }
    return 0;
}

void tarifador_terminar(Tarifador *t) {
    if (t->fd_para_ele >= 0) {
        close(t->fd_para_ele);
        t->fd_para_ele = -1;
    }

    int estado;
    pid_t resultado;
    do {
        resultado = waitpid(t->pid, &estado, 0);
    } while (resultado < 0 && errno == EINTR);

    if (t->fd_dele >= 0) {
        close(t->fd_dele);
        t->fd_dele = -1;
    }
}
