#include <stdio.h>
#include <string.h>
#define TAM 80

int DuplicaString (char s1[], char c1, int tam) {

    char string_aux[tam];
    int i, j = 0, tam_aux, tam_str;
    for (i=0; s1[i] != '\0'; i++) {
        if (s1[i] == c1) {
            string_aux[j] = c1;
            string_aux[j+1] = c1;
            j += 2;
        } else {
            string_aux[j] = s1[i];
            j++;
        }
    }
    string_aux[j] = '\0';
    tam_aux = strlen(string_aux);
    tam_str = strlen(s1);
    strcpy(s1, string_aux);
    if (tam_aux > tam_str) {
        return 1;
    }
    if (tam_aux == tam_str) {
        return 0;
    }
}

int main () {

    char s[TAM], c;
    int duplicada;
    printf("Digite uma frase:");
    gets(s);
    printf("Digite um caractere:");
    scanf("%c", &c);
    duplicada = DuplicaString (s, c, TAM);
    printf("%d A frase modificada e: %s", duplicada, s);

    return 0;

}