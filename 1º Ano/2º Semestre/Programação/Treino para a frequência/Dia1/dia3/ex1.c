#include <stdio.h>
#include <string.h>

struct Jogador {
    char nome[50];
    int numero;
    int golos;
};

void marcaGolos(struct Jogador *p, int quantidade){
    p->golos += quantidade;
}

int main (){
    struct Jogador j1;
    int quantidade;
    printf("Insira o nome do jogador: ");
    gets(j1.nome);
    printf("Insira o numero do jogador: ");
    scanf("%d", &j1.numero);
    printf("Insira o numero de golos do jogador: ");
    scanf("%d", &j1.golos);
    printf("Quantos golos quer adicionar ao jogador %s : ", j1.nome);
    scanf("%d", &quantidade);

    marcaGolos(&j1, quantidade);

    printf ("O total de golos do Jogador é: %d", j1.golos);
    return 0;
}
