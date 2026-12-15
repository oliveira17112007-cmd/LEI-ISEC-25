#include <stdio.h>
int ValorMax (int seq) {
    int num_seq,maximo, contador = 1;
    printf("Indique %d numeros inteiros\n",seq);
    scanf ("%d",&num_seq);
    maximo = num_seq;

    for (int i = 1; i < seq; i++) {
        scanf ("%d",&num_seq);
        if (num_seq > maximo) {
            maximo = num_seq;
            contador = 1;
        }
        else if (num_seq == maximo) {
            contador++;

        }
    }
    return contador;
}

int main(void) {
    int dim, nvalor_maximo;
    printf("Indique a dimensao da sequencia:\n");
    scanf("%d", &dim);
    nvalor_maximo = ValorMax(dim);
    printf("O valor maximo apareceu %d vezes!", nvalor_maximo );
    return 0;
}
