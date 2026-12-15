#include <stdio.h>

int soma(int vet[], int tam) {
    int i,soma=0;
    for(i=0; i<tam; i++) {
        soma+=vet[i];
    }
    return soma;
}

int media(int vet[], int tam) {
    int i,soma=0,media=0;
    for(i=0; i<tam; i++) {
        soma+=vet[i];
    }
    media=soma/tam;
    return (float)media;
}

int par_impar(int vet[], int tam) {
    int i,impares=0,pares=0;
    for(i=0; i<tam; i++) {
        if (vet[i]%2==1) {
            impares++;
        }
        else {
            pares++;
        }
    }
    printf("Foram inseriods %d nº impares e %d nº pares",impares,pares);

    return 0;
}