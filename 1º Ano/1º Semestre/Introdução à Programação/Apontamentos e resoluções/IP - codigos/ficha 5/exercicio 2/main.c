#include <stdio.h>
int Limites (int n, int limite1 ,int limite2 ) {
    int estado;
    if (n >= limite1 && n <= limite2) {
        estado = 1;
    } else
        estado = 0;


    return (estado);
}

int main(void) {
    int numero, inferior, superior, resultado;
    printf("Indique um numero inteiro :");
    scanf("%d", &numero);
    printf("Indique o limite inferior : ");
    scanf("%d", &inferior);
    printf("Indique o limite superior : ");
    scanf("%d", &superior);
    resultado = Limites (numero, inferior,superior);
    printf("%d \n",resultado);
    if (resultado == 1) {
        printf("O numero esta dentro dos limites");
    }else if (resultado == 0)
        printf("O numero nao esta dentro dos limites ");


    return 0;
}
