#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#include "config.h"

/* Converte string em inteiro positivo. Devolve 0 em sucesso, -1 se inválida. */
static int string_para_inteiro_positivo(const char *texto, int *valor) {
    if (texto == NULL || texto[0] == '\0') {
        return -1;
    }
    char *fim;
    errno = 0;
    long v = strtol(texto, &fim, 10);
    if (errno != 0 || *fim != '\0' || v <= 0 || v > 1000000) {
        return -1;
    }
    *valor = (int) v;
    return 0;
}

void config_definir_omissao(ConfigCentral *cfg) {
    cfg->max_estafetas   = OMISSAO_MAXESTAFETAS;
    cfg->prazo_aceitacao = OMISSAO_PRAZOACEITA;
    strncpy(cfg->bindir, OMISSAO_BINDIR, sizeof(cfg->bindir) - 1);
    cfg->bindir[sizeof(cfg->bindir) - 1] = '\0';
    cfg->central_pipe[0] = '\0';
}

int config_ler_ambiente(ConfigCentral *cfg) {
    int ok = 0;
    int valor;

    const char *max_est_str = getenv("MAXESTAFETAS");
    if (string_para_inteiro_positivo(max_est_str, &valor) == 0) {
        if (valor > LIMITE_MAX_ESTAFETAS) {
            fprintf(stderr, "[config] aviso: MAXESTAFETAS=%d > limite (%d); a usar %d.\n",
                    valor, LIMITE_MAX_ESTAFETAS, LIMITE_MAX_ESTAFETAS);
            valor = LIMITE_MAX_ESTAFETAS;
        }
        cfg->max_estafetas = valor;
    } else if (max_est_str != NULL) {
        fprintf(stderr, "[config] aviso: MAXESTAFETAS invalido; a usar omissao (%d).\n",
                cfg->max_estafetas);
    }

    const char *prazo_str = getenv("PRAZOACEITA");
    if (string_para_inteiro_positivo(prazo_str, &valor) == 0) {
        cfg->prazo_aceitacao = valor;
    } else if (prazo_str != NULL) {
        fprintf(stderr, "[config] aviso: PRAZOACEITA invalido; a usar omissao (%d).\n",
                cfg->prazo_aceitacao);
    }

    const char *bindir_str = getenv("BINDIR");
    if (bindir_str != NULL && bindir_str[0] != '\0') {
        strncpy(cfg->bindir, bindir_str, sizeof(cfg->bindir) - 1);
        cfg->bindir[sizeof(cfg->bindir) - 1] = '\0';
    }

    const char *pipe_str = getenv("CENTRAL_PIPE");
    if (pipe_str != NULL && pipe_str[0] != '\0') {
        strncpy(cfg->central_pipe, pipe_str, sizeof(cfg->central_pipe) - 1);
        cfg->central_pipe[sizeof(cfg->central_pipe) - 1] = '\0';
    } else {
        fprintf(stderr, "[config] erro: CENTRAL_PIPE e obrigatoria e nao esta definida.\n");
        ok = -1;
    }

    return ok;
}

int config_processar_argumentos(ConfigCentral *cfg, int argc, char *argv[]) {
    int opt, valor, ok = 0;

    opterr = 0;
    optind = 1;

    while ((opt = getopt(argc, argv, "p:m:")) != -1) {
        switch (opt) {
            case 'p':
                if (string_para_inteiro_positivo(optarg, &valor) != 0) {
                    fprintf(stderr, "[config] erro: -p requer um inteiro positivo.\n");
                    ok = -1;
                } else {
                    cfg->prazo_aceitacao = valor;
                }
                break;
            case 'm':
                if (string_para_inteiro_positivo(optarg, &valor) != 0) {
                    fprintf(stderr, "[config] erro: -m requer um inteiro positivo.\n");
                    ok = -1;
                } else if (valor > LIMITE_MAX_ESTAFETAS) {
                    fprintf(stderr, "[config] aviso: -m %d > limite (%d); a usar %d.\n",
                            valor, LIMITE_MAX_ESTAFETAS, LIMITE_MAX_ESTAFETAS);
                    cfg->max_estafetas = LIMITE_MAX_ESTAFETAS;
                } else {
                    cfg->max_estafetas = valor;
                }
                break;
            default:
                fprintf(stderr, "[config] erro: argumento desconhecido (-%c).\n", optopt);
                ok = -1;
                break;
        }
    }
    return ok;
}

void config_imprimir(const ConfigCentral *cfg) {
    printf("Configuracao da central:\n");
    printf("  MAXESTAFETAS   = %d\n", cfg->max_estafetas);
    printf("  PRAZOACEITA    = %d (segundos)\n", cfg->prazo_aceitacao);
    printf("  BINDIR         = %s\n", cfg->bindir);
    printf("  CENTRAL_PIPE   = %s\n", cfg->central_pipe);
}
