#include <stdio.h>
#include <ctype.h>
#define TAM_FRASE 100
int main(void) {
    char frase[TAM_FRASE], str_aux[TAM_FRASE];
    int j = 0,i;
    printf("Indique uma frase\n");
    gets (frase);
    for (i = 0; frase[i] != '\0';i++) {
        if (isalpha(frase[i]) || frase[i] == ' ') {
            str_aux[j] = frase[i];
            j++;
        }
    }
    str_aux[i] = '\0';
    puts(str_aux);

    return 0;
}
