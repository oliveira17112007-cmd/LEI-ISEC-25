#include <stdio.h>
#include <string.h> 


struct Jogador {
    char nome[50];
    int numero;
    int golos;
};

int melhorMarcador(struct Jogador *tabela, int tam) {
    int i;
    int pos_melhor = 0;
    int max_golos = tabela[0].golos;
    
    for(i = 1; i < tam; i++) { 
        if(tabela[i].golos > max_golos) {
            max_golos = tabela[i].golos;
            pos_melhor = i;              
        }
    }
    return pos_melhor; 
}

int main (){
    int i;
    struct Jogador equipa[3];
    for(i=0;i<3;i++){
        printf("Insira os dados do %d jogador. ",i+1);
        printf ("Nome: ");
        gets(equipa[i].nome);
        printf ("Numero: ");
        scanf("%d",&equipa[i].numero);
        printf ("Golos: ");
        scanf("%d",&equipa[i].golos);

        getchar(); // Limpa o buffer para a próxima leitura de string

    }
    for(i=0;i<3;i++){
        printf("O jogador %s (Numero %d) tem um total de %d golos. \n", equipa[i].nome, equipa[i].numero, equipa[i].golos );
    }
    printf("O melhor marcador é o jogador %s com %d golos.", equipa[melhorMarcador(equipa, 3)].nome, equipa[melhorMarcador(equipa, 3)].golos);
    return 0;
}