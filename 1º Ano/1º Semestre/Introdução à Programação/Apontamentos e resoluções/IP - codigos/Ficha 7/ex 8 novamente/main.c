#include <stdio.h>
#include <string.h>
#define TAM 10
int Func ( char str[], int tam, char c, int x ) {
    int i, tamanho, contador = 0;
    tamanho = strlen(str);
    for (i = tamanho ; i < tam-1 && contador < x ;i++) {
        str[i] = c;
        contador++;
    }
    str[i] = '\0';
    return contador;

}
int main(void) {
    char frase[TAM], caracter;
    int num, conta_caracter;
    printf("Indique uma frase \n");
    gets(frase);
    printf("Indique um caracter\n");
    scanf("%c", &caracter);
    printf("Indique o maximo de vezes que pretende introduzir o caracter\n");
    scanf("%d",&num);
    conta_caracter = Func(frase,TAM,caracter,num);
    printf("O caracter aparece %d vez(es)\n A frase alterada e: \n %s ", conta_caracter,frase);    return 0;
}
