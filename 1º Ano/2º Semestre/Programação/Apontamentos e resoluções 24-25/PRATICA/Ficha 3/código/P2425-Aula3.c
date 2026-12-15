// Programação 2024/25
// Aula Prática 3 - Ponteiros e Endereços: Comunicação entre funções e manipulação de tabelas

#include <stdio.h>

// Exercicio 3
// Recebe: Endereços/ponteiros para 3 variáveis do tipo float
// Deve efetuar a rotação de valores entre essas variáveis
void rotacao(float *p1, float *p2, float *p3){
 float auxiliar1, auxiliar2;
    auxiliar1 = *p1;
    auxiliar2 = *p2;
    *p2 = auxiliar1;
    *p1 = *p3;
    *p3 = auxiliar2;



}

// Exercicio 4
// Recebe: Endereço inicial de uma tabela de inteiros, tamanho da tabela e endereços de 4 variáveis inteiras
// Deve colocar nas variáveis referenciadas pelos 4 ponteiros:
// número de pares, de impares, maior valor e posição do maior valor
void conta(int *t, int tam, int *np, int *ni, int *maior, int *pos){
    int i, j;
    *maior = t[0];
    for (i = 0; i <tam;i++) {
        if (t[i] % 2 == 0) {
            (*np)++;
        } else
            (*ni)++;
    }
    for (j = 0; j < tam; j++) {
        if (t[j] > *maior){
            *maior = t[j];
            *pos = j;
    }

    }

}


// Exercicio 5
// Recebe: Endereço inicial e tamnaho de uma tabela de inteiros e endereços de 2 variáveis inteiras
// Deve colocar nas variáveis referenciadas pelos 2 ponteiros o maior e segundo maior elementos existentes na tabela
void procuraDupla(int *tab, int tam, int *prim, int *seg){
    int i;
    *prim = tab[0];
    *seg = tab[1];
    for (i = 0; i < tam; i++) {
        if ( *prim < tab [i]) {
            *seg = *prim;
            *prim = tab[i];
        }else if (tab[i] > *seg && tab[i] < *prim) {
            *seg = tab[i];
        }
    }
}
// Exercicio 6
void colocaZeros ( int *tab, int tam) {
    int i, soma;
    float media;
    soma  = 0;
    media = 0;
    for (i = 0; i< tam; i++) {
        soma = soma + tab[i];
    }
    media = (float)soma/tam;
    for (i = 0; i < tam; i++) {
        if (tab[i] < media)
            tab[i] = 0;
    }
}
// Exercício 9
void desloca(int *v, int tam, int shift) {
    int i,j, primeiro;

    if ( shift < tam ){
        for (j = 0; j < shift;j++) {
            primeiro = v[tam-1];
            for (i = tam-1; i >= 0; i--) {
                v[i] = v[i-1];
            }
            v[0] = primeiro;
        }
    }
}

// função imprime array
void imprimeArray( int tab[], int tam) {
    int i;
    for ( i = 0 ; i < tam; i++) {
        printf("%d ",tab[i]);
    }
}

// Deve testar o código das funções com as 3 tabelas exemplificadas na função main()

int main(){
    float x=1.2, y=4.9, z=-2.3;

    int tab1[10] = {12, 7, 9, 4, 1, 4, 41, 7, 21, 14};
    int tab2[5] = {-2, -7, -8, -9, -1};
    int tab3[8] = {12, 10, 11, 5, 8, 3, -4, -1};

    int pares=0, impares=0, maior=0, posMaior=0;
    int prim=0, seg=0;

    printf("Antes: X=%.1f\tY=%.1f\tZ=%.1f\n", x, y, z);

    // Colocar a chamada da funcao rotacao()
    rotacao(&x,&y,&z);
    printf("Depois: X=%.1f\tY=%.1f\tZ=%.1f\n", x, y, z);

    // Colocar chamada da funcao conta()
    conta(tab1,10,&pares,&impares,&maior,&posMaior);
    printf("Pares: %d\tImpares: %d\t, Maior: %d\t, Posicao: %d\n", pares, impares, maior, posMaior);

    // Colocar chamada da funcao procuraDupla()
    procuraDupla(tab3,8,&prim, &seg);
    printf("Maior: %d\t, Segundo Maior: %d\n", prim, seg);

    // função colocaZeros
    colocaZeros(tab1,10);
    imprimeArray(tab1,10);

    printf("\n");

    // função desloca
    desloca(tab2, 5,2);
    imprimeArray(tab2,5);
    return 0;
}