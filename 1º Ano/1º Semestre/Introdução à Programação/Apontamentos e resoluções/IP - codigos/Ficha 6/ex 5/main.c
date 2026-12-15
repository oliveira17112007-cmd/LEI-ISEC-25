#include <stdio.h>

int main(void) {
    int num, tamanho, digitos[tamanho], i, j, capicua;
    tamanho = 0;
    printf("Indique um numero positivo \n");
    scanf("%d", &num);
    while (num > 0) {
        digitos [tamanho] = num % 10;
        num = num / 10;
        tamanho++;
    }
    i = 0;
    j = tamanho - 1;
    capicua =1;
    do {
        if (digitos [i] != digitos[j] ) {
            capicua =  0;
            printf("O numero nao e capicua!");
        }
        i++;
        j--;
    }while ( i < tamanho /2 );
    if (capicua == 1)
        printf("Capicua!");






    return 0;
}
