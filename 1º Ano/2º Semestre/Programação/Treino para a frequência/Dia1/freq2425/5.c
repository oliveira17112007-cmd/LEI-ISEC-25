#include <stdio.h>
#include <string.h>

typedef struct dados prova; 
struct dados{ 
    int uc;    // Código numérico da unidade curricular 
    char sala[10];  // Código da sala em que foi realizada a prova 
    int pontuacao;  // Nota obtida em percentagem 
}; 

float calcula(prova tab[], int tam, int codUC, int *tot){
    int i,media,soma,conta;

    for(i = 0; i< tam; i++){
        
        strcat(tab[i].sala,"X");

        
        if(tab[i].uc == codUC){
            soma += tab[i].pontuacao;
            conta++;
        }
        *tot = conta;

        if (conta !=0){
            return (float)soma/conta;
        }
        else{
            return -1;
        }

    }
}