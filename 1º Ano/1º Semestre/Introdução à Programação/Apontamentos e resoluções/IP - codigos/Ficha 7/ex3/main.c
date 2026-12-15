#include <stdio.h>
#include <string.h>
#define TAM 100
int main(void) {
    char frase[TAM];
    int inicio_frase = 0;
    printf("Introduza uma frase \n");
    gets(frase);
    for (int j = 0; frase[j] == ' ' && frase[j] != '\0' ;j++) {
        inicio_frase = j+1;
    }

    for (int i = inicio_frase; frase[i] != '\0'; i++) {
        if (frase[i] == ' ')
            printf("\n");
        else
            printf("%c",frase[i]);
    }
    return 0;
}
