#include <stdio.h>
 int N_digitos (int n) {
    int i = 0;
    while (n > 0) {
        n = n/10;
        i++;
    }
        return (i);
    }
int main(void) {
    int num, n_digitos;
    printf("Indique um numero inteiro positivo\n");
    scanf("%d",&num);
    n_digitos = N_digitos(num);
    printf("O numero de digitos e: %d", n_digitos);
    return 0;
}
