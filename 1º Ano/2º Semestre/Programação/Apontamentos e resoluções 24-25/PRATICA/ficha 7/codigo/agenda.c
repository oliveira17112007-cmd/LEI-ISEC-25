
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "agenda.h"

// Escreve os dados de todos os contactos na agenda
// Recebe endereço do vetor e numero de contactos armazenados
void listaC(pct p, int total){
    int i;

    printf("Existem %d contactos na agenda\n", total);
    for(i=0; i<total; i++)
        printf("%s\t%d\n", p[i].nome, p[i].num);
}

// Adiciona um novo contacto ao vetor dinamico. Os dados são indicados pelo utilizador
// Recebe endereço do vetor e endereço de variavel inteira contento o numero de contactos
// Devolve endereço de vetor depois de efetuada a atualizacao
pct addC(pct p, int *total){
    char nome[200];
    int num;
    pct aux;

    printf("Nome do novo contacto: ");
    scanf(" %[^\n]", nome);
    for (int i = 0; i < (*total);i++) {
        if(strcmp(nome, p[i].nome) == 0) {
            printf("Indique outro nome diferente: ");
            scanf(" %[^\n]", nome);
        }
    }
    printf("Numero do novo contacto: ");
    scanf(" %d", &num);

    // Completar funcao
    aux = realloc(p,sizeof (ct) * (*total+1));
    if (aux == NULL) {
        return p;
    }
    p = aux;
    p[*total].num = num;
    strcpy(p[*total].nome,nome);
    (*total)++;
    return p;
}

// Recebe endereço do vetor, numero de contactos armazenados e nome do contacto a pesquisar
// Devolve o numero de telemovel de um contacto
int getTel(pct p, int total, char *nome){
    int  i;
    for ( i = 0; i < total;i++) {
        if(strcmp(nome,p[i].nome) == 0) {
            return p[i].num;
        }
    }

        printf("Nome nao encontrado");
        return 0;
    }



// Atualiza numero de telemovel de um contacto
// Recebe endereço do vetor, numero de contactos armazenados, nome do contacto a atualizar e novo numero
// Devolve 1 se a atualizacao for efetuada, ou 0, caso contrario
int atualizaTel(pct p, int total, char *nome, int novoT){

    for (int i = 0; i < total; i++) {
        if (strcmp(nome,p[i].nome) == 0) {
            p[i].num = novoT;
            return 1;
        }
    }
    return 0;
}
int getDigitos(int num) {
    int doisdigt = num /10000000;
    return doisdigt;
}
// Recebe endereço do vetor e numero de contactos armazenados 
// Devolve o numero de operadores moveis diferentes que existem no array
int getOperador(pct p, int total){
    int diferentes = 0, digitos_ini[100], numero;
    for (int i = 0; i < 100; i++) {
        digitos_ini[i] = 0;
    }
    for (int i = 0; i < total; i++) {
        numero = getDigitos(p[i].num);
        digitos_ini[numero] = numero;
    }
    return 0;
}


// Eliminar um novo contacto do vetor dinamico
// Recebe endereço do vetor, endereço de variavel inteira contento o numero de contactos e nome do contacto a eliminar
// Devolve endereço de vetor depois de efetuada a atualizacao
pct eliminaC(pct p, int *total, char *nome){
    pct novo;
    int i , j;
    if (*total == 0) {
        return p;
    }
    // verificar se o contacto existe
    novo = malloc(sizeof(ct)*(*total-1));
    if (novo == NULL) {
        return p;
    }
    for(i = 0, j = 0; i < *total;i++) {
        if (strcmp(nome,p[i].nome) != 0)
            novo[j++] = p[i];
    }
    free(p);
    (*total)--;
    return  novo;
}