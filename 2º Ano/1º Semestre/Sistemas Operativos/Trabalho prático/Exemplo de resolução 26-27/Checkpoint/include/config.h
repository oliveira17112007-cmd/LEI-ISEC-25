#ifndef CONFIG_H
#define CONFIG_H

#include "consts.h"

/* Parâmetros de funcionamento da central (secção 7.2). */

typedef struct {
    int  max_estafetas;
    int  prazo_aceitacao;
    char bindir[TAM_LINHA_CMD];
    char central_pipe[TAM_NOME_PIPE];
} ConfigCentral;

void config_definir_omissao(ConfigCentral *cfg);

/* Lê as variáveis de ambiente. CENTRAL_PIPE é obrigatória.
 * Devolve 0 em sucesso, -1 se faltar algo obrigatório. */
int config_ler_ambiente(ConfigCentral *cfg);

/* Lê -p <segundos> e -m <número>. Devolve 0 em sucesso, -1 se inválido. */
int config_processar_argumentos(ConfigCentral *cfg, int argc, char *argv[]);

void config_imprimir(const ConfigCentral *cfg);

#endif
