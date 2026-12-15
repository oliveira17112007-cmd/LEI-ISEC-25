#include "funcao.h"

long num_avaliacoes = 0;
long num_invalidas = 0;

int calcula_beneficio(int sol[], Dados *d)
{
    int total = 0;

    for (int i = 0; i < d->n; i++)
        if (sol[i])
            total += d->v[i];
    return total;
}

int conta_conflitos(int sol[], Dados *d)
{
    int conflitos = 0;

    for (int k = 0; k < d->m; k++)
        if (sol[d->a[k]] && sol[d->b[k]])
            conflitos++;
    return conflitos;
}

void repara(int sol[], Dados *d)
{
    for (int k = 0; k < d->m; k++) {
        int i = d->a[k], j = d->b[k];

        if (sol[i] && sol[j]) {
            if (d->v[i] < d->v[j])
                sol[i] = 0;
            else
                sol[j] = 0;
        }
    }
}

int avalia(int sol[], Dados *d, int restricao)
{
    int conflitos = conta_conflitos(sol, d);

    num_avaliacoes++;
    if (conflitos > 0) {
        num_invalidas++;
        if (restricao == REPARACAO) {
            repara(sol, d);
            conflitos = 0;
        }
    }
    return calcula_beneficio(sol, d) - conflitos * d->penalizacao;
}
