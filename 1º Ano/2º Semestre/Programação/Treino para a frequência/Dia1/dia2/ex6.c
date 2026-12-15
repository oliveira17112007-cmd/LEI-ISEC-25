#include <stdio.h>

int comuns(int *tabA, int tamA, int *tabB, int tamB){
    int i,j,cont=0;
    for(i=0;i<tamA;i++){
       for(j=0;j<tamB;j++){
        if(tabA[i]==tabB[j]){
            cont++;
            break;
        }
       }
    } 
    return cont;
}

int main(){
    int tamA, tamB,i,reps;
    printf("Insira o tamanho da Tabela A: ");
    scanf("%d", &tamA);
    int tabA[tamA];
    printf ("Insira os valores da Tabela A");
    for(i=0;i<tamA;i++){
        printf ("Insira o %dº valor: ",i+1);
        scanf ("%d", &tabA[i]);
    }
    printf("Insira o tamanho da Tabela B: ");
    scanf("%d", &tamB);
    int tabB[tamB];
    printf ("Insira os valores da Tabela B");
    for(i=0;i<tamB;i++){
        printf ("Insira o %dº valor: ",i+1);
        scanf ("%d", &tabB[i]);
    }

    reps = comuns(tabA, tamA,tabB,tamB);

    printf("O numero de valores repetidos é %d.", reps);
    return 0;
}