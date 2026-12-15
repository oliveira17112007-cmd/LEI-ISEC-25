#include <stdio.h>
int PosicaoMaiorElemento (int a1[], int d1) {
    int maior;
    maior = 0;
    for (int j = 1; j < d1; j++) {
        if (a1[j] >= a1[maior])
            maior = j;
    }
    return maior;
}
int main(void) {
    int d, posicao_maior;
    printf("Indique a dimensao do vetor:\n");
    scanf("%d",&d);
    int a [d];
    for (int i = 0; i < d;i++) {
        printf("Indique os valores de a[%d]:\n",i);
        scanf("%d", &a[i]);
    }
    posicao_maior = PosicaoMaiorElemento(a,d);
    printf("A posicao do maior elemento e: %d", posicao_maior);

    return 0;
}
