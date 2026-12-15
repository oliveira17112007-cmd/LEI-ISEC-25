#include <stdio.h>
#include <string.h>
#define MAX_FRASE 100
#define MAX_PAL 20

int pref_suf (char frase[], char palavra[]) {

  int i, j, k, contador=0, tam_str;
  tam_str = strlen(frase);
  //tam_pal = strlen(palavra);
  for (i=0; frase[i] != '\0'; i++) {
    if ((frase[i] == frase[0] || frase[i-1] == ' ') && (frase[i+3] != '\0' || frase[i+3] != ' ')) {
      if (frase[i] == palavra[i]) {
        contador++;
      }
    }
  }
  for (j=tam_str-1; j>=0; j--) {
    if ((frase[j] == '\0' || frase[j+1] == ' ') && frase[j-3] != '\0') {
      if (frase[j] == palavra[j]) {
        contador++;
      }
    }
  }
  for (k=0; frase[k] != '\0'; k++) {
    if ((frase[k] == frase[0] || frase[k-1] == ' ') && frase[k+3] == ' ') {
      if (frase[k] == palavra [k]) {
        contador++;
      }
    }
  }
  return contador;

}

int main () {
    char texto[MAX_FRASE]="ana no canada, comem ananas e bananas";
    char pal[MAX_PAL]="ana";
    int quantidade;
    quantidade = pref_suf(texto, pal);
    printf("A palavra %s ocorre %d vez(es). \n", pal, quantidade);
}