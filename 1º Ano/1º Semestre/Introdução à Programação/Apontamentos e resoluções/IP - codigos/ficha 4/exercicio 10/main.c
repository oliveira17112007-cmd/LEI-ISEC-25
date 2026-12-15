#include <stdio.h>

int main(void) {
    float numero, ultimo=0, soma=0, media, contador = 0;
    do {
        printf ("Indique um numero");
        scanf("%f", &numero);
        if ( numero > ultimo) {
            ultimo = numero;
            soma = soma + numero;
            contador++;
            media = soma/contador;
        }
    }while ( ultimo <= numero );

    printf("Soma: %f Media: %f", soma, media);

    return 0;

}
