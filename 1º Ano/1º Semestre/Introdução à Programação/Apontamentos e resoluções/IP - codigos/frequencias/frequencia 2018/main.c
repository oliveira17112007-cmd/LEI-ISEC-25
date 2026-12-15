#include <stdio.h>

int main(void) {
    int num_funcionario, num_filhos, idade, tipo_1 = 0, tipo_2 = 0, tipo_3 = 0;
    int i;
    do {
        printf(" Indique o seu numero de funcionario: ");
        scanf("%d", &num_funcionario);
        printf(" Numero de filhos com idade superior a 9 anos que irao a festa ");
        scanf("%d", &num_filhos);
        for (i = 1; i <= num_filhos; i++) {
            do {
                printf("Idade do filho %d: ", i);
                scanf("%d", &idade);
            } while (idade < 0);
            if (idade <= 1)
                tipo_1++;
            else if (idade > 1 && idade <= 3)
                tipo_2++;
            else if (idade > 3 && idade <= 8)
                tipo_3++;
        }
    } while (num_funcionario > 0);
    printf("Para a festa de natal sera necessario comprar os seguintes presentes:\n");
    printf("Surpresa tipo 1: %d\n", tipo_1);
    printf("Surpresa tipo 2: %d\n", tipo_2);
    printf("Surpresa tipo 3: %d\n", tipo_3);


    return 0;
}
