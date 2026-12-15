#include <stdio.h>
#include <string.h>
#include <ctype.h>
#define N 50
int alteraFrase (char s[], int n, char mpal[]) {
    char palavra[N];
    int i ,j,tamanho_palavra,maior_tamanho = 0, inicio_palavra=0;
    for (i = 0; s[i] != '\0';i++) {
        if (s[i] !=  ' ') {
            j = 0;
          for(; s[i] != ' ' && s[i] != '\0';i++) {
              palavra[j] = s[i];
              j++;
          }
            palavra[j] = '\0';
            tamanho_palavra = strlen(palavra);
            if (tamanho_palavra >= n) {
                for(j = 0; palavra[j] != '\0';j++) {
                    palavra[j] = toupper(palavra[j]);
                }
                if (tamanho_palavra > maior_tamanho) {
                    maior_tamanho = tamanho_palavra;
                    strcpy(mpal,palavra);
                }
                for (j = 0; palavra[j] != '\0'; j++) {
                    s[inicio_palavra + j] = palavra[j];
                }
            }
            // Atualiza a posição inicial para a próxima palavra
            if (s[i] == ' ') {
                inicio_palavra = i + 1;
            }
            }

        }


return 0;
}
int main(void) {
    char frase[N] = "A sala de aula estava cheia de lixo";
    char maiorpal[N];
    printf("A frase inicial: %s \n", frase);
    alteraFrase(frase,5,maiorpal);
    printf("Frase alterada: %s \n", frase);
    printf("Maior palavra alterada: %s \n", maiorpal);
    return 0;
}
