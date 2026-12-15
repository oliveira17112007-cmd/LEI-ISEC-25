/* NOTAS IMPORTANTES

Devem efetuar as seguintes alteracoes:

a.	Alterar o nome do ficheiro, que deve passar a ser o do vosso numero de aluno e mantendo a extensao .c.
    Caso o vosso numero de aluno seja 20251234, devem submeter um ficheiro com nome 20251234.c

b.	Quando efetuarem a alteracao da alinea anterior, tenham cuidado para não alterar o nome dos
    ficheiros de cabeçalho (header files) que surgem no inicio do codigo.
    O refactoring do CLion pode alterar o nome dos ficheiros .h e isso nao pode acontecer no ficheiro que submeterem.
    Confiram a linha 35 do ficheiro que deve continuar a ser #include "lista.h".

c.	Após concluirem a submissao, confirmem que o ficheiro tem o nome correto.
    Se não cumprirem as regras das alineas a) e b) ficarao sem nota atribuida

d.	Completar a vossa identificaca nas linhas 28 e 29 do ficheiro.

e.	Escrever a funcao desafio3(), de acordo com o que é solicitado no enunciado.
    Esta funcao não deve escrever nada na consola, efetuando apenas as operacoes descritas no enunciado.
    Caso julgue relevante, pode criar funçoes auxiliares dentro deste ficheiro .c.

f.	Os restantes ficheiros do projeto nao podem ser alterados.
    Deve garantir que o ficheiro que entrega continua compativel com o resto do projeto.
*/



// Nome completo: Rodrigo Pinto Oliveira
// Número de aluno: 20XXXXXXXX

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lista.h"


void eliminaLista(pnodr lista){
    pnodr aux;

    while(lista != NULL){
        aux = lista;
        lista = lista->prox;
        free(aux);
    }
}

pnodr criaLista(nodr tab[], int tam){
    int i;
    pnodr lista=NULL, novo;

    for(i=tam-1; i>=0; i--){
        novo = malloc(sizeof(nodr));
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

void mostraLista(pnodr lista){
    printf("{ ");
    while(lista != NULL){
        printf("%s-%d", lista->id, lista->bat);
        lista = lista->prox;
        if(lista!=NULL)
            printf(", ");
    }
    printf(" }");
}



// Se achar necessario, pode escrever aqui funcoes auxiliares

pnodr desafio3(pnodr lista) {
    if (lista == NULL) {
        return NULL;
    }

    int contagem = 0;
    pnodr atual = lista;
    
    while (atual != NULL) {
        contagem++;
        atual = atual->prox;
    }

    if (contagem < 2) {
        return lista;
    }

    if (contagem % 2 == 0) {
        pnodr primeiro = lista;
        pnodr segundo = lista->prox;

        primeiro->prox = segundo->prox;
        free(segundo);

        return lista;
    }

    if (contagem % 2 != 0) {
        pnodr max_ant = NULL;
        pnodr max_atual = lista;
        int melhor_bat = lista->bat;

        pnodr ant = lista;
        pnodr curr = lista->prox;

        while (curr != NULL) {
            if (curr->bat > melhor_bat) {
                melhor_bat = curr->bat;
                max_atual = curr;
                max_ant = ant;
            }
            ant = curr;
            curr = curr->prox;
        }

        if (max_atual->prox == NULL) {
            return lista;
        }

        if (max_ant == NULL) {
            lista = max_atual->prox;
        } else {
            max_ant->prox = max_atual->prox;
        }

        pnodr ultimo = lista;
        while (ultimo->prox != NULL) {
            ultimo = ultimo->prox;
        }

        ultimo->prox = max_atual;
        max_atual->prox = NULL;

        return lista;
    }

    return lista;
}

