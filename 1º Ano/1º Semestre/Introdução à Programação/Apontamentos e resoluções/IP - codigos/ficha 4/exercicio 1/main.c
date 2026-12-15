#include <stdio.h>

int main(void) {
    int numero, multiplos, contador = 0, n_linhas = 5, n_colunas = 5, ultimo = 0;
    printf("Indique um numero");
    scanf("%d", &numero);

    for (int i = 1; i <= 25; i++ ){
        printf(" %4d",numero*i);
        /*if (i % 5 == 0);
        printf("\n");*/
    }





    /*for (int i = 1; i <= n_linhas; i++) {
        for (int j = 1; j <= n_colunas; j++) {
            printf("Multiplo %d: %d    ", j + ((i - 1) * n_linhas), ultimo + (numero * j));
        }
        printf("\n");
        ultimo = numero * n_linhas * i;
    }*/


    return 0;
}
