#include <stdio.h>

int main(void) {
    int lim_sup, lim_inf, multiplos;

        do {
            printf("Indique um limite superior");
            scanf("%d",&lim_sup);
            printf("Indique um inferior");
            scanf("%d",&lim_inf);

            if (lim_sup <= lim_inf)
                printf ("Os limites que inseriu nao sao validos ");
    

        } while ( lim_sup < 0 || lim_inf < 0 || lim_sup <= lim_inf);

        for (int i=1; (multiplos = lim_inf * i) <= lim_sup; i++) {
            if (multiplos % 5 == 0 && multiplos % 3 != 0 ) {
                printf("%d", multiplos);
            }
        }


    return 0;
}