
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
   // aux = lista;
    //pAcesso auxB,temp;
    //while (aux != NULL) {
        //if (aux ->id == id) {
            //auxB = aux->lista;
            //while (auxB != NULL && auxB->out.h != -1) {
                //temp = auxB;
                //auxB = auxB->prox;
                //free(temp);
                //(aux->contador)--;
            //}
            //aux->lista = auxB;
        //}
        //aux = aux->prox;
    //}
    //eliminar ultimo no de cada cliente
  /* pAcesso atual, anterior = NULL;
    while (aux != NULL) {
       atual = aux->lista;
        if (atual == NULL) {
            // nao faz nada
        }else if(atual->prox == NULL) {
            free(atual);
            aux->lista = NULL;
            aux->contador = 0;
        } // so tem 1 no
        else {
            while (atual->prox != NULL) {
                anterior = atual;
                atual = atual->prox;
            }
            anterior->prox = NULL;
            free(atual);
            (aux->contador)--;
        }
        aux = aux->prox;
    }*/

    //eliminar clientes com 0 acessos
    /*aux = lista;
    pCliente aux2;
    while (aux != NULL) {
        aux2 = aux->prox;
        if (aux->contador == 0) {
            lista = eliminaCliente(lista,aux->id);
        }
        aux = aux2;
    }

    // eliminar cliente sem acessos
    //lista = eliminaCliente(lista,id);*/

    /*//eliminar acessos -1 -1
    aux  =lista;
    pAcesso auxi,temp,anterior = NULL;
    while (aux != NULL) {
        auxi = aux ->lista;
        anterior = NULL;
        while (auxi != NULL && auxi->out.h != -1) {
            anterior = auxi;
            auxi = auxi->prox;
        }
        if (auxi != NULL && auxi->out.h == -1) {
            if(anterior == NULL) {
                aux->lista = NULL;
                aux->contador = 0;
            }else {
                anterior->prox = NULL;
                (aux->contador)--;
            }
            free(auxi);
        }
        aux = aux->prox;
    }*/
    //eliminar segundos Acessos
    /*aux = lista;
    pAcesso auxi,temp;
    while (aux != NULL) {
        auxi = aux->lista;
        if (auxi != NULL && auxi->prox != NULL) {
            temp = auxi->prox; //2 no
            auxi->prox = temp->prox;
            free(temp);
            (aux->contador)--;
        }
        aux = aux->prox;
    }*/
    // mostrar cliente com mais min ate as 17h
    aux = lista;
    pAcesso auxi;
    int minutos, idM = -1, maisMin = 0,inMin,outMin,limMin;
    while (aux != NULL) {
        auxi = aux ->lista;
        minutos = 0;
        while (auxi != NULL) {
            if (auxi->out.h != -1) {
               inMin = auxi->in.h*60+auxi->in.m;
                outMin = auxi->out.h*60+auxi->out.m;
                limMin = 17*60;

                if (outMin <= limMin) {
                    minutos += inMin+outMin;
                }else if (inMin < limMin){
                    minutos = limMin-inMin;
                }
            }
            auxi = auxi->prox;
        }
        if (minutos > maisMin) {
            maisMin = minutos;
            idM = aux->id;
        }
        aux = aux->prox;
    }
    printf( "\nCLiente com mais min tem id : %d",idM);


    return lista;
}

