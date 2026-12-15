#include <stdio.h>
#include <string.h>
#define TAM 100

int funcao(char str[], char maior_pal[]) {

    int i, contador=1, j=0, tam_maior=0;
    char str_aux[TAM];
    for (i=0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && str[i] != '\0') {
            str_aux[j] = str[i];
            j++;
        } else {
            str_aux[j] = '\0';
            if (j > tam_maior) {
                tam_maior = j;
                strcpy (maior_pal, str_aux);
            }
            if (str[i] == ' ') {
                contador++;
            }
            j = 0;
        }
    }
    if (j > tam_maior) {
        tam_maior = j;
        strcpy(maior_pal, str_aux);
    }

    return contador;
}

int main () {

    char frase[TAM] = "Como eu gosto muito IP";
    char maior [20];
    int n;

    n = funcao(frase, maior);
    printf("%d palavras\n", n);
    printf("A maior palavra = %s\n", maior);
}