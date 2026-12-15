#include <stdio.h>
#include <string.h>
#define TAM 50

int alteraFrase (char frase[], int tam) {

  char str_aux[tam];
  int i, j=0, contador=0;
  for (i=0; frase[i] != '\0'; i++) {
    if (frase[i] == 'c' && frase[i+1] == 'h') {
      str_aux[j] = 'x';
      j++;
      i++;
      contador++;
    } else {
      str_aux[j] = frase[i];
      j++;
    }
  }
  str_aux[j] = '\0';
  strcpy(frase, str_aux);
  return contador;
}

int main () {
  int alteracoes;
  char s1[TAM] = "comi um cacho, so para chatear o chato do chico";
  puts(s1);
  alteracoes = alteraFrase(s1, TAM);
  printf ("\nforam feitas %d alteracoes\n", alteracoes);
  puts(s1);
} 