#include <stdio.h>
float Quadrado ( float n ) {
    float quad;
    quad = n * n;
    return (quad);
}
int main(void) {
    float num, quadrado_num;
    do {
        printf("Indique um numero:\n ");
        scanf("%f", &num);
        if (num != 0) {
            quadrado_num = Quadrado(num);
            printf("O quadrado do numero que digitou e: %.2f \n", quadrado_num);
        }
    } while (num != 0);
        printf("Programa encerrado");
    return 0;
}
