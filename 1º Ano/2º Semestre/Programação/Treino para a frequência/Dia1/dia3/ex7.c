#include <stdio.h>
#include <string.h>

// 1. O MOLDE GLOBAL (Obrigatório estar antes de tudo)
struct Jogador {
    char nome[50];
    int numero;
    int golos;
};

// 2. A TUA FUNÇÃO (Onde a magia vai acontecer)
int extraiGoleadores(struct Jogador *tabelaIn, int tamIn, struct Jogador *tabelaOut, int minimo_golos) {
    int i, j = 0; 
    for (i=0;i<tamIn;i++){
        if(tabelaIn[i].golos>=minimo_golos){
            tabelaOut[j]=tabelaIn[i];
            j++;
        }
    }

    return j;
}

int guardaFicheiro(struct Jogador *tabela, int tam){
    int i;
    FILE *ficheiro = fopen("craques.txt", "w");
    if (ficheiro == NULL) {
        printf("Erro ao abrir o ficheiro!\n");
        return 1; 
    }
    for(i=0;i<tam;i++){
        fprintf(ficheiro,"o jogador %s marcou %d golos.",tabela[i].nome,tabela[i].golos);
    }
    fclose(ficheiro);
    return 0;
}

// 3. A MAIN (Para testarmos se o teu código acima funciona)
int main() {
    int i, tam_final;
    int min_golos = 10; // O nosso critério: queremos quem marcou 10 ou mais

    // NÍVEL PRO: Criar a tabela original já com jogadores para testar rápido!
    struct Jogador equipa[5] = {
        {"Rodrigo", 10, 15}, // Tem mais de 10 -> DEVE PASSAR
        {"Rita",    5,  2},  // Menos de 10 -> NÃO PASSA
        {"João",    7,  12}, // Tem mais de 10 -> DEVE PASSAR
        {"Ana",     9,  0},  // Menos de 10 -> NÃO PASSA
        {"Hugo",    3,  10}  // Tem exatamente 10 -> DEVE PASSAR
    };
    int tam_equipa = 5;

    // Tabela vazia para receber os craques (no máximo, tem o tamanho da equipa toda)
    struct Jogador goleadores[5]; 

    // Chamamos a tua função e guardamos o novo tamanho
    tam_final = extraiGoleadores(equipa, tam_equipa, goleadores, min_golos);

    // Imprimir o resultado para validarmos a tua lógica
    printf("\n--- LISTA DE GOLEADORES (Critério: >= %d) ---\n", min_golos);
    printf("Foram encontrados %d jogadores:\n", tam_final);
    
    for (i = 0; i < tam_final; i++) {
        printf("- %s (Camisola %d): %d golos\n", goleadores[i].nome, goleadores[i].numero, goleadores[i].golos);
    }
    guardaFicheiro(goleadores, tam_final);
    printf("\nOs dados foram guardados no ficheiro 'craques.txt' com sucesso!\n");

    return 0;
}