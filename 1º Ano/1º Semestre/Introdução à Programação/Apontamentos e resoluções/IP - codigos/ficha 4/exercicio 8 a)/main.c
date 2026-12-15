#include <stdio.h>

int main(void) {
    int numero, divisor, soma_divisor = 0;
    printf("Indique um numero inteiro");
    scanf("%d", &numero);
    for( divisor = 1; divisor <= numero; divisor++) {
        if ( numero % divisor == 0) {
            soma_divisor = soma_divisor + divisor;
        }
        }
        if ( soma_divisor == numero)
            printf("O numero: %d e perfeito", numero);
        if ( soma_divisor > numero )
            printf("O numero: %d e abundante", numero);
        if ( soma_divisor < numero)
            printf("O numero: %d e reduzido", numero);

    return 0;
}
