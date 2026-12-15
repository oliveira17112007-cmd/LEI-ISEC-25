#include <stdio.h>
#include <string.h>
#define TAM 100
int TransformaString(char frase1[],char c,int tam) {
    char string_aux[tam];
    int i = 0, j=0, tam_aux, tam_frase1;
    for (i = 0; frase1[i] != '\0';i++) {
        if (frase1[i] == c) {
            string_aux[j] = c;
            j++;
            string_aux[j] = c;
            j++;
        }else {
            string_aux[j] = frase1[i];
            j++;
        }
    }
    string_aux[j] = '\0';
    tam_aux = strlen(string_aux);
    tam_frase1 = strlen(frase1);
    strcpy(frase1,string_aux);
    if (tam_aux == tam_frase1)
        return 0;
     if (tam_aux > tam_frase1)
        return 1;

}


int main(void) {
    char frase [TAM], caracter;
    printf("Introduza uma frase:\n");
    gets(frase);
    printf("Introduza um caracter\n");
    scanf("%c", &caracter);
    int modificada = TransformaString(frase, caracter,TAM);
    printf("%d A frase modificada e: %s",modificada, frase);

    return 0;
}
