#include <stdio.h>
#include <stdlib.h>
#include "utils.h"

int le_dados(char *nome_ficheiro, Dados *d)
{
    FILE *f = fopen(nome_ficheiro, "r");
    int i, k, ok;

    if (f == NULL) {
        printf("Erro: nao foi possivel abrir %s\n", nome_ficheiro);
        return 0;
    }

    ok = fscanf(f, "%d %d", &d->n, &d->m) == 2
         && d->n >= 2 && d->n <= MAX_N && d->m >= 0 && d->m <= MAX_M;

    for (i = 0; ok && i < d->n; i++)
        ok = fscanf(f, "%d", &d->v[i]) == 1;

    for (k = 0; ok && k < d->m; k++) {
        ok = fscanf(f, "%d %d", &d->a[k], &d->b[k]) == 2
             && d->a[k] >= 1 && d->a[k] <= d->n
             && d->b[k] >= 1 && d->b[k] <= d->n;
        d->a[k]--;
        d->b[k]--;
    }
    fclose(f);

    if (!ok) {
        printf("Erro: formato invalido em %s\n", nome_ficheiro);
        return 0;
    }

    d->penalizacao = 1;
    for (i = 0; i < d->n; i++)
        if (d->v[i] >= d->penalizacao)
            d->penalizacao = d->v[i] + 1;

    return 1;
}

void init_rand(int semente)
{
    srand(semente);
}

int random_l_h(int min, int max)
{
    return min + rand() % (max - min + 1);
}

double rand_01(void)
{
    return rand() / ((double)RAND_MAX + 1);
}

void gera_sol_inicial(int sol[], int n)
{
    for (int i = 0; i < n; i++)
        sol[i] = random_l_h(0, 1);
}

void copia(int destino[], int origem[], int n)
{
    for (int i = 0; i < n; i++)
        destino[i] = origem[i];
}

void escreve_solucao(FILE *f, int sol[], int n)
{
    for (int i = 0; i < n; i++)
        if (sol[i])
            fprintf(f, "%d ", i + 1);
    fprintf(f, "\n");
}
