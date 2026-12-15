#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define TAM 100

int alteraFrase (char s[], int n, char mpal[]) {

  int i=0, j=0, tam_max=0;
  char str_aux[TAM];
  while (s[i] != '\0' && s[i] != ' ') {
    if (s[i] != '\0' && s[i] != ' ') {
      str_aux[j] = s[i];
      j++;
    }
    i++;
    if (j >= n) {
      for (int k=0; k < j; k++) {
        str_aux[k] = toupper(str_aux[k]);
      }
    }
    if (j > tam_max) {
      tam_max = j;
      strcpy(mpal, str_aux);
    }
  }
  mpal[j] = '\0';
}

int main () {
  char frase[TAM] = "A sala de aula estava cheia de lixo";
  char maiorpal[TAM];
  printf("Frase inicial: %s\n", frase);
  alteraFrase(frase, 5, maiorpal);
  printf("Frase alterada: %s\n", frase);
  printf("Maior palavra alterada: %s\n", maiorpal);
}