#include <stdio.h>
#include <string.h>
#define TAM 100

int LimparEspacos (char str[]) {

    int i=0, j=0, removidos=0;
    char str_aux[TAM];
    while (str[i] == ' ') {
        i++;
        removidos++;
    }
    for (; str[i] != '\0'; i++) {
        
    }

}

int main () {

    int espacos;
    char frase[TAM] = "   Hoje  chegou  o  cheque  do  chefe  para  pagar  os  chazinhos  do  outro  chat    ";
    puts(frase);
    printf("Numero de carateres: %1.1d\n", strlen(frase));
    espacos = LimparEspacos(frase);
    printf("Espacos retirados: %1.1d\n", espacos);
    puts(frase);
    printf("Numero de carateres: %1.1d\n", strlen(frase));

}