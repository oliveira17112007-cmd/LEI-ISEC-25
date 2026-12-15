#include <stdio.h>
#include <string.h>
#define TAM 100
int main(void) {
    char frase[TAM];
    int ncar;
    puts("Introduza uma frase ate 100 caracteres");
    gets(frase);
    ncar = strlen(frase);
    for (int i = ncar-1;i >= 0; i--) {
        printf("%c",frase[i]);
    }
    return 0;
}
