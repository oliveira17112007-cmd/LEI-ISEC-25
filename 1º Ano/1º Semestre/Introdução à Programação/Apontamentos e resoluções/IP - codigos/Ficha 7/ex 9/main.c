#include <stdio.h>
#include <string.h>
#define TAM 100
int ContaCaracter(char str[],int tam, int x, char c ) {
    int i, conta_c = 0;
    for (i = 0; str[i] != '\0';i++) {
        if (str[i] == c)
            conta_c++;
    }
    if (conta_c == x)
        return 1;
    else
        return 0;
}
int main(void) {
    char frase[TAM], caracter;
    int estado, num;
    printf("Indique uma frase \n");
    gets(frase);
    printf("Indique um caracter\n");
    scanf("%c",&caracter);
    printf("Indique quantas vezes quer verificar a ocorrencia do caracter:\n");
    scanf("%d",&num);
    estado = ContaCaracter(frase,TAM,num,caracter);
    printf("%d",estado);
    return 0;
}
