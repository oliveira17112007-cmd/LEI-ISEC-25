#include <stdio.h>

int main(void) {
    int n_noites;
    float cobranca, preco_total=0;
    printf("Indique o numero de noites no hotel");
    scanf("%d", &n_noites);
    for ( int i = 1 ; i <= n_noites; i++ ) {
        cobranca = 50 / i;
        printf("O preco da noite %d e : %.2f \n", i, cobranca);
        preco_total = preco_total + cobranca;
    }
    printf("O preco total e : %.2f ", preco_total);

    return 0;
}
