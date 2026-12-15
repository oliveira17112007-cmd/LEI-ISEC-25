#include <stdio.h>
#include <string.h>

int main(){
    int numero_lido;
    FILE *ficheiro = fopen("dados.txt", "r");
    if (ficheiro == NULL) {
        printf("Erro: O ficheiro dados.txt nao foi encontrado!\n");
        return 1; 
    }
    while (fscanf(ficheiro, "%d", &numero_lido) == 1) {
        printf("Li o numero: %d\n", numero_lido);
    }
    fclose(ficheiro);
    return 0;
}