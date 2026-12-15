#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define TAM 80

int contaPrimeiro (char s1[], int tam) {

    int i=0, ncar = 0;
    char c;
    while (s1[i] != '\0' && (s1[i] == ' ' || s1[i] == '\t'))
        i++;
    c = s1[i];
    for (int j = 0; s1[j] != '\0'; j++) {
        if (tolower(s1[j]) == tolower(c)) {
            ncar++;
        }
    }
    return ncar;
}

int main () {

    char s[TAM];
    int quantidade;
    printf("Digite uma frase:");
    gets (s);
    quantidade = contaPrimeiro(s, TAM);
    printf("O caractere aparece %d vezes", quantidade);

  return 0;
}