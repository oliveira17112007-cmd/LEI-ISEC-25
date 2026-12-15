#include <stdio.h>
void Losango (int h) {
    int centro;
    centro = h/2;
    for (int quebral = 0; quebral <= centro; quebral++  ){
        for (int space = 0; space < centro - quebral; space++) {
            printf(" ");
        }
            for (int ast = 0; ast < 2 * quebral + 1 ; ast ++) {
                printf("*");
            }
        printf("\n");
    }
    for (int quebral1 = centro-1 ; quebral1 >= 0; quebral1--) {
        for (int space1 = 0; space1 < centro-quebral1; space1++) {
            printf(" ");
        }
        for (int ast1 = 0; ast1 < 2*quebral1+1; ast1++) {
            printf("*");
        }
        printf("\n");
    }
}
int main(void) {
    int altura;
    do {
        printf("Indique a altura do losango: \n");
        scanf("%d",&altura);
        if (altura % 2 ==0) {
            printf("Digitou uma altura invalida!\n");
        }
    }while (altura %2 == 0);
    Losango(altura);
    return 0;
}
