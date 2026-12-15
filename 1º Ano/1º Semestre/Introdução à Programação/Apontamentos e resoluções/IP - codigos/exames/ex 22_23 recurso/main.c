#include <stdio.h>
#include <string.h>
#define MAX_FRASE 100
#define MAX_PAL 20
int pref_suf (char frase[], char palavra[]) {
    int contador = 0,i,j, tamanho_palavra, encontrou;
    tamanho_palavra = strlen(palavra);
    for (i = 0; frase[i] != '\0';i++) {
        if (frase[i] == palavra[0]) {
            encontrou = 1;
            for (j = 1; j < tamanho_palavra && frase[i+j] == palavra[j];j++);
        }
            if (j == tamanho_palavra) {
                if ( encontrou == 1 && i == 0 || frase[i-1] == ' ' && (frase[i+tamanho_palavra] == ' ') || frase[i+tamanho_palavra] == '\0')
                    contador++;
            }
        }

    return contador;
}

int main(void) {
    char texto[MAX_FRASE]="ana no canada, come ananas e banana";
    char pal[MAX_PAL]="ana";
    printf("A palavra \"%s\" ocorre %d vezes.\n", pal, pref_suf (texto, pal));
    return 0;
}
