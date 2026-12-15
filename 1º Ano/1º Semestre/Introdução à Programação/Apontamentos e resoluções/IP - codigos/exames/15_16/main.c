#include <stdio.h>
#include <string.h>
#define TAMFRASE 50
#define TAMFIM 75
int func (char st1[],char st2[], char stfim[], int tamf) {
    int i = 0, j = 0, k = 0;
    if (st1[0] == '\0') {
        strcpy(stfim,st2);
        return 0;
    }
    if (st2[0] == '\0') {
        strcpy(stfim,st1);
        return 0;
    }
   while (st1[j] != '\0' || st2[k] != '\0') {
       if (st1[j] != '\0' && i < tamf-1) {
            stfim[i] = st1[j];
           i++;
           j++;
       }
       if (st2[k] != '\0' && i < tamf-1) {
           stfim[i] = st2[k];
           i++;
           k++;
       }
   }
    stfim[i] ='\0';
    return 1;
}
int main(void) {
    char f1[TAMFRASE], f2[TAMFRASE], final[TAMFIM] = "";
    printf("Indique a frase 1: "); gets(f1);
    printf("Indique a frase 2: "); gets(f2);
    if(func(f1, f2, final, TAMFIM))
        printf("Frase modificada:\n %s\n",final);
    else
        printf("Frase nao modificada!\n");
    return 0;
}
