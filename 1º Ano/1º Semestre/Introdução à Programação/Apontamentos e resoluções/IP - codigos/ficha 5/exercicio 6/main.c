#include <stdio.h>
void Triangulo (int n) {
    int centro, j;
    centro = n/2;
    for(int i = centro; i >= 0 ; i--){
        for(int space = 0; space < centro-i; space++) {
            printf(" ");
        }
        for (int ast = 0; ast < 2*i+1; ast++) {
            if (ast==0 || ast ==2*i) {
                printf("*");
            } else if (ast == centro) {
                for (j =0; j < n-2; j++) {
                    printf("*");
                }
                printf("");

            }else {
                printf(" ");
            }
        }
        printf("\n");
    }

}
int main(void) {
    int num_ast;
    do {
        printf("Indique o numero de asteriscos (numero impar (5-11):\n");
        scanf("%d",&num_ast);
        if (num_ast % 2 == 0 || num_ast < 5 || num_ast > 9) {
            printf("Digitou um numero invalido!\n");
        }

    } while (num_ast % 2 == 0 || num_ast < 5 || num_ast> 9);
    Triangulo(num_ast);
    return 0;
}
