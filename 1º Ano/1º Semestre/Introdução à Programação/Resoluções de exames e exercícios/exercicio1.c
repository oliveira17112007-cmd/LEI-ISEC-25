#include <stdio.h>
#include <string.h>
#define TAM 80

int main () {

    char s[TAM];
    int tam_s;
    printf("Introduza uma frase: \n");
    gets(s);
    tam_s = strlen(s);
    for (int i = tam_s-1; i >= 0; i--) {
        printf("%c", s[i]);
    }
    return 0;
}