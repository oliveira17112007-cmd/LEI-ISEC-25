#ifndef PESQUISA_LOCAL_H
#define PESQUISA_LOCAL_H

#include "utils.h"

void gera_vizinho(int sol[], int viz[], int n, int tipo);
int  trepa_colinas(int sol[], Dados *d, Config *c);
int  recristalizacao(int sol[], Dados *d, Config *c);

#endif
