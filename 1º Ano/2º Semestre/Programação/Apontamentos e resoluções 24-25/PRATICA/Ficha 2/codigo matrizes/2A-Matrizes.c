// Programação 2024/25
// Aula Prática 2A - Matrizes

#include <stdio.h>

// Recebe: Matriz de inteiros mat com 3 colunas e nLin linhas
// Mostra na consola os valores armazenados na matriz
void printMat(int mat[][3], int nLin){
    int i, j;

    for(i=0; i<nLin; i++){
        for(j=0; j<3; j++)
            printf("%d\t", mat[i][j]);
        putchar('\n');
    }
}

// Recebe: Matriz de inteiros mat com 3 colunas e nLin linhas
// Preenche a matriz de acordo com as regras definidas nos exercícios 2 e 3 da ficha prática 2
void preencheMat(int mat[][3], int nLin){
    int i,j,flag,d,ePrimo;
   for ( i = 0; i < nLin; i++) {
       do {
           printf("Indique um valor para a linha %d\n",i);
           scanf("%d",&mat[i][0]);
           //numeros entre 1 e 100
           flag = mat [i][0] < 1 || mat[i][0] > 100;
           ePrimo = 1;
           if (mat[i][0] == 1)
               ePrimo = 0;
           else
               for (d = 2; d <= mat [i][0]/2;d++)
                   if (mat[i][0]%d == 0)
                       ePrimo = 0;
           for (j = 0; j < i && !flag && ePrimo; j++)
               flag = (mat[j][0] == mat[i][0]);
           if (flag || !ePrimo)
               printf("Valor invalido\n");
       }while (flag || !ePrimo);
       mat[i][1] = mat [i][0]*mat [i][0];
       mat[i][2] = mat [i][1]*mat [i][0];
   }
}

int main(){

    int m1[4][3] = {{1,2,3},{6,7,8},{10,11,12},{20,30,40}};
    int m2[10][3] = {0};

    printMat(m1, 4);

    // Chamada da função dos exercicios 2 e 3
    preencheMat(m2, 10);
    printf("\nMatriz preenchida:\n");
    printMat(m2, 10);

    return 0;
}
