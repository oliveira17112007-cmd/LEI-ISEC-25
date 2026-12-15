#include <stdio.h>
#include <stdlib.h>

typedef struct data{
    int dia, mes, ano;
    struct data *prox;} *pdata;

typedef struct pessoa aluno, *paluno;
struct pessoa{
    char nome[100]; // Nome do aluno
    int num;  // Número do aluno
    int nprovas;  // Provas realizadas
    int* notas;  // Ponteiro para a tabela com as notas
    pdata faltas; // Ponteiro para a lista com registo de faltas
    paluno prox;
};
int contaFaltas(pdata p) {
    int contador = 0;
    while (p != NULL) {
        contador++;
        p = p->prox;
    }
    return contador;
}
paluno eliminaAluno (paluno lista, int num) {
    paluno ant, atual;
    ant = NULL;
    atual = lista;
    while (atual != NULL && atual->num != num) {
        ant = atual;
        atual = atual->prox;
    }
    if (ant == NULL) {
        lista = atual->prox;
    }else
        ant->prox = atual->prox;
    free(atual);
    return lista;
}
paluno eliminaMaxFaltas(paluno lista) {
    paluno aux;
    aux = lista;
    int maxFaltas = -1, maxFaltas2 = -1, numAl = -1,nFaltas = -1;
    while (aux != NULL) {
        nFaltas = contaFaltas(aux->faltas);
        if (nFaltas >= maxFaltas) {
            maxFaltas2 = maxFaltas;
            maxFaltas = nFaltas;
            numAl = aux->num;
        }
        aux = aux->prox;
    }
    if (maxFaltas == maxFaltas2) {
        return lista;
    }
    aux = lista;
    while (aux != NULL) {
        if (aux->num == numAl) {
            pdata auxF;
            free(aux->notas);
            while (aux->faltas != NULL) {
                auxF = aux->faltas;
                aux->faltas = auxF->prox;
                free(auxF);
            }
            lista = eliminaAluno(lista,numAl);
            return lista;

        }
        aux = aux->prox;
    }
    return lista;
}
int main(void) {
    printf("Hello, World!\n");
    return 0;
}
