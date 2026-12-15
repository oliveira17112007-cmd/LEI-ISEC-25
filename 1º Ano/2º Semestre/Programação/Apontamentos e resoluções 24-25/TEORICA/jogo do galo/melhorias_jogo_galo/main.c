#include <stdio.h>

#define MAX_DIM 5// dimensão máxima do tabuleiro
#define MIN_DIM 3 // dimensão minima do tabuleiro
void escreve_tab(char t[MAX_DIM][MAX_DIM],int DIM){
    int i, j;

    printf("\n\n");
    for(i=0; i<DIM; i++){
        for(j=0; j<DIM; j++)
            printf(" %c ", t[i][j]);
        putchar('\n');
    }
}

void escreve_resultado(int ganhou){
    if(ganhou == 0)
        printf("\nEmpate\n\n");
    else
        printf("\nGanhou o jogador %d\n\n", ganhou);
}


int linha(char t[MAX_DIM][MAX_DIM],int DIM){
    int i, j;

    for(i=0; i<DIM; i++)
        if(t[i][0] != '_'){
            for(j=0; j<DIM-1 && t[i][j] == t[i][j+1]; j++)
                ;
            if(j==DIM-1)
                return 1;
        }
    return 0;
}

int coluna(char t[MAX_DIM][MAX_DIM],int DIM){
    int i, j;
    for (j = 0; j < DIM; j++)
        if (t[0][j] != '_') {
            for (i = 0; i < DIM-1 && t[i][j] == t[i+1][j];i++);
            if (i == DIM-1)
                return 1;
        }
    return 0;
}


int diag(char t[MAX_DIM][MAX_DIM], int DIM){
    int i;
    if (t[0][0] != '_') {
        for(i = 0; i < DIM-1 && t[i][i] == t[i+1][i+1];i++ );
        if(i == DIM-1)
            return 1;
    }
    if (t[0][DIM-1] != '_') {
        for (i = 0; i < DIM-1 && t[i][DIM-1-i] == t[i+1][DIM-2-i];i++);
        if (i == DIM-1)
            return 1;
    }
    return 0;
}


void escolhe_jogada(char t[MAX_DIM][MAX_DIM],int DIM,int jogador){
    int pos;

    printf("\nE a vez do jogador %d\n", jogador);
    do{
        printf("Posicao: ");
        scanf(" %d", &pos);
    }while(pos<1 || pos>DIM*DIM || t[(pos-1)/DIM][(pos-1)%DIM] != '_');

    if(jogador == 1)
        t[(pos-1)/DIM][(pos-1)%DIM] = 'X';
    else
        t[(pos-1)/DIM][(pos-1)%DIM] = 'O';
}


void inicializa_tab(char t[MAX_DIM][MAX_DIM], int DIM){
    int i,j;

    for(i=0; i<DIM; i++)
        for(j=0; j<DIM; j++)
            t[i][j] = '_';
}


int main(){
    int d,joga, n_jogadas, ganhou;
    char tab[MAX_DIM][MAX_DIM];
    do {
        printf("Indique a dimensao do tabuleiro (entre %d e %d)\n", MIN_DIM,MAX_DIM);
        scanf("%d",&d);
    }while (d < MIN_DIM || d > MAX_DIM);
    printf("Tabuleiro com dimensao %d X %d\n",d,d);
    joga=1;
    n_jogadas=0;
    ganhou=0;

    inicializa_tab(tab,d);
    do{
        escreve_tab(tab,d);
        escolhe_jogada(tab,d, joga);
        n_jogadas ++;

        if(linha(tab,d)==1 || coluna(tab,d)==1 || diag(tab,d)==1)
            ganhou = joga;
        else
            joga = joga%2 + 1;
    }
    while(ganhou==0 && n_jogadas < d*d);

    escreve_tab(tab,d);
    escreve_resultado(ganhou);
    return 0;
}

