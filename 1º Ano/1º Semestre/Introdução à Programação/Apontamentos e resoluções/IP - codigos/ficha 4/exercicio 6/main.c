#include <stdio.h>

int main(void) {
    int numero, divisor;
    printf("Indique um numero");
    scanf("%d", &numero);
    for (divisor = 1; divisor <= numero; divisor++ ) {
        if ( numero % divisor == 0 )
            printf("divisores: %d \n", divisor);
    }
    return 0;
}
