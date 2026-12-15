#include <stdio.h>
#include <string.h>

int atualizaCamisola(struct Jogador *tabela, int tam, char *nome_procura, int novo_numero){
    int i;
    for(i = 0; i < tam; i++) {
        if (strcmp(tabela[i].nome, nome_procura) == 0) {
            tabela[i].numero = novo_numero;
            return 1; // Sucesso
        }
    }
    return 0; 
}

int main(){
    
}