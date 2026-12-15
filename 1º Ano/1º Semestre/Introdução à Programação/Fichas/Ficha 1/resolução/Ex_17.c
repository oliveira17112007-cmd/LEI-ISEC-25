#include <stdio.h>

void main(void)
{
    float altura, peso;
    printf("Insira a altura do atleta: ");
    scanf("%f", &altura);
    printf("Insira o peso do atleta: ");
    scanf("%f", &peso);
    if (70.0f <= peso && peso <= 80.0f) {
        if (1.75f <= altura && altura <= 1.90f) {
            printf("Aceite\n");
        } else {
            printf("RECUSADO POR ALTURA\n");
        }
    } else {
        if (1.75f <= altura && altura <= 1.90f) {
            printf("RECUSADO POR PESO\n");
        } else {
            printf("Totalmente Recusado\n");
        }
    }
}