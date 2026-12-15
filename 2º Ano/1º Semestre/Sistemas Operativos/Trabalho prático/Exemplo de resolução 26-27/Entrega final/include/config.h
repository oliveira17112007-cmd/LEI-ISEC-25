#ifndef CONFIG_H
#define CONFIG_H

#include "consts.h"

/* Parametros de funcionamento da central (seccao 7.2). */
typedef struct {
    int max_estafetas;
    int prazo_aceitacao;
    const char *bindir;
    const char *central_pipe;
} ConfigCentral;

/* Converte texto em inteiro positivo. Devolve -1 se nao for valido. */
int ler_positivo(const char *texto);

/* Devolve 0 em sucesso, -1 se algum parametro for invalido. */
int config_ler(ConfigCentral *cfg, int argc, char *argv[]);

#endif
