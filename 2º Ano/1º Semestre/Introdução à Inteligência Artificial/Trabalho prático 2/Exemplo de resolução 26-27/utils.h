#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>

#define MAX_N 500
#define MAX_M 2000

#define TREPA_COLINAS   1
#define RECRISTALIZACAO 2
#define GENETICO        3
#define HIBRIDO1        4
#define HIBRIDO2        5

#define PENALIZACAO 1
#define REPARACAO   2

typedef struct {
    int n;
    int m;
    int v[MAX_N];
    int a[MAX_M];
    int b[MAX_M];
    int penalizacao;
} Dados;

typedef struct {
    char nome[60];
    int algoritmo;
    int restricao;

    int vizinhanca;
    int num_iter;
    int aceita_iguais;
    double tmax, tmin;
    double alfa;

    int tam_pop;
    int num_ger;
    double pr, pm;
    int selecao;
    int recombinacao;
    int mutacao;

    int pl_hibrido;
} Config;

int    le_dados(char *nome_ficheiro, Dados *d);
void   init_rand(int semente);
int    random_l_h(int min, int max);
double rand_01(void);
void   gera_sol_inicial(int sol[], int n);
void   copia(int destino[], int origem[], int n);
void   escreve_solucao(FILE *f, int sol[], int n);

#endif
