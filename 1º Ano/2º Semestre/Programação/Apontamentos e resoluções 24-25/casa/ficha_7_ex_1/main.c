#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int num;
    char nome[15];
} agenda;
agenda* adicionaContacto (agenda *tab, int *total) {
    agenda *aux;
    char novo_nome[15];
    int numero;
    printf("Nome do novo contacto: \n");
    scanf(" %[^\n]",novo_nome);
    for (int i  = 0; i < *total; i++) {
        if (strcmp(novo_nome,(tab[i]).nome) == 0) {
            printf("Indique um novo nome:\n");
            scanf(" %[^\n]",novo_nome);
        }
    }
    printf("Indique o numero:\n");
    scanf("%d",&numero);
    aux = realloc(tab,sizeof(agenda)* (*total+1));
    if (aux != NULL) {
        tab = aux;
        strcpy(tab[*total].nome,novo_nome);
        tab[*total].num = numero;
        (*total)++;
    }
    return tab;
}
void mostraTodos(agenda *tab, int total){
    int i;
    if (total == 0) {
        printf("Nao existem contactos");
        return;
    }
    for (i = 0; i < total; i++) {
        printf("Nome: %s \t Numero: %d \n",tab[i].nome,tab[i].num);
    }
}
int procuraContacto( agenda *tab, int total, char *nome) {
    int i;
    int contacto;
    for (i = 0; i < total && strcmp(nome,tab[i].nome)!= 0; i++)
        ;
    if (i == total) {
        printf("Contacto nao encontrado!\n");
        return -1;
    }
    contacto = tab[i].num;
    return contacto;
}
int atualizaContacto(agenda *tab, int total, char *nome, int novo_num) {
    int i;
    for (i = 0; i < total && strcmp(nome, tab[i].nome) != 0; i++)
        ;
    if (i == total) {
        printf("Nome nao encontrado!\n");
        return 0;
    }
    tab[i].num = novo_num;
    return 1;
}
int getDigitos(int n) {
    int dois_digitos;
    dois_digitos = n/10000000;
    return dois_digitos;
}
int nOperadoras( agenda *tab, int total) {
    int prim_digitos[100], digitos, contador = 0;
    for (int i  = 0; i < 100; i++) {
        prim_digitos[i] = 0;
    }
    for (int i = 0; i <total;i++) {
       digitos =  getDigitos(tab[i].num);
        prim_digitos[digitos] = digitos;
    }
    for (int i = 0; i < 100; i++) {
        if (prim_digitos[i] != 0) {
            contador++;
        }
    }
    return contador;
}
agenda* eliminaContactos( agenda *tab,int *total,char *nome) {
    int i;
    agenda *aux, t;
    for (i = 0; i < *total && strcmp(nome, tab[i].nome) != 0; i++)
        ;
    if (i == *total) {
        printf("\nContacto nao encontrado!\n");
        return tab;
    }
    if (*total == 1) {
        free (tab);
        *total = 0;
        return NULL;
    }
    t = tab[i];
    tab[i] = tab[*total-1];
    aux = realloc(tab, sizeof(agenda)*(*total-1));
    if (aux != NULL) {
        tab = aux;
        (*total)--;
    }else {
        tab[i] = t;
    }
    return tab;
}
agenda* eliminaContactos2(agenda *tab, int *total, char*nome) {
    int i,j;
    agenda *aux;
    for (i = 0; i < *total && strcmp(nome, tab[i].nome) != 0; i++)
        ;
    if (i == *total) {
        printf("\nContacto nao encontrado!\n");
        return tab;
    }
    if (*total == 1) {
        free (tab);
        *total = 0;
        return NULL;
    }
    aux = malloc(sizeof(agenda)*(*total-1));
    if (aux != NULL) {
    for(int i = 0, j=0; i < *total;i++) {
        if(strcmp(nome,tab[i].nome) != 0) {
            aux[j] = tab[i];
            j++;
        }
    }
    }
    free(tab);
    (*total)--;
    return aux;
}
int main(void) {
    agenda *tab = NULL;
    int total = 0;
    tab = adicionaContacto(tab,&total);
    tab = adicionaContacto(tab,&total);
    mostraTodos(tab, total);
    //printf("Contacto: %d",procuraContacto(tab,total,"ana"));
    //printf("\nAtualizacao: %d\n",atualizaContacto(tab,total,"ana",910000000));
    //mostraTodos(tab,total);
    //printf("Numero de operadoras: %d",nOperadoras(tab,total));
    eliminaContactos(tab,&total,"ana");
    mostraTodos(tab,total);
    free(tab);
    return 0;
}
