
#include "funcao.h"
#include <string.h>
#include <stdio.h>

// Nome:
// Número:

// Deve cumprir todas as regras de submissão (ver enunciado), caso contrário o trabalho poderá não ser avaliado

void mostraTab(projeto a[], int tam){
    int i;

    for(i=0; i<tam; i++){
        printf("Projeto %d:\n", i);
        printf("Inicio: %2.2d:%2.2d:%4d\tFinal: %2.2d:%2.2d:%4d\tDuracao: %d\n",
               a[i].inicio.dia, a[i].inicio.mes, a[i].inicio.ano,a[i].final.dia, a[i].final.mes, a[i].final.ano, a[i].duracao);
        printf("Palavras chave: {%s, %s, %s, %s}\n", a[i].palavras[0], a[i].palavras[1], a[i].palavras[2], a[i].palavras[3]);
        printf("Orcamento: %d\n\n", a[i].valor);
    }
}

// Escreva o codigo da função:
// void desafio2(projeto a[], int tam);

// Recebe:
// Tabela de estruturas do tipo projeto (a)
// Dimensão da tabela (tam)

// As estruturas armazenadas na tabela têm os campos inicio, final e pal completamente preenchidos.
// Para cada uma destas estruturas, a função deve preencher os campos duracao e valor:
// 1.Colocar no campo duracao o número de dias que decorreram entre o início e o final do projeto
// 2. Colocar no campo valor o orçamento total do projeto.


void desafio2(projeto a[], int tam){

}


