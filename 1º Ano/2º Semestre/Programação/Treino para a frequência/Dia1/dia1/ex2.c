#include <stdio.h>

int maior(int a[], int tam){
    int i,maior=a[0];
    for (i=0;i<tam;i++){
        if (a[i]>maior){
            maior= a[i];
        }
    }
    return maior;
}

int posMaior(int a[], int tam){
    int i,maior=a[0],m_indice;
    for(i=0;i<tam;i++){
        if (a[i]>maior){
            maior= a[i];
            m_indice=i;
        }
    }
    return m_indice;
}

int contamaior(int a[], int tam){
    int i,maior=a[0],conta_maior=0;
    for (i=0;i<tam;i++){
        if (a[i]>maior){
            maior= a[i+1];
        }
    }
    for (i=0;i<tam;i++){
        if (a[i]==maior){
            conta_maior++;
        }
    }
    return conta_maior;
}