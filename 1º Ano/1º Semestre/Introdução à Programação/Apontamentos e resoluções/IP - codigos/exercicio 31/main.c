#include <stdio.h>

int main(void) {
    int n, divisor = 1;
    printf("Digite um numero: ");
    scanf("%d", &n);
    do {

        if (n % divisor == 0) {
            printf("O numero %d e divisor\n", divisor);
        }
        divisor++;
    } while (divisor <= n);


    return 0;
}
