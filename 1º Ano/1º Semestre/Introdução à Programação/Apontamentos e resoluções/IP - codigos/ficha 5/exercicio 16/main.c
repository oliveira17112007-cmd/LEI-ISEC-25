#include <stdio.h>
#include <ctype.h>
int Vogal (char c) {
    c = tolower(c);
    switch (c) {
        case 'a' :
            return 1;
        case 'e':
            return 2;
        case 'i':
            return 3;
        case 'o':
            return 4;
        case 'u':
            return 5;
        default:
            return 0;
    }
}


int main(void) {
    char letra;
    int ordem;
    printf("Indique um caracter \n" );
    scanf("%c", &letra);
    ordem = Vogal (letra);
    printf("A letra que digitou tem ordem: %d",ordem);


    return 0;
}
