#include <stdio.h>
#define N 50
int alteraFrase(char s[]) {
    char par[N] = "ch", caracter;
    caracter = 'x';
    int i, contador = 0,j;
    for (i = 0; s[i] != '\0';i++) {
        if (s[i] == par[0] && s[i+1] == par[1]) {
            contador++;
            s[i] = caracter;
            for(j=i+1; s[j] != '\0';j++)
            s[j] = s[j+1];
        }

    }
    return contador;
}
int main(void) {
    char s1[N]="comi um cacho, so para chatear o chato do chico";
    puts(s1);
    printf("\nforam feitas %d alteracoes\n", alteraFrase(s1));
    puts(s1);
    return 0;
}
