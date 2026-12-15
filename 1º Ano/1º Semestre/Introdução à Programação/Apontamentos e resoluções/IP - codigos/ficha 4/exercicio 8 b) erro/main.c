#include <stdio.h>

int main(void) {

    int m, n, divisor, soma_divisor = 0, numero;

        printf("Indique o valor de m");
        scanf("%d", &m);
        printf("Indique o valor de n");
        scanf("%d", &n);

        for( numero = m;  numero <= n; numero++) {
            soma_divisor=0;

            for (divisor = 1; divisor < numero; divisor++ ) {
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
        }

    return 0;
}
