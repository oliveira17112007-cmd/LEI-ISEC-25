#include <stdio.h>
int Validacao() {
    int num;
    do {
        printf("Indique um numero entre [100-999]");
        scanf("%d",&num);
    }while (num <100 || num > 999);
    return (num);
}
int main(void) {

     numero = Validacao(n);


    return 0;
}
