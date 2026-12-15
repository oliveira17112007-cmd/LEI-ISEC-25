#include <stdio.h>
int SomaMaior ( int a1 [], int d1) {
    int maior, contador = 1, soma;
    maior = a1[0];
    soma = 0;
    for (int j = 1; j < d1; j++) {
        if (a1[j] > maior) {
            maior = a1 [j];
            contador = 1;
        } else if (a1[j] == maior) {
            contador++;
        }
    }
    soma = contador*maior;
    return soma;
}
int main(void) {
    int d, soma_maior;
    printf("Indique a dimensao do array a: \n");
    scanf("%d",&d);
    int a [d];
    for (int i=0; i < d; i++) {
        printf("Indique os valores de a [%d]", i);
        scanf("%d", &a[i]);
    }
    soma_maior = SomaMaior(a,d);
    printf("A soma dos maiores numeros do array e: %d", soma_maior);

    return 0;
}
