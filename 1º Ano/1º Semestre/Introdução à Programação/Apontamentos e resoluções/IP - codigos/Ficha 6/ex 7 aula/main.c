#include <stdio.h>
#define N 4
int MaiorElemento (int v1[], int tamanho) {
    int maior = v1[0], posicao = 0 ;
    for (int i = 1; i < tamanho; i++) {
        if (maior <= v1[i]) {
            maior = v1[i];
            posicao = i;
        }
    }
    return posicao;
}
void DeslocaElemtos (int v1[], int tamanho) {
    int ultimo;
    ultimo = v1[tamanho-1];
    for (int j = tamanho-2; j >= 0; j--) {
        v1 [j+1] = v1 [j];
    }
    v1 [0]= ultimo;
    
}

int main(void) {
    int v[N], posicao_maior;
    for (int j = 0; j <N; j++) {
        printf("Indique os valores de v[%d]",j);
        scanf("%d", &v[j]);
    }
    posicao_maior = MaiorElemento(v, N);
    while (posicao_maior != N-1) {
        DeslocaElemtos(v,N);
        posicao_maior = MaiorElemento(v, N);
        }
    printf("Vetor apos rotacoes: \n");
    for (int i = 0; i<N; i++) {
        printf("%d", v[i]);
    }


    /* DeslocaElemtos(v, N );
    printf("A posicao do maior elemento e %d \n",posicao_maior);
    printf ("Vetor deslocado para a direita:\n");
    for (int i = 0; i < N; i++) {
        printf ("%d", v[i]);
    }*/
    return 0;
}
