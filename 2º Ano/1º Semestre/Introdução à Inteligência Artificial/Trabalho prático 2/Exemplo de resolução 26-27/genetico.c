#include <stdio.h>
#include <stdlib.h>
#include "genetico.h"
#include "funcao.h"
#include "pesquisa_local.h"

typedef struct {
    int sol[MAX_N];
    int fitness;
} Individuo;

static void torneio(Individuo pop[], Individuo pais[], int tam)
{
    for (int i = 0; i < tam; i++) {
        int x = random_l_h(0, tam - 1);
        int y = random_l_h(0, tam - 1);

        pais[i] = (pop[x].fitness >= pop[y].fitness) ? pop[x] : pop[y];
    }
}

static void roleta(Individuo pop[], Individuo pais[], int tam)
{
    int pior = pop[0].fitness;
    double total = 0;

    for (int i = 1; i < tam; i++)
        if (pop[i].fitness < pior)
            pior = pop[i].fitness;
    for (int i = 0; i < tam; i++)
        total += pop[i].fitness - pior + 1;

    for (int i = 0; i < tam; i++) {
        double r = rand_01() * total;
        double soma = pop[0].fitness - pior + 1;
        int k = 0;

        while (soma <= r && k < tam - 1) {
            k++;
            soma += pop[k].fitness - pior + 1;
        }
        pais[i] = pop[k];
    }
}

static void recombinacao_um_ponto(int p1[], int p2[], int f1[], int f2[], int n)
{
    int ponto = random_l_h(1, n - 1);

    for (int i = 0; i < n; i++) {
        if (i < ponto) {
            f1[i] = p1[i];
            f2[i] = p2[i];
        }
        else {
            f1[i] = p2[i];
            f2[i] = p1[i];
        }
    }
}

static void recombinacao_uniforme(int p1[], int p2[], int f1[], int f2[], int n)
{
    for (int i = 0; i < n; i++) {
        if (rand_01() < 0.5) {
            f1[i] = p1[i];
            f2[i] = p2[i];
        }
        else {
            f1[i] = p2[i];
            f2[i] = p1[i];
        }
    }
}

static void mutacao_inverte(int sol[], int n, double pm)
{
    for (int i = 0; i < n; i++)
        if (rand_01() < pm)
            sol[i] = !sol[i];
}

static void mutacao_troca(int sol[], int n, double pm)
{
    for (int i = 0; i < n; i++)
        if (rand_01() < pm) {
            int j = random_l_h(0, n - 1);
            int aux = sol[i];

            sol[i] = sol[j];
            sol[j] = aux;
        }
}

static void operadores_geneticos(Individuo pais[], Individuo filhos[], int n, Config *c)
{
    int tam = c->tam_pop;

    for (int i = 0; i + 1 < tam; i += 2) {
        if (rand_01() < c->pr) {
            if (c->recombinacao == 1)
                recombinacao_um_ponto(pais[i].sol, pais[i + 1].sol, filhos[i].sol, filhos[i + 1].sol, n);
            else
                recombinacao_uniforme(pais[i].sol, pais[i + 1].sol, filhos[i].sol, filhos[i + 1].sol, n);
        }
        else {
            copia(filhos[i].sol, pais[i].sol, n);
            copia(filhos[i + 1].sol, pais[i + 1].sol, n);
        }
    }
    if (tam % 2 == 1)
        copia(filhos[tam - 1].sol, pais[tam - 1].sol, n);

    for (int i = 0; i < tam; i++) {
        if (c->mutacao == 1)
            mutacao_inverte(filhos[i].sol, n, c->pm);
        else
            mutacao_troca(filhos[i].sol, n, c->pm);
    }
}

static int pesquisa_local(int sol[], Dados *d, Config *c)
{
    if (c->pl_hibrido == RECRISTALIZACAO)
        return recristalizacao(sol, d, c);
    return trepa_colinas(sol, d, c);
}

static int indice_melhor(Individuo pop[], int tam)
{
    int k = 0;

    for (int i = 1; i < tam; i++)
        if (pop[i].fitness > pop[k].fitness)
            k = i;
    return k;
}

int algoritmo_genetico(int melhor[], Dados *d, Config *c)
{
    int tam = c->tam_pop;
    Individuo *pop = malloc(tam * sizeof(Individuo));
    Individuo *pais = malloc(tam * sizeof(Individuo));
    Individuo best;

    if (pop == NULL || pais == NULL) {
        printf("Erro: memoria insuficiente\n");
        exit(1);
    }

    for (int i = 0; i < tam; i++) {
        gera_sol_inicial(pop[i].sol, d->n);
        if (c->algoritmo == HIBRIDO1)
            pop[i].fitness = pesquisa_local(pop[i].sol, d, c);
        else
            pop[i].fitness = avalia(pop[i].sol, d, c->restricao);
    }
    best = pop[indice_melhor(pop, tam)];

    for (int g = 0; g < c->num_ger; g++) {
        if (c->selecao == 1)
            torneio(pop, pais, tam);
        else
            roleta(pop, pais, tam);

        operadores_geneticos(pais, pop, d->n, c);

        for (int i = 0; i < tam; i++)
            pop[i].fitness = avalia(pop[i].sol, d, c->restricao);

        pop[0] = best;
        best = pop[indice_melhor(pop, tam)];
    }

    if (c->algoritmo == HIBRIDO2)
        best.fitness = pesquisa_local(best.sol, d, c);

    copia(melhor, best.sol, d->n);
    free(pop);
    free(pais);
    return best.fitness;
}
