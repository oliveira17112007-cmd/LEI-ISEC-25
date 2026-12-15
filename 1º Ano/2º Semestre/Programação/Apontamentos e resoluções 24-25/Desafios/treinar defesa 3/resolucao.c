
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lista.h"

// Nome: (anonimo)
// Número: 20XXXXXXXX

void eliminaLista(pno lista){
    pno aux;

    while(lista != NULL){
        aux = lista;
        lista = lista->prox;
        free(aux);
    }
}

pno criaLista(no tab[], int tam){
    int i;
    pno lista=NULL, novo;

    for(i=tam-1; i>=0; i--){
        novo = malloc(sizeof(no));
        if(novo == NULL){
            eliminaLista(lista);
            return NULL;
        }
        *novo = tab[i];
        novo->prox = lista;
        lista = novo;
    }
    return lista;
}

void mostraLista(pno lista){
    printf("{ ");
    while(lista != NULL){
        printf("%s-%d", lista->id, lista->v);
        lista = lista->prox;
        if(lista!=NULL)
            printf(",\t");
    }
    printf("}");
}
pno eliminaElemento (pno lista, int valor) {
    pno atual, anterior = NULL;
    atual = lista;
    while ( atual != NULL && atual->v != valor) {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL) {
        printf("No nao encontrado\n");
        return lista;
    }
    if (anterior == NULL) {
        lista = atual->prox;
    }
    else {
        anterior->prox = atual->prox;
    }
    free(atual);
    return lista;
}
int contaNos(pno lista) {
    int contador = 0;
    pno aux = lista;

    while (aux != NULL) {
        contador++;
        aux = aux->prox;
    }
    return contador;
}
pno desafio3(pno lista, int lim){
    pno aux = lista, prox;
    int maior;
    while (aux != NULL) {
        prox = aux->prox;
        if (strlen(aux->id) > lim) {
           lista = eliminaElemento(lista,aux->v);
        }
        aux = prox;
    }
    if (contaNos(lista) >= 3) {
        pno p = lista;
        pno maiorNo  = lista;
        pno anterior = NULL, anteriorMaior  = NULL;
        maior = p ->v;
        while (p != NULL) {
            if (p->v > maior) {
                maior = p->v;
                maiorNo = p;
                anteriorMaior = anterior;
            }
            anterior = p;
            p = p ->prox;
        }
        if (maiorNo->prox == NULL) {
            return lista;
        }
        pno auxi = lista, ante = NULL;
        while (auxi->prox != NULL) {
           auxi = auxi->prox;
        }

        if (anteriorMaior == NULL) {
            lista = maiorNo->prox;
            auxi->prox = maiorNo;
            maiorNo->prox = NULL;

        }else {
            anteriorMaior->prox = maiorNo->prox;
            auxi->prox = maiorNo;
            maiorNo->prox = NULL;
        }


    }
    return lista;
}