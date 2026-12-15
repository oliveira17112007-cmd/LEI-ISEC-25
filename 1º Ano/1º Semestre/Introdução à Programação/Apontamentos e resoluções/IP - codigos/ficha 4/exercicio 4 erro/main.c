#include <stdio.h>

int main(void) {
    int m, n, numeros, centenas, dezenas, unidades, soma;

        do{
            printf("Indique o valor de m");
            scanf("%d",&m);
            printf("Indique o valor de n");
            scanf("%d",&n);
        }while(m <= 100 || m > n || n >= 999);
        for ( numeros = m; numeros <= n ; numeros++ ) {
            unidades = numeros % 10;
            dezenas = (numeros/10) % 10;
            centenas = ( numeros / 100);

            soma = ( unidades * unidades * unidades ) + ( dezenas * dezenas * dezenas ) + ( centenas * centenas * centenas );
            if (soma == numeros)
                printf("%d",numeros);
        }



        return 0;

}
