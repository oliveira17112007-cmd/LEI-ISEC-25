#include <stdio.h>

int main(void) {
   int numero, soma=0;
    printf("Digite um numero");
    scanf("%d", &numero);
    for (;numero > 0; numero = numero / 10) {
        soma = soma + (numero % 10);
    }
    printf("A soma dos digitos e %d", soma);

    return 0;
}
