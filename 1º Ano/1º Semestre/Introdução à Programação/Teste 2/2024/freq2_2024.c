#include <stdio.h>

#define N 5 // Total meses a considerar 

// Protótipo da função auxiliar sugerida no enunciado 
int arredonda(float r);

/*
 * Alínea a) Desenvolvimento da função compara [cite: 12]
 */
int compara(int t_int[], float t_real[], int tam, char c[]) {
    int contagem_iguais = 0;
    int real_arredondado;

    for (int i = 0; i < tam; i++) {
        // Usar a função arredonda conforme instrução 
        real_arredondado = arredonda(t_real[i]);

        if (real_arredondado < t_int[i]) {
            c[i] = '<';
        } else if (real_arredondado > t_int[i]) {
            c[i] = '>';
        } else {
            c[i] = '=';
            contagem_iguais++; // Devolver o número de elementos com valor '=' [cite: 14]
        }
    }
    return contagem_iguais;
}

/*
 * Alínea b) Programa principal (main) [cite: 17, 25]
 */
void main() {
    // Definir vetor de previsões com os valores indicados 
    int t_pr[N] = {10, 12, 14, 17, 20};
    
    float t_real[N];
    char comp[N];
    int qtd_iguais;

    // 1. Obter do utilizador as temperaturas reais 
    printf("Insira as temperaturas medias dos %d meses:\n", N);
    for (int i = 0; i < N; i++) {
        printf("media do mes %d: ", i + 1);
        scanf("%f", &t_real[i]);
    }

    // 2. Preencher o vetor de comparação usando a função compara [cite: 18]
    qtd_iguais = compara(t_pr, t_real, N, comp);

    // 3. Apresentar os resultados conforme o exemplo [cite: 20, 31]
    printf("\ntemperaturas iguais %d\n", qtd_iguais);

    for (int i = 0; i < N; i++) {
        // Formato: mes X (Real SINAL Previsto)
        // Nota: O exemplo mostra float com 2 casas decimais (ex: 9.40)
        printf("mes %d (%.2f %c %d)\n", i + 1, t_real[i], comp[i], t_pr[i]);
    }
}

// Implementação da função arredonda (necessária para o programa funcionar)
// Lógica: Se a parte decimal for >= 0.5, soma 1, senão mantém.
int arredonda(float r) {
    return (int)(r + 0.5);
}