#include <stdio.h>
#define N 5

int SomaArray (int v1[], int tam) {
    int soma = 0;
    for (int i = 0; i < N; i++) {
        soma = soma + v1[i];
    }
    return soma;
}

int main(void) {
    int vetor [N], soma_elementos;
    for (int j = 0; j <N; j++) {
        printf("Indique os valores de vetor [%d]",j);
        scanf("%d",&vetor[j]);
    }
    soma_elementos = SomaArray(vetor,N);
    printf("A soma de todos os elementos do vetor e : %d", soma_elementos);

    return 0;
}
