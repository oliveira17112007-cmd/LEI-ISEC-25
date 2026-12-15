#include <math.h>
#include "pesquisa_local.h"
#include "funcao.h"

static void vizinho_inverte(int sol[], int n)
{
    int i = random_l_h(0, n - 1);

    sol[i] = !sol[i];
}

static void vizinho_troca(int sol[], int n)
{
    int i = random_l_h(0, n - 1), j, tentativas = 0;

    do {
        j = random_l_h(0, n - 1);
        tentativas++;
    } while (sol[j] == sol[i] && tentativas < n);

    if (sol[i] != sol[j]) {
        sol[i] = !sol[i];
        sol[j] = !sol[j];
    }
    else
        sol[i] = !sol[i];
}

void gera_vizinho(int sol[], int viz[], int n, int tipo)
{
    copia(viz, sol, n);
    if (tipo == 1)
        vizinho_inverte(viz, n);
    else
        vizinho_troca(viz, n);
}

int trepa_colinas(int sol[], Dados *d, Config *c)
{
    int viz[MAX_N];
    int fit = avalia(sol, d, c->restricao);

    for (int it = 0; it < c->num_iter; it++) {
        gera_vizinho(sol, viz, d->n, c->vizinhanca);
        int fit_viz = avalia(viz, d, c->restricao);

        if (fit_viz > fit || (c->aceita_iguais && fit_viz == fit)) {
            copia(sol, viz, d->n);
            fit = fit_viz;
        }
    }
    return fit;
}

int recristalizacao(int sol[], Dados *d, Config *c)
{
    int viz[MAX_N], melhor[MAX_N];
    int fit = avalia(sol, d, c->restricao);
    int fit_melhor = fit;
    double t = c->tmax;

    copia(melhor, sol, d->n);
    for (int it = 0; it < c->num_iter; it++) {
        gera_vizinho(sol, viz, d->n, c->vizinhanca);
        int fit_viz = avalia(viz, d, c->restricao);
        int delta = fit_viz - fit;

        if (delta > 0 || (delta == 0 && c->aceita_iguais)
            || (delta < 0 && rand_01() < exp(delta / t))) {
            copia(sol, viz, d->n);
            fit = fit_viz;
            if (fit > fit_melhor) {
                copia(melhor, sol, d->n);
                fit_melhor = fit;
            }
        }

        t = t * c->alfa;
        if (t < c->tmin)
            t = c->tmin;
    }
    copia(sol, melhor, d->n);
    return fit_melhor;
}
