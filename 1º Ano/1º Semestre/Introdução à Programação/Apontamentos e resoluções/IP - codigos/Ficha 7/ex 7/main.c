#include <stdio.h>
#include <string.h>
#define TAMFRASE 80
#define TAMPAL 15
int func (char f[], char p[], int tf, int tp) {
    int i, inicio, fim;
    /*ciclo salta espaços em branco*/
    for(i = strlen(f)-1; f[i] == ' ' && i >=0 ; i--);
    fim = i;
    /*encontra a posicao primeira letra ultima palvra*/
    for( ;f[i]!= ' ' && i >= 0; i--);
    inicio = i+1;
    if (fim-inicio >= strlen(p)-1) {
        for (i = inicio; i<=fim;i++)
            f[i] = p[i-inicio];
        f[i] = '\0';
        return 1;
    }
    else
        return 0;

}
int main(void) {
    char f[TAMFRASE],p[TAMPAL];
    printf("Indique a frase:");
    gets(f);
    printf("Indique a palavra:");
    gets(p);
    if (func(f,p,TAMFRASE,TAMPAL))
        printf("frase modificada: \n \t %s \n",f);
    else
        printf("Frase nap modificada!\n");
    return 0;
}
