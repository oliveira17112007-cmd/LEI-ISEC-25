#include <stdio.h>

void inverteTabela(int *tab, int tam){
    int i,memo,mid;
    mid=tam/2;
    for(i=0;i<mid;i++){
        memo=tab[i];
        tab[i]=tab[tam-i-1];
        tab[tam-i-1]=memo;
    }
}

int main(){
    int tam,i;
    printf ("Insira o Tamanho da tabela.");
    scanf ("%d",&tam);
    int tab[tam];
    for (i=0;i<tam;i++){
        printf ("Insira o %d valor da tabela: ",i+1);
        scanf("%d",&tab[i]);
    }
    inverteTabela(tab,tam);

    printf ("A tabela atualizada: {");
    for (i=0;i<tam;i++){
        printf ("%d",tab[i]);
    }
    printf (" }");

    return 0;
}