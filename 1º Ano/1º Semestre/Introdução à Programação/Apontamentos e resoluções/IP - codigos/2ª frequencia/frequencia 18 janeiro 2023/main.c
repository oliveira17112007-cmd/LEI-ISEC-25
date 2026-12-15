#include <stdio.h>
#define TAM 15
int ContaOcorrencias (int nums[], int tam, int numero) {
    int ocorrencias = 0;
    for (int i = 0; i < tam; i++) {
        if (nums [i] == numero)
            ocorrencias++;
    }
    return ocorrencias;
}
void main(void) {
    int  maximo, minimo, moda, conta_moda, cont_ocorrencias;
    int vetor [TAM] = {-1,-2,4,3,-6,6,6,-9,-3,-7,6,-3,7,-4,6};
    maximo = vetor [0];
    minimo = vetor [0];
    for (int i = 1; i < TAM; i++) {
        if (maximo < vetor[i])
            maximo = vetor[i];
        if (minimo > vetor [i])
            minimo = vetor [i];
    }
    moda = vetor[0];
    conta_moda = 1 ;
    for (int j =1; j < TAM; j++) {
        cont_ocorrencias = ContaOcorrencias(vetor, TAM, vetor [j] );
        if (cont_ocorrencias > conta_moda) {
            conta_moda = cont_ocorrencias;
            moda = vetor [j];
        }
    }
    printf("\n Conjunto a considerar:");
    for (int x = 0; x < TAM; x++) {
        printf("%d  ", vetor[x]);
    }
    printf("\n Moda: %d, Maximo: %d, Minimo: %d", moda,maximo,minimo);
}
