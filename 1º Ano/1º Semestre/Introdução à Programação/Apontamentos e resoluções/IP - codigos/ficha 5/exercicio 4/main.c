#include <stdio.h>

void Linha (int n, int l) {
    for (int j = 0; j < l; j++) {
        for (int i =0; i < n; i++)
        {
            printf("*");
        }
        printf("\n");
    }
}
int main(void) {
    int num, lado;

    printf("Indique o numero de * que deseja digitar: \n");
    scanf("%d", &num);
    printf("Indique a dimensao do lado do quadrado: \n");
    scanf("%d",&lado);
    if (num > 0 || lado > 0)
        Linha (num, lado);
    else
        printf("Digitou um numero invalido!");

    return 0;
}