#include <stdio.h>
#include <stdlib.h>

#define PI 3.141592653589793

int main() 
{
    // Exercício 3
    printf("Exercicio 3\n");
    float raio, area, perimetro;
    printf("Insira o valor do raio: ");
    scanf("%f", &raio);
    
    area = PI * raio * raio;
    perimetro = 2 * PI * raio;
    
    printf("Area: %.2f\n", area);
    printf("Perimetro: %.2f\n", perimetro);

    printf(".......................\n");

    // Exercício 4
    printf("Exercicio 4\n");
    float media, teste1, teste2, exame;

    printf("Calculadora de media de IP\n");

    // Ler e validar 1º Teste
    do {
        printf("Insira a nota do 1 Teste (0-20): ");
        scanf("%f", &teste1);
        if (teste1 < 0 || teste1 > 20) {
            printf(" Nota invalida. Tente novamente.\n");
        }
    } while (teste1 < 0 || teste1 > 20);

    // Ler e validar 2º Teste
    do {
        printf("Insira a nota do 2 Teste (0-20): ");
        scanf("%f", &teste2);
        if (teste2 < 0 || teste2 > 20) {
            printf(" Nota invalida. Tente novamente.\n");
        }
    } while (teste2 < 0 || teste2 > 20);

    // Ler e validar Exame
    do {
        printf("Insira a nota do Exame (0-20): ");
        scanf("%f", &exame);
        if (exame < 0 || exame > 20) {
            printf(" Nota invalida. Tente novamente.\n");
        }
    } while (exame < 0 || exame > 20);

    // Calcular média com pesos
    media = (teste1 * 0.1f) + (teste2 * 0.1f) + (exame * 0.8f);
    printf("A média da disciplina foi: %.2f\n", media);

    printf(".......................\n");

    // Exercício 5
    printf("Exercicio 5\n");
    printf("Insira o numero do vendedor: ");
    int vendedor;
    scanf("%d", &vendedor);
    float vendas, comissao;
    printf("Insira o valor total das vendas: ");
    scanf("%f", &vendas);
    printf ("Insira o salario fixo: ");
    float salario;
    scanf("%f", &salario);
    salario = salario + vendas * 0.05;
    printf("O salario total do vendedor %d é: %.2f\n", vendedor, salario);

    printf(".......................\n");

    // Exercício 6
    printf("Exercicio 6\n");
    printf("Insira o numero de votos brancos: ");
    int brancos, nulos, validos;
    scanf("%d", &brancos);
    printf("Insira o numero de votos nulos: ");
    scanf("%d", &nulos);
    printf("Insira o numero de votos validos: ");
    scanf("%d", &validos);
    int total = brancos + nulos + validos;
    float perc_brancos = (brancos / (float)total) * 100;
    float perc_nulos = (nulos / (float)total) * 100;
    float perc_validos = (validos / (float)total) * 100;
    printf("Percentagem de votos brancos: %.2f%%\n", perc_brancos);
    printf("Percentagem de votos nulos: %.2f%%\n", perc_nulos);
    printf("Percentagem de votos validos: %.2f%%\n", perc_validos);
    printf(".......................\n");

    // Exercício 7
    printf("Exercicio 7\n");
    
    




    return 0;
}
