#include <stdio.h>
#include <string.h>
#define TAM 20
int CalculadoraInteiros( char c, char num1[], char num2[],int tam) {
    int i, numero1 = 0, numero2 = 0, resultado;

    for (i = 0; num1[i] != '\0';i++) {
        numero1 = numero1*10 + (num1[i]-'0');
    }
    for (i = 0; num2[i] != '\0';i++) {
        numero2 = numero2*10 + (num2[i]-'0');
    }
    if (c == '+')
        resultado = numero1+numero2;
    if (c == '-')
        resultado = numero1-numero2;
    if (c == '*')
        resultado = numero1*numero2;
    if (c == '/' ) {
        if (numero2 == 0)
            printf("Operacao imposivel");
        else
            resultado = numero1/numero2;
    }
    return (resultado);

}


int main(void) {
    char operacao, valor1[TAM], valor2[TAM];
    int result;
    printf("Indique uma opercao: '+', '-','*','/' \n");
    scanf("%c", &operacao);
    getchar();
    printf("Indique um valor\n");
    gets(valor1);
    printf("Indique outro valor\n");
    gets(valor2);
    result = CalculadoraInteiros(operacao,valor1,valor2,TAM);
    printf("O resultado e: %d", result);

    return 0;
}
