#include <stdio.h>
#define TAM 100
int main(void) {
    char frase[TAM], palavra[TAM];
    int i , contador = 0,j;
    printf("Indique uma frase\n");
    gets(frase);
    printf("Indique uma palavra\n");
    gets(palavra);
    for (i = 0; frase[i] != '\0';i++) {
        j = 0;
       while(frase[i+j] == palavra[j] && palavra[j] != '\0') {
           j++;
       }
        if (palavra[j] == '\0')
            contador++;
    }
    printf("A palavra '%s' repete-se %d vezes", palavra, contador);

    return 0;
}
