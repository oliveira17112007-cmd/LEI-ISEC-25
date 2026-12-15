#include <stdio.h>
#include <string.h>
#define TAM 100
int TrocarPorCaracter (char frase[], char par[], char caracter,int tam) {
    int i, alteracoes = 0,j;
    for (i = 0; frase[i] != '\0';i++) {
        if (frase[i] == par[0] && frase[i+1] == par[1]) {
            frase[i] = caracter;
            for (j = i + 1; frase[j] != '\0'; j++) {
                frase[j] = frase[j + 1];
            }
            alteracoes++;
            i++;
        }
    }
    return alteracoes;
}

int main(void) {
    char frase[TAM] = "Hoje chegou o cheque do chefe para pagar os chazinhos do outro chato";
    char par [TAM] = "ch";
    char caracter ='x';
    puts(frase);
    printf("\n Foram efetuadas %d substituicoes: ", TrocarPorCaracter(frase,par, caracter,TAM));
    puts(frase);
    return 0;
}
