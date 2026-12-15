#include <stdio.h>
#define TAM 6
int SomaMaior (int a1 [], int tamanho) {
    int maior = a1[0], contador = 1, soma;
    soma = maior;
    for (int j = 1; j < tamanho; j++) {
        if (maior < a1[j]) {
            maior = a1[j];
            contador = 1;
        } else if (maior == a1[j])
            contador++;
    }
    soma = maior*contador;
    return soma;

}

int main(void) {
    int a[TAM], soma_maior;
    for (int i=0; i < TAM; i++) {
        printf("Indique o elemento a[%d] \n",i);
        scanf("%d", &a[i]);
    }
    soma_maior = SomaMaior(a, TAM);
    printf("A soma de todas as ocorrencias do maior numeron do vetor e: %d", soma_maior);
    return 0;
}
