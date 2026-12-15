
#include "funcao.h"
#include <string.h>
#include <stdio.h>

// Nome: (anonimo)
// Número: 20XXXXXXXX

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
int verificaVogal( char c) {
    if (c == 'a' || c == 'e'|| c == 'i' || c == 'o' || c == 'u') {
        return 1;
    }
    return 0;
}
int contaVogais( int nlin, int ncol, char matriz_pal[nlin][ncol], int i ) {
    int contador = 0;
        for (int j = 0; matriz_pal[i][j] != '\0';j++) {
            if (verificaVogal(matriz_pal[i][j]) == 1) {
                contador++;
            }
        }
    return contador;
}

int verificaBissexto (int ano) {
        if((ano % 4 == 0 &&  ano % 100 != 0) || ano % 400 == 0 ) {
            return 1;
        }
    return 0;
}
void desafio2(projeto a[], int tam) {
    int dias_mes [12]= {31,28,31,30,31,30,31,31,30,31,30,31};
    int n_meses = 0, total = 0;
    int n_vogais = 0;
    for (int i = 0; i < tam;i++) {
        if (verificaBissexto(a[i].inicio.ano) == 1) {
            dias_mes[1] = 29;
        }
        if (a[i].inicio.mes == a[i].final.mes) {
            a[i].duracao = a[i].final.dia - a[i].inicio.dia;
        }else if (a[i].final.mes == a[i].inicio.mes + 1) {
            a[i].duracao = (dias_mes[a[i].inicio.mes - 1] - a[i].inicio.dia) + a[i].final.dia;
        }else {
            n_meses = a[i].final.mes - a[i].inicio.mes - 1;
            for(int j = 0; j < n_meses; j++ ) {
                total += dias_mes[a[i].inicio.mes + j]; // somar meses completos
            }
            a[i].duracao = total + (dias_mes[a[i].inicio.mes-1] - a[i].inicio.dia) + a[i].final.dia;
        }

        for (int linha = 0; linha < 4; linha++) {
            n_vogais = contaVogais( 4,20,a[i].palavras, linha);
            if (n_vogais == 2) {
                int tamanho_pal = strlen(a[i].palavras[linha]);
                char primeiro_c = a[i].palavras[linha][0];
                char ultimo_c = a[i].palavras[linha][tamanho_pal-1];
                if (verificaVogal(primeiro_c) == 1 && verificaVogal(ultimo_c) == 1) {
                    a[i].valor += 10;
                }

            }
            else if (n_vogais > 3) {
                a[i].valor += 1;
            }else if (n_vogais == 1){
                a[i].valor += 5;
            }
        }

    }
}


