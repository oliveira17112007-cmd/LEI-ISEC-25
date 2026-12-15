#include <stdio.h>
#include <string.h>
int main(void) {
    char frase[100];
    int ncar;
    printf("Indique uma frase: \n");
    gets(frase);
    ncar = strlen(frase);
    for (int i = ncar-1; i >= 0;i--) {
        printf("%c",frase[i]);
    }
    return 0;
}
