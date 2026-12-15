#include <stdio.h>
#include  <string.h>
#define TAM 100

int ContaCaracter(char str[], int tam, int x, char c) {
    int i, conta_c = 0;
    for (i = 0; str[i] != '\0'; i++) {
        if (str[i] == c) {
            conta_c++;
            if (conta_c == x)
                return 1;
            }
        else {
            conta_c = 0;
        }
    }
    return 0;
}

int main(void) {
    char caracter, frase[TAM] = {}, final[TAM] = "fim", str_aux[TAM];
    int aparece, num, maior_frase = 0;
    num = 3;
    printf("Indique um caracter\n");
    scanf("%c", &caracter);
    getchar();
    do {
        printf("Indique uma frase\n");
        gets(frase);
        aparece = ContaCaracter(frase, TAM, num, caracter);
        if (aparece == 1 && strlen(frase) > maior_frase) {
            strcpy(str_aux, frase);
            maior_frase = strlen(str_aux);
        }
    } while (strcmp(frase, final) != 0);

    if (maior_frase > 0) {
        printf("O caracter '%c' aparece 3 vezes consecutivas em %s \n", caracter, str_aux);
    } else
        printf("O caracter %c nao aparece 3 vezes consecutivas em nenhuma das frases", caracter);

    return 0;
}
