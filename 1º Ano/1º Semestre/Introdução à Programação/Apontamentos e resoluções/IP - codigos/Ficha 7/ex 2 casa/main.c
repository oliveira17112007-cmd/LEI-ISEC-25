#include <stdio.h>
#include <ctype.h>
#define TAM 100
int ContaPrimeiro (char str[], int tam) {
    int ncar = 0, j = 0;
    char prim_char;
    while (str[j] != '\0' && (str[j] == ' ' || str[j] == '\t'))
        j++;
    prim_char = str[j];
    for (int i = 0; str[i] != '\0'; i++) {
        if (tolower(str[i]) == tolower(prim_char))
            ncar++;
    }
    return (ncar);
}
int main(void) {
    char frase[TAM];
    int primeiro_char;
    printf("Introduza uma frase: \n");
    gets (frase);
    primeiro_char = ContaPrimeiro(frase, TAM);
    printf("O primeiro caracter aparece %d vez(es)", primeiro_char);
    return 0;
}
