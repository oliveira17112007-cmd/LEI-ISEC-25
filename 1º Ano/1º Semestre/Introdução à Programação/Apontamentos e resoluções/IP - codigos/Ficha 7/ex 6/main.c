#include <stdio.h>
#include <string.h>
#define TAM 100
int DuplicaCaracter( char str[], char c, int tam) {
    int altera = 0, i = 0, j;
    while(str[i] != '\0') {
        if (str[i] == c)

            if (strlen(str) < tam-1)
            {
                i++;
                for (j = strlen(str); j >= i; j--)
                    str[j+1] = str[j];

                str[i] = c;
                altera = 1;
            }
        i++;
    }
    return (altera);
}

int main(void) {
  char frase [TAM],car;
    printf("Introduza a frase:");
    gets(frase);
    printf("Introduza um caracter:");
    scanf("%c",&car);
    if (DuplicaCaracter(frase,car,TAM))
        printf("Frase alterada:\n");
    else
        printf("\nFrase nao foi alterada\n");
    puts(frase);

    return 0;
}
