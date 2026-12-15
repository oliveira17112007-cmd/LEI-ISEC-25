#include <stdio.h>

int main(void) {
    int numero, tamanho = 0, maior_numero=0, posicao;
    do {
        printf ("Introduza um numero");
        scanf ("%d",&numero);
        if ( numero > 0) {
            tamanho = tamanho + 1;
        } if (tamanho == 1) {
            maior_numero = numero;
            posicao = tamanho;
        } else if (numero > maior_numero){
            maior_numero = numero;
            posicao = tamanho;
        }
    } while ( numero !=0);
    printf("Maximo: %d Posicao: %d  Tamanho: %d ", maior_numero, posicao, tamanho);

    return 0;
}
