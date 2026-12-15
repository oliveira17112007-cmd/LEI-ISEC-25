#include <stdio.h>
#include <string.h>
#define TAM_FRASE 100
#define TAM_PALAVRA 20
int AlteraPalavra(char frase1[], char palavra1[], int tam_frase, int tam_palavra) {
    int i, j, comeco;
    char str_aux[tam_frase];
    int tamanho_frase, novo_tam;
    tamanho_frase = strlen(frase1);
    for ( i = tamanho_frase-1; i >= 0 && frase1[i] == ' ';i--);
    while(i >= 0 && frase1[i] != ' ') {
         i--;
    }
    comeco = i;
    for (j = 0; j <= comeco; j++) {
     str_aux[j] = frase1[j];
    }
    str_aux[j] = '\0';
    strcat(str_aux,palavra1);
    strcpy(frase1,str_aux);
    novo_tam = strlen(frase1);
    if (tamanho_frase == novo_tam) {
        return 0;
    }else
        return 1;

}
int main(void) {
    char frase[TAM_FRASE], palavra[TAM_PALAVRA];
    int modificada;
    printf("Introduza uma frase: \n");
    gets(frase);
    printf("Introduza uma palavra \n");
    gets(palavra);
    modificada = AlteraPalavra(frase,palavra,TAM_FRASE,TAM_PALAVRA);
    printf("%d A frase modificada e: %s",modificada,frase );
    return 0;
}
