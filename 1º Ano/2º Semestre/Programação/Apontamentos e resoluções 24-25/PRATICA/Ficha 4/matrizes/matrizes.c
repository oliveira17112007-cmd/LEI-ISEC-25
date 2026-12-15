// Programação 2024-25
// Aula 4 - Matrizes

#include <stdio.h>

// Recebe: Dimensões e endereço de uma matriz de inteiros
// A ordem dos parâmetros é crucial: o número de colunas tem que surgir antes do parâmetro que apresenta a matriz à função.
// A função imprime o conteúdo da matriz na consola
void printMat(int nLin, int nCol, int m[][nCol]){
    int i, j;

    for(i=0; i<nLin; i++){
        for(j=0; j<nCol; j++)
            printf("%d\t", m[i][j]);
        putchar('\n');
    }
}

// Recebe: Dimensões e endereço de uma matriz de inteiros
// Recebe: Endereço de 2 variáveis inteiras onde deve colocar os indices das colunas com menor e maior média
// Escreve na consola as médias dos valores de cada coluna
void calcMediaCol(int nLin, int nCol, int m[][nCol], int* iMin, int* iMax){
    int i, j, soma;
    float media, max_media, min_media;
    media = 0;
    *iMax = 0;
    *iMin = 0;
    soma = 0;
    for (i = 0; i< nLin;i++) {
        soma = soma + m[i][0];
        max_media = (float)soma/nLin;
        min_media = (float)soma/nLin;
    }
    for (i = 0; i < nCol;i++) {
        soma = 0;
        for (j = 0; j < nLin; j++ ) {
            soma = soma + m[j][i];
        }
        media = (float) soma /nLin;
        printf("%.2f \t", media);
        if (media > max_media) {
            max_media = media;
            *iMax = i;
        }
        if (media < min_media) {
            min_media = media;
            *iMin = i;
        }
    }
}

// Recebe: Dimensões e endereço de uma matriz de inteiros quadrada
// Efetua a transposicao dos valores na matriz
void tMat(int n, int mat[][n]){
    int i, j, valor;
    for (i = 0; i < n; i++) {
        for ( j = i+1; j < n; j++) {
            valor = mat[i][j]; // armazenar o valor
            mat[i][j] = mat[j][i];
            mat[j][i] = valor;
        }
    }
}
//Recebe: Dimensões e endereço de uma matriz de inteiros
//Verifica se os elemntos da matriz sao unicos
//Devolve 1 se forem e 0 se nao forem
int unicaMat(int nLin, int nCol, int mat[][nCol]) {
    int l, inicio_l;
    for (int i = 0; i < nLin; i++) {
        for (int j = 0; j < nCol-1; j++) {
           for (int k = i; k < nLin; k++) {
               if (k == i) {
                  inicio_l = j+1;
                   } else {
                       inicio_l = 0;
                   }
               for (l = inicio_l; l < nCol; l++) {
                   if (mat [i][j] == mat[k][l]) {
                       return 0;
                   }
               }
               }
           }
        }

    return 1;
}
void reduzMatriz (int M, int mat[M][M], float mat2[M/2][M/2]) {
    int i, j, soma;
    soma = 0;
    for ( i = 0; i < M; i+=2) {
        for (j = 0; j < M; j+=2) {
            soma = mat[i][j] + mat[i][j+1]+mat[i+1][j]+mat[i+1][j+1];
            mat2[i/2][j/2] = soma/4.0;
        }
    }
}
void printMatreal(int nLin, int nCol, float m[][nCol]){
    int i, j;

    for(i=0; i<nLin; i++){
        for(j=0; j<nCol; j++)
            printf("%.1f\t", m[i][j]+0.05);
        putchar('\n');
    }
}

int main() {
    int M = 8;
    int mat1[3][3] = {{1,2,3},{7,8,9},{12,13,14}};
    int mat2[2][5] = {{10,2,13,4,8},{5, 9, 12, 1, 0}};
    int mat3[8][8] = {{0,4,9,3,6,7,2,9},{9,4,7,8,3,4,7,2},{5,1,2,6,3,8,6,2},{7,1,4,8,7,2,0,7},{4,9,3,5,2,1,5,7},{5,3,4,7,8,9,1,0},{2,3,5,6,7,9,2,4},{2,3,4,5,6,7,8,9}};
    float mat_reduzida[4][4];

    int a=-1,b=-1;
    int compara_valores;

    printf("Mat 1:\n");
    printMat(3, 3, mat1);
    printf("\nMat 2:\n");
    printMat(2, 5, mat2);

    calcMediaCol(2, 5, mat2, &a, &b);
    printf("\n\nCol. com menor media: %d\nCol. com maior media: %d\n", a, b);

    tMat(3, mat1);
    printf("\nMat 1 Transposta:\n");
    printMat(3, 3, mat1);

    printf("\n");
    compara_valores = unicaMat(3,3,mat1);
    printf("%d", compara_valores);
    printf("\n");
    reduzMatriz(M,mat3,mat_reduzida);
    printMatreal(4,4,mat_reduzida);

    return 0;
}
