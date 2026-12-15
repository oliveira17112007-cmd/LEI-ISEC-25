
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "parque.h"

// Nome: (anonimo)
// Número:20XXXXXXXX


void libertaTudo(pCliente p){
    pCliente auxC;
    pAcesso auxA;

    while(p != NULL){
        while(p->lista != NULL){
            auxA = p->lista;
            p->lista = p->lista->prox;
            free(auxA);
        }
        auxC = p;
        p = p->prox;
        free(auxC);
    }
}

pCliente criaExemploED(cliente a[], acesso b[], int totC){
    int i, j, k=-1;

    pCliente lista = NULL, novoC;
    pAcesso novoA;

    for(i=0; i<totC; i++){
        k+=a[i].contador;
    }
    for(i=totC-1; i>=0; i--){
        novoC = malloc(sizeof(cliente));
        if(novoC == NULL){
            libertaTudo(lista);
            return NULL;
        }
        *novoC = a[i];
        novoC->prox = lista;
        lista = novoC;
        for(j=0; j<novoC->contador; j++){
            novoA = malloc(sizeof(acesso));
            if(novoA == NULL){
                libertaTudo(lista);
                return NULL;
            }
            *novoA = b[k--];
            novoA->prox = novoC->lista;
            novoC->lista = novoA;
        }
    }
    return lista;
}

void mostraTudo(pCliente p){
    pAcesso auxA;

    while(p != NULL){
        printf("\nUtilizador com id %d efetuou %d acessos\n", p->id, p->contador);
        auxA = p->lista;
        while(auxA != NULL){
            printf("Entrou as %2.2d:%2.2d. ", auxA->in.h, auxA->in.m);
            if(auxA->out.h == -1)
                printf("Ainda nao saiu do parque\n");
            else
                printf("Saiu as %2.2d:%2.2d\n", auxA->out.h, auxA->out.m);
            auxA = auxA->prox;
        }
        p = p->prox;
    }
}
pCliente eliminaCliente (pCliente lista, int id) {
    pCliente atual, anterior = NULL;
    atual = lista;
    while (atual != NULL && atual->id != id ) {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL) {
        return lista;
    }
    if (atual->contador == 0) {
        if (anterior == NULL) {
            lista = atual->prox;
        }else {
            anterior->prox = atual->prox;
        }
        free(atual);
    }
    return lista;
}
pCliente desafio4(pCliente lista, hora *x, int id, int *valor){
    int minutos_tot = 0;
    pCliente aux = lista;
    if (aux == NULL) {
        x->h = -1;
        x->m = -1;
    }else {
        x->h = aux->lista->in.h;
        x->m = aux-> lista ->in.m;
    }
    while (aux != NULL) { // procurar 1 cliente
        if (aux->lista->in.h < x->h || (aux->lista->in.h == x->h && aux->lista->in.m < x->m)) {
            x->h = aux->lista->in.h;
            x->m = aux->lista->in.m;
        }
        aux = aux->prox;
    }
    aux = lista;
    //calcular valor a pagar
    while (aux != NULL) {
        if(aux->id == id) {
            pAcesso auxA  = aux->lista;
            while (auxA != NULL) {
                if (auxA->out.h != -1) {
                    minutos_tot += (auxA->out.h - auxA->in.h)*60 + (auxA->out.m - auxA->in.m);
                }
                auxA = auxA->prox;
            }
        }
        aux = aux->prox;
    }
    if (minutos_tot == 0) {
        (*valor) = 0;
    }
    else {
        (*valor) = minutos_tot*10;
    }
    //elimiar acessos
    /*aux = lista;
    pAcesso auxB,temp;
    while (aux != NULL) {
        if (aux ->id == id) {
            auxB = aux->lista;
            while (auxB != NULL && auxB->out.h != -1) {
                temp = auxB;
                auxB = auxB->prox;
                free(temp);
                (aux->contador)--;
            }
            aux->lista = auxB;
        }
        aux = aux->prox;
    }
    // eliminar cliente sem acessos
    lista = eliminaCliente(lista,id);*/
    aux = lista;
    pAcesso auxi,anterior;
    while (aux != NULL) {
        auxi = aux->lista;
        anterior = NULL;
            if (auxi->out.h != -1 && auxi->prox != NULL) { //acesso completo e nao e o 1
                anterior = auxi->prox;
                aux->lista = anterior;
                (aux->contador)--;
                free(auxi);
            }else if (auxi->out.h != -1 && auxi->prox == NULL) { //eliminar o 1
                aux->lista = NULL;
                aux->contador = 0;
            free(auxi);
            }

        aux = aux->prox;
    }

    return lista;
}

