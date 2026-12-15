// Programação 2024/25
// Aula Prática 2B - Strings

#include <stdio.h>
#include <string.h>
// Exercicio 6
// Recebe string
// Mostra na consola a string escrita por ordem inversa
// A função não recebe o número de caracteres da strings, pelo que essa é a sua primeira tarefa
void printInv(char s[]){
    int i;

    for(i=0; s[i]!='\0'; i++)
        ;
    i--;

    // Possivel alternativa ao código que surge nas linhas anteriores: i = strlen(s)-1;

    while(i>=0)
        putchar(s[i--]);
    putchar('\n');
}

// Exercicio 7
// Recebe string
// Mostra na consola as várias palavras da string, uma em cada linha
void printPal(char s[]){
    int i;
    for (i = 0; s[i] != '\0';i++) {
        putchar(s[i]);
        if (s[i] == ' ')
            putchar('\n');
    }
}
// Exercicio 8
void comparaStrings ( char str1[], char str2[], char str3[]) {
    if (!strcmp(str1,str2)) {
        strcpy(str3,"Conteudo igual!");
    }else if (strlen(str1) == strlen(str2))
    strcpy(str3,"Tamanho igual!");
    else {
        if (strcmp(str1,str2) < 0) {
            strcat(str1,str2);
            strcpy(str3,str1);
        }
        else if (strcmp(str1,str2) > 0) {
            strcat(str2,str1);
            strcpy(str3,str2);
        }
    }
}

int main(){
    char st1[15] = "Ola mundo!";
    char st2 [15] = "Hoje e terca!";
    char st3 [100];
    printInv(st1);
    printPal(st1);
    comparaStrings(st1,st2,st3);
    putchar('\n');
    puts(st3);
    return 0;
}