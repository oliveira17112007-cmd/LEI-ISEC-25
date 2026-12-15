#include <stdio.h>
int main() 
{
    #define gas 1.3 
    printf("Exercicio 7\n");
    int kmi;
    int kmf;
    float litros;
    float ganhos;
    printf("Insira o km inicial: ");
    scanf("%d", &kmi);
    printf("Insira o km final: ");
    scanf("%d", &kmf);
    printf("Insira os litros gastos: ");
    scanf("%f", &litros);
    printf("Insira os ganhos: ");
    scanf("%f", &ganhos);
    float km = kmf - kmi;
    float consumo = km / litros;
    float custo = litros * gas;
    float lucro = ganhos - custo;
    printf("Consumo: %.2f km/l\n", consumo);
    printf("Lucro: %.2f euros\n", lucro);
    return 0;
} 