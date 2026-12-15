#include <stdio.h>
int Divisores(int n) {
    int n_divisores;
    n_divisores = 0;
    for (int i = 1; i <= n; i++) {
        if (n % i == 0) {
            n_divisores++;
        }
    }
    return n_divisores;
}
int main(void) {
    int num, div_num;
    do {
        printf("Indique um numero inteiro positivo\n");
        scanf("%d",&num);
        div_num = Divisores(num);
        if (num > 0) {
            if (div_num == 2) {
                printf("O numero %d e primo!\n", num);
            }
            printf("O numero %d tem: %d divisores\n", num, div_num);
        }
    } while ( num > 0);
    printf("Programa encerrado!");
    return 0;
}
