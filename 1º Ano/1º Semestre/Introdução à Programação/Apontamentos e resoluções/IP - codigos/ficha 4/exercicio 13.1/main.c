#include <stdio.h>

int main(void) {
    int numero, soma = 0;
    printf("Digite um numero");
    scanf("%d", &numero);
    while (numero >0 ) {
        soma = soma + ( numero % 10);
        numero = numero/10;
    }
    printf("A soma dos digitos e %d", soma);
    return 0;
}
