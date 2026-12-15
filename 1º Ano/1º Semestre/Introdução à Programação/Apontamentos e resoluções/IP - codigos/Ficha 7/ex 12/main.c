#include <stdio.h>
#include <string.h>
#define TAM 100
int TrocarPlavras(char frase[], int tam) {
    char str_aux[tam];
    int tamanho;
    tamanho = strlen(frase);




}
int main(void) {
    char frase[TAM] = "hoje chegou o cheque do chefe para pagar os chazinhos do outro chato";
    puts(frase);
    if (TrocarPlavras(frase,TAM))
        printf("A frase foi modificada:");
    else
        printf("A frase nao foi modificada");
    puts(frase);
    return 0;
}
