#ifndef FUNCAO_H
#define FUNCAO_H

#include "utils.h"

extern long num_avaliacoes;
extern long num_invalidas;

int  calcula_beneficio(int sol[], Dados *d);
int  conta_conflitos(int sol[], Dados *d);
void repara(int sol[], Dados *d);
int  avalia(int sol[], Dados *d, int restricao);

#endif
