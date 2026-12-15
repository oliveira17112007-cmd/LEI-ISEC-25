// Programação 2024/25
// Aula Prática 3 - Ponteiros e Endereços: Comunicação entre funções e manipulação de tabelas

#include <stdio.h>
void imprimeTab ( int *tab, int tam) {
    for (int i = 0; i < tam; i++) {
        printf("%d ",tab[i]);
    }
}
// Exercicio 3
// Recebe: Endereços/ponteiros para 3 variáveis do tipo float
// Deve efetuar a rotação de valores entre essas variáveis
void rotacao(float *p1, float *p2, float *p3){
  float aux1, aux2;
  aux1 = *p1;
  aux2 = *p2;
  *p1 = *p3;
  *p2 = aux1;
  *p3 = aux2;


}

// Exercicio 4
// Recebe: Endereço inicial de uma tabela de inteiros, tamanho da tabela e endereços de 4 variáveis inteiras
// Deve colocar nas variáveis referenciadas pelos 4 ponteiros:
// número de pares, de impares, maior valor e posição do maior valor
void conta(int *t, int tam, int *np, int *ni, int *maior, int *pos){
    for (int i = 0; i < tam; i++) {
        if (t[i] % 2 == 0) {
            (*np)++;
        }else {
            (*ni)++;
        }
    }
    *maior = t[0];
    for (int i = 1; i < tam; i++) {
        if (t[i] > *maior) {
            *maior = t[i];
            *pos = i;
        }
    }
}


// Exercicio 5
// Recebe: Endereço inicial e tamnaho de uma tabela de inteiros e endereços de 2 variáveis inteiras
// Deve colocar nas variáveis referenciadas pelos 2 ponteiros o maior e segundo maior elementos existentes na tabela
void procuraDupla(int *tab, int tam, int *prim, int *seg){
    *prim = tab[0];
    *seg = tab [1];
    for (int i = 1; i < tam; i++) {
        if ( tab[i] > *prim) {
            *seg = *prim;
            *prim = tab[i];
        }if (tab[i] > *seg && tab[i] < *prim) {
            *seg = tab[i];
        }
    }
}
//Exercicio 6
//Recebe:  nome e a dimensão de uma tabela unidimensional de números inteiros
// Deve colocar a zero todos os elementos cujo valor seja inferior à média dos valores armazenados nessa tabela
void colocaZeros(int *tab, int tam) {
    float media;
    int soma = 0;
    for (int i = 0; i < tam; i++) {
        soma += tab[i];
    }
    media = (float)soma/tam;
    for (int i = 0; i < tam; i++) {
        if (tab[i] < media) {
            tab[i] = 0;
        }
    }
    imprimeTab(tab, tam );
}
//Exercicio 7
// Recebe  os nomes e as dimensões de dois vetores de inteiros
// Devolve 0 se forem diferentes e 1 se forem iguais
int verificaIguais( int *tab,int *t, int tam1, int tam2) {
    if (tam1 != tam2)
        return 0;
    for (int i = 0; i < tam1; i++) {
            if (tab[i] != t[i])
                return 0;
    }
        return 1;

}
//Exercicio 8
// Recebe: 2 tabelas de inteiros
// Deve contar quantos elementos elas têm em comum
int comuns (int *tabA, int tamA, int *tabB, int tamB) {
    int contador = 0;
    for (int i = 0; i < tamA; i++) {
        for (int j = 0; j < tamB; j++) {
            if (tabA[i] == tabB[j]) {
                contador++;
            }
        }
    }
    return contador;
}
void Desloca1 (int *tab, int tam) {
    int primeiro = tab[tam-1];
    for (int i = tam-1; i > 0; i--) {
        tab[i] = tab[i-1];
    }
    tab[0] = primeiro;
}
void deslocaVarios(int *tab, int tam, int n) {
    if (n >= tam)
        return;
    int contador = 0;
    while ( contador < n) {
        Desloca1(tab, tam);
        contador++;
    }
}

// Deve testar o código das funções com as 3 tabelas exemplificadas na função main()

int main(){
    float x=1.2, y=4.9, z=-2.3;

    int tab1[10] = {12, 7, 9, 4, 1, 4, 41, 7, 21, 14};
    int tab2[5] = {-2, -7, -8, -9, -1};
    int tab3[8] = {12, 10, 11, 5, 8, 3, -4, -1};
    int tab4 [10] = {1,3,7,5,2,10,9,7,7,1};
    int tab5 [10] = {1,3,7,5,2,10,9,7,7,1};
    int tab6[6] = {-2,-7,-8,-9,-1,-12};
    int pares=0, impares=0, maior=0, posMaior=0;
    int prim=0, seg=0;

    printf("Antes: X=%.1f\tY=%.1f\tZ=%.1f\n", x, y, z);

    // Colocar a chamada da funcao rotacao()
    rotacao(&x,&y,&z);

    printf("Depois: X=%.1f\tY=%.1f\tZ=%.1f\n", x, y, z);

    // Colocar chamada da funcao conta()
    conta(tab4,10, &pares,&impares,&maior,&posMaior);
    printf("Pares: %d\tImpares: %d\t, Maior: %d\t, Posicao: %d\n", pares, impares, maior, posMaior);

    // Colocar chamada da funcao procuraDupla()
    procuraDupla(tab3,8, &prim, &seg);
    printf("Maior: %d\t, Segundo Maior: %d\n", prim, seg);

    // Colocar chamada da funcao colocaZeros()
    colocaZeros(tab1,10);

    // Colocar a chamada a funcao verificaIguais()
    int resultado;
    resultado = verificaIguais(tab5,tab4,10,10);
    printf("\nresultado: %d",resultado);

    // Colocar a chamada a funcao comuns ()
    int elementos_comuns = comuns(tab2,5,tab6,6);
    printf("\nExistem %d elementos iguais", elementos_comuns);

    // Colocar a chamada a funcao Desloca1
    printf("\n");
    Desloca1(tab2,5);
    imprimeTab(tab2, 5);
    printf("\n");
    // Colocar a chamada a funcao deslocaVarios
    deslocaVarios(tab6,6,2);
    imprimeTab(tab6, 6);
    return 0;
}