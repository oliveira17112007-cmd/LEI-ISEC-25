#include <stdio.h>
#include <string.h>
#define TAM 80

int main () {
  char str[TAM];
  printf("Digite uma frase:");
  gets(str);
  for (int i = 0; str[i] != '\0'; i++) {
    if (str[i] != ' ') {
      printf("%c", str[i]);
    } else {
      printf("\n");
    }
  }
}