#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define TAM 100
int ContaPrimeiro (char frase []) {
    char caracter;
    int i, contador = 0;
    for (i = 0; (frase[i] == ' ' || frase[i] == '\t') && frase [i] != '\0'; i++);
    caracter = toupper(frase[i]);
    for ( ; frase[i] != '\0';i++) {
        if (caracter == toupper(frase[i]))
            contador++;
    }
    return (contador);
}
int main(void) {
    char frase1;
    



    return 0;
}
