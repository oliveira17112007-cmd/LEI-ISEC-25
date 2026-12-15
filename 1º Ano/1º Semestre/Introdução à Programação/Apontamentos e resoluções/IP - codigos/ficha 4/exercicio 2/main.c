#include <stdio.h>

int main(void) {
    float salario, soma=0,salario_medio, media=0, n_salarios=0;
    do {
        printf("Indique o salario");
        scanf("%f",&salario);
        if (salario > 0) {
            soma = soma + salario;
            n_salarios++;
        }
    }while(salario > 0);
    if (n_salarios > 0) {
    media = soma/n_salarios;
    }
    printf("O salario medio e: %.2f",media);



    /* versao 1 int  n_salarios;
    float salario_medio=0, soma=0;
    float salario;
    printf("Indique o numero de salarios");
    scanf("%d",&n_salarios);
    for (int i=0; i < n_salarios; i++) {
        printf("Indique o salario");
        scanf("%f",&salario);
        soma=soma+salario;
    }
    salario_medio = soma/ n_salarios ;
    printf("O salario medio e %f",salario_medio);*/
    return 0;
}
