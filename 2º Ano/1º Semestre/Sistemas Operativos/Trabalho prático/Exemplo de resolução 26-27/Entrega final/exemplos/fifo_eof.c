/* Detetar que o outro processo desapareceu, sem sinais nem "heartbeats".
 *
 *   gcc -Wall -Wextra -o fifo_eof fifo_eof.c
 *   terminal 1:  ./fifo_eof le
 *   terminal 2:  ./fifo_eof escreve      e escrever umas linhas
 *
 * Quando um processo morre, mesmo com kill -9, o kernel fecha-lhe os
 * descritores. Sem mais nenhum escritor, o read() do outro lado devolve 0.
 *
 * Experimenta: mata o escritor com kill -9. Depois troca O_RDONLY por O_RDWR
 * no leitor e repete. Porque e que deixou de detetar?
 */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define FIFO "/tmp/exemplo_fifo"

int main(int argc, char *argv[]) {
    char buf[200];
    ssize_t n;

    if (argc == 2 && strcmp(argv[1], "le") == 0) {
        if (mkfifo(FIFO, 0600) < 0 && errno != EEXIST) { perror("mkfifo"); return 1; }
        printf("A espera que alguem abra para escrita...\n");
        int fd = open(FIFO, O_RDONLY);          /* bloqueia ate haver escritor */
        if (fd < 0) { perror("open"); unlink(FIFO); return 1; }
        while ((n = read(fd, buf, sizeof(buf))) > 0)
            printf("recebi %zd bytes: %.*s", n, (int) n, buf);
        if (n == 0) printf("read devolveu 0: o escritor desapareceu.\n");
        else perror("read");
        close(fd);
        unlink(FIFO);
    } else if (argc == 2 && strcmp(argv[1], "escreve") == 0) {
        int fd = open(FIFO, O_WRONLY | O_NONBLOCK);  /* falha logo se nao houver leitor */
        if (fd < 0) { perror("nao ha leitor"); return 1; }
        while ((n = read(STDIN_FILENO, buf, sizeof(buf))) > 0)
            if (write(fd, buf, n) < 0) { perror("write"); break; }
        close(fd);
    } else {
        fprintf(stderr, "uso: %s le|escreve\n", argv[0]);
        return 1;
    }
    return 0;
}
