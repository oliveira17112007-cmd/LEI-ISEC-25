#include <stdio.h>

void main(void) {
    int i = 0, et = 0, energia, sobra, horas_sobra, horas, media;

    while (i < 5) {
        energia = 0;
        i = i + 1;

        // Ler energia válida entre 20 e 50
        while (energia < 20 || energia > 50) {
            printf("\nFicha %d - Introduza energia (20 a 50): ", i);
            scanf("%d", &energia);
        }

        // Somar energia total
        et = et + energia;

        // Verificar se passou do limite de 200
        if (et > 200) {
            printf("\nQuantidade indisponível!\n");
            sobra = et - 200;
            horas_sobra = sobra * 1.35;
            media = sobra / i;
            printf("Sobra: %d wh (%d minutos) média %d wh\n", sobra, horas_sobra, media);
        } else {
            horas = energia * 1.35;
            media = et / i;
            printf("Energia: %d wh (%d minutos) média %d wh\n", energia, horas, media);
        }
    }
}
