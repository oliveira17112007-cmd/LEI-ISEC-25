#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "config.h"

int ler_positivo(const char *texto) {
    int valor;
    char lixo;
    if (sscanf(texto, "%d%c", &valor, &lixo) != 1 || valor <= 0) return -1;
    return valor;
}

int config_ler(ConfigCentral *cfg, int argc, char *argv[]) {
    char *v;
    int opt;

    /* 1. Valores por omissao */
    cfg->max_estafetas = OMISSAO_MAXESTAFETAS;
    cfg->prazo_aceitacao = OMISSAO_PRAZOACEITA;
    cfg->bindir = OMISSAO_BINDIR;

    /* 2. Variaveis de ambiente */
    if ((v = getenv("MAXESTAFETAS")) != NULL) cfg->max_estafetas = ler_positivo(v);
    if ((v = getenv("PRAZOACEITA")) != NULL) cfg->prazo_aceitacao = ler_positivo(v);
    if ((v = getenv("BINDIR")) != NULL) cfg->bindir = v;
    cfg->central_pipe = getenv("CENTRAL_PIPE");

    /* 3. Argumentos, que substituem as variaveis de ambiente */
    while ((opt = getopt(argc, argv, "p:m:")) != -1) {
        if (opt == 'p') {
            cfg->prazo_aceitacao = ler_positivo(optarg);
        } else if (opt == 'm') {
            cfg->max_estafetas = ler_positivo(optarg);
        } else {
            fprintf(stderr, "uso: %s [-p segundos] [-m numero]\n", argv[0]);
            return -1;
        }
    }

    /* 4. Validacao */
    if (cfg->central_pipe == NULL) {
        fprintf(stderr, "central: falta a variavel CENTRAL_PIPE.\n");
        return -1;
    }
    if (cfg->prazo_aceitacao < 1) {
        fprintf(stderr, "central: o prazo tem de ser um inteiro positivo.\n");
        return -1;
    }
    if (cfg->max_estafetas < 1 || cfg->max_estafetas > LIMITE_MAX_ESTAFETAS) {
        fprintf(stderr, "central: o maximo de estafetas tem de ser entre 1 e %d.\n",
                LIMITE_MAX_ESTAFETAS);
        return -1;
    }
    return 0;
}
