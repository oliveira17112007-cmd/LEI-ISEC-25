#include <stdio.h>
int main()
{
    printf("Exercicio 3 if\n");
    float raio, area, perimetro;
    char escolha;
    printf("Insira o valor do raio: ");
    scanf("%f", &raio);
    if (raio < 0) {
        printf("Raio invalido.\n");
    } else {
        area = 3.141592653589793 * raio * raio;
        perimetro = 2 * 3.141592653589793 * raio;
    }
    printf("Escolha 'a' para area ou 'p' para perimetro: ");
    scanf(" %c", &escolha);
    if (escolha == 'p') {
        printf("Perimetro: %.2f\n", perimetro);
    } else if (escolha == 'a') {
        printf("Area: %.2f\n", area);
    } else {
        printf("Escolha invalida.\n");
    }
    return 0;
}
