#include <stdio.h>
#define MAX_N 100 

void main(void) {
    int n, i;
    float soma = 0.0, media;
    
    int numeros[MAX_N]; 

    printf("Quantos números deseja inserir (máximo %d)? ", MAX_N);
    
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX_N) {
        printf("Erro: O tamanho deve ser um número entre 1 e %d.\n", MAX_N);
        return 1; // Sai do programa com erro
    }

    // 2. Loop para pedir os valores e guardar no array
    printf("\n--- Insira os valores ---\n");
    for (i = 0; i < n; i++) {
        printf("Digite o %dº número: ", i + 1);
        scanf("%d", &numeros[i]); // Guardamos diretamente na posição i do array
        
        // Vai somando logo para facilitar o cálculo final
        soma += numeros[i];
    }

    // 3. Calcular a média
    media = soma / n;

    // 4. Apresentar os resultados
    printf("\n--- Resultados ---\n");
    printf("Soma total: %.0f\n", soma);
    printf("Média: %.2f\n", media);

}