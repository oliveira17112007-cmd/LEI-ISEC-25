#include <stdio.h>
void Linha (int n) {
    for (int i =0; i < n; i++)
    {
        printf("*");
    }
}
int main(void) {
    int num;

    printf("Indique o numero de * que deseja digitar: \n");
    scanf("%d", &num);
    if (num > 0)
        Linha (num);
    else
        printf("Digitou um numero invalido!");

    return 0;
}
