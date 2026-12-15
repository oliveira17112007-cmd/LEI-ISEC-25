#include <stdio.h>
int Goldbach(int n) {
    int divisoresp1, divisoresp2, p1,p2;
    for (p1 = 2; p1 <= n/2; p1++) {
        divisoresp1 = 0;
        for (int i = 1; i <= p1; i++) {
            if (p1 % i == 0)
                divisoresp1++;
        }
        if (divisoresp1 == 2) {
            p2 = n-p1;
            divisoresp2 = 0;
            for (int j = 1; j <= p2; j++) {
                if (p2 % j == 0)
                    divisoresp2++;
            }

            if (divisoresp2 == 2) {
                printf("A soma de %d com %d e igual a %d !", p1,p2, n);
                return 1;
            }
        }
    }
        return 0;
}
int main(void) {
    int num;
    do {
        printf("Indique um numero inteiro par superior a 4:\n");
        scanf("%d", &num);
        if ( (num < 4) ||( num % 2 != 0) ){
            printf("Digitou um numero invalido!\n");
        }
    } while ( (num < 4) ||( num % 2 != 0) );
     if ( Goldbach(num) == 0)
         printf ("Nao foi possivel encontrar a soma de dois numeros primos para o numero digitado!");

    return 0;
}
