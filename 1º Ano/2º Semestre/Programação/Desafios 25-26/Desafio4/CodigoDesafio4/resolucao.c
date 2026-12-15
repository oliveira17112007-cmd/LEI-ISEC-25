#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "parque.h"

// Nome: Rodrigo Pinto Oliveira
// Número: 20XXXXXXXX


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


// Criar funcoes auxiliares aqui

int calcMinutos(hora h) {
    return h.h * 60 + h.m;
}

int contaCompletas(pAcesso a) {
    int count = 0;
    while (a != NULL) {
        if (a->out.h != -1) count++;
        a = a->prox;
    }
    return count;
}

// Final das funcoes auxiliares

pCliente desafio4(pCliente p, int *id){
    if (p == NULL) {
        *id = -1;
        return NULL;
    }

    pCliente atualC = p;
    int maxCompletas = -1;
    int melhorId = -1;

    while (atualC != NULL) {
        int completas = contaCompletas(atualC->lista);
        
        if (completas > 0) {
            if (completas > maxCompletas || (completas == maxCompletas && atualC->id > melhorId)) {
                maxCompletas = completas;
                melhorId = atualC->id;
            }
        }
        atualC = atualC->prox;
    }
    *id = (maxCompletas == -1) ? -1 : melhorId;

    pAcesso atualA = p->lista, antA = NULL, tempA;
    
    while (atualA != NULL) {
        if (atualA->out.h != -1) {
            int duracao = calcMinutos(atualA->out) - calcMinutos(atualA->in);
            
            if (duracao < 30) {
                tempA = atualA;
                if (antA == NULL)
                    p->lista = atualA->prox;
                else
                    antA->prox = atualA->prox;
                
                atualA = atualA->prox;
                free(tempA);
                p->contador--;
                continue;
            }
        }
        antA = atualA;
        atualA = atualA->prox;
    }

    if (p->lista == NULL) {
        pCliente tempC = p;
        p = p->prox;
        free(tempC);
    }

    return p;
}