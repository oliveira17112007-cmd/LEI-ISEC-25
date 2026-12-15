#include <stdio.h>

int main(void) {
    int numero, divisor;
    do {
        printf("Indique um numero");
        scanf("%d", &numero);
        for (divisor = 1; divisor <= numero; divisor++ ) {
            if ( numero % divisor == 0 )
                printf("divisores: %d \n", divisor);
        }
    }while( numero != 0);
    return 0;
}
