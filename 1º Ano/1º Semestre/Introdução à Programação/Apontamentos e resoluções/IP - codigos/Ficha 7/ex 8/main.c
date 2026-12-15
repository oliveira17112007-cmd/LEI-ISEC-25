#include <stdio.h>
#include <string.h>
#define TAM 10
int Func (char str[], int tam, char c, int x) {
    int tamanho, i, contador = 0, comeco;
    char str_aux[tam];
    tamanho = strlen(str);
    for (i = 0; i < tamanho; i++) {
        str_aux[i] = str[i];
    }
    comeco = i;
    for (i = comeco; i< tam-1 && contador < x; i++) {
        str_aux[i] = c;
        contador++;
    }
    str_aux[i] = '\0';
    strcpy(str, str_aux);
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
    printf("O caracter aparece %d vez(es)\n A frase alterada e: \n %s ", conta_caracter,frase);

    return 0;
}
