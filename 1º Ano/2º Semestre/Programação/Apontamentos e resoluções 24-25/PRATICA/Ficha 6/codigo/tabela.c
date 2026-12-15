#include <stdio.h>
#include "tabela.h"

void printV(ret a[], int total){
    int i;

    printf("Existem %d retangulos na tabela\n", total);
    for(i=0; i<total; i++) {
        printf("R. %d\n", i);
        printRet(a[i]);
    }
}

int addRet(ret a[], int *total){
    if (*total >= 10) {
        return 0;
    }
    initRet(&a [*total]);
    (*total)++;
    return 1;
}

void duplicaAltLarg(ret a[], int total){
    for ( int i = 0; i < total; i++) {
        if (areaR(a[i]) %2 == 0) {
            a[i].alt = a[i].alt*2;
            a[i].larg = a[i].larg*2;
        }
    }
}


int quadrante1(ret a[], int total){
    int contador = 0;
    for (int i = 0; i < total; i++)
        if (quadrante(a[i].canto) == 1) {
            contador++;
        }
    return contador;
}

void eliminaMenor(ret a[], int *total){
    int menor = areaR(a[0]), indice = 0;
    for (int i = 0; i < *total; i++) {
        if (menor > areaR(a[i+1])) {
            menor = areaR(a[i+1]);
            indice = i;
        }
    }
    a[indice] = a[*total-1];
    (*total)--;

}

void eliminaVarios(ret a[], int *total, int lim){
    int contador = 0;
    ret tab_auxiliar[10];
    for (int i = 0; i < *total; i++) {
        if (areaR(a[i])>lim){
            tab_auxiliar[contador]= a[i];
            contador++;
        }
    }
    *total = contador;
    for (int i = 0; i < *total; i++) {
        a[i] = tab_auxiliar[i];
    }
}
void inverterR (ret a[], int total) {
    ret auxiliar;
    for (int i = 0; i < total-1; i++){
        for (int j = total-1; j > 0; j--) {
            auxiliar = a[i];
        }
    }

}