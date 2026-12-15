#include <stdio.h>
#include <ctype.h>
int Caracteres () {
    int n_caracteres = 0;
    char c;
    printf("Digite uma palvra: ");
    while ((c=getchar()) != '\n' ) {
        c = toupper(c);
        putchar (c);
        n_caracteres++;
    }
    return n_caracteres;
}
int main(void) {
    int num_caract;
    num_caract = Caracteres();
    printf("\nNumero de caracteres digitados: %d", num_caract);
    return 0;
}
