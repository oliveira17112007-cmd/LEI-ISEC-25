#include <stdio.h>
int ComparaVetores ( int a1[], int b1[], int tam_a, int tam_b) {
    if (tam_a != tam_b) {
        return 0;
    }
    for(int  i = 0; i < tam_a; i++ ) {
        if (b1[i] != a1[i])
            return 0;
    }
    return 1;
}

int main(void) {
    int tam_a, a[tam_a], tam_b, b[tam_b], comparacao;
    printf("Indique a dimensao do vetor a: ");
    scanf("%d",&tam_a);
    printf("Indique a dimensao do vetor b: ");
    scanf("%d",&tam_b);
    for (int i = 0; i < tam_a; i++) {
        printf("Indique os valores de a [%d]\n",i);
        scanf("%d", &a[i]);
    }
    for (int j = 0; j < tam_b ; j++) {
        printf("Indique os valores de b [%d]\n",j);
        scanf("%d", &b[j]);
    }
    comparacao = ComparaVetores(a,b, tam_a, tam_b);
    printf("%d",comparacao);
    if (comparacao == 1)
    printf("\nOs vetores a e b sao iguais!");
    else
        printf("\nOs vetores nao sao iguais!");
    return 0;
}
