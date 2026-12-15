#include <ctype.h>
#include <stdio.h>
#include <string.h>
#define TAM 100
int main(void) {
    char frase[TAM], string_aux[TAM];
    int primeira_palavra = 0, i = 0, j = 0;
    printf("Introduza uma frase \n");
    gets(frase);
    for ( i = 0; frase[i] != '\0' && frase[i] != ' '; i++){
            string_aux[i] = tolower(frase[i]);
    }
    string_aux[i] = '\0';
    i = 0;
    while (frase[i] != '\0') {
        j = 0;
        while (tolower(frase[i]) == string_aux[j] && frase[i] != '\0' && frase[i] != ' ') {
            i++;
            j++;
        }
        if (string_aux[j] == '\0')
            primeira_palavra++;
        else {
            while (frase[i] != '\0' && frase[i] != ' ')
                i++;
        }
        if (frase[i] != '\0')
            i++;

    }

    printf("A palavra %s repete-se %d vez(es)\n",string_aux,primeira_palavra);
    printf("A primeira palavra e %s", string_aux);
    return 0;
}
