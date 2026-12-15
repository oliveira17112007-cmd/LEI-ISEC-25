#include <stdio.h>
#include <string.h>

struct Jogador{
    char nome;
    int num;
    int golos;
};

int carregaEquipa(struct Jogador *tabela, char *nome_ficheiro){
    int i;
    FILE *ficheiro = fopen("planel.txt","r");
    if (ficheiro == NULL) {
        printf("Erro: O ficheiro %s nao foi encontrado!\n", nome_ficheiro);
        return 0;
    }
    while (fscanf(ficheiro, "%s %d %d", tabela[i].nome, &tabela[i].num, &tabela[i].golos) == 3) {
        i++;
    }
    fclose(ficheiro);
    return i;

}

int main(){
    struct Jogador equipa_principal[20]; 
    int total_lidos, i;

    total_lidos= carregaEquipa(equipa_principal,"plantel.txt");
    
}