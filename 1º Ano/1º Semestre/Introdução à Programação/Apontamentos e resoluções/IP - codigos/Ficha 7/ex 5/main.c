#include <stdio.h>
#include <string.h>
#define TAM 100
void InserePalavra(char frase1[], char palavra1[], int tam, int valor) {
    char str_aux[tam];
    int i = 0, j = 0, x = valor;
    for(i = 0; i < valor;i++) {
        str_aux[i] = frase1[i];
    }
    while (palavra1[j] != '\0') {
        str_aux[i] = palavra1[j];
        i++;
        j++;
    }
    while (frase1[x] != '\0') {
        str_aux[i] = frase1[x];
        x++;
        i++;
    }
    str_aux[i] = '\0';
    for (i = 0; str_aux[i] != '\0'; i++) {
        frase1[i] = str_aux[i];
    }
    frase1[i] = '\0';

}
int main(void) {
    char frase[TAM], palavra[TAM], frase_modificada[TAM];
    int num;
    printf("Indique uma frase\n");
    gets(frase);
    printf("Indique uma palavra\n");
    gets(palavra);
    printf("Indique a posicao da palavra na frase\n");
    scanf("%d",&num);
    InserePalavra(frase,palavra, TAM,num);
    printf("A frase modificada e: %s", frase);


    return 0;
}
