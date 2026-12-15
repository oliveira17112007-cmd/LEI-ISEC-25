#include <stdio.h>

// --- Funções Auxiliares ---

// Alínea a)
int posicaoDoMaior(int v[], int N) {
    int maxIndice = 0;
    for (int i = 1; i < N; i++) {
        if (v[i] >= v[maxIndice]) {
            maxIndice = i;
        }
    }
    return maxIndice;
}

// Alínea b)
void rodarDireita(int v[], int N) {
    int temp = v[N - 1];
    for (int i = N - 1; i > 0; i--) {
        v[i] = v[i - 1];
    }
    v[0] = temp;
}

// Função extra apenas para mostrar o array no ecrã
void imprimirArray(int v[], int N) {
    printf("[ ");
    for (int i = 0; i < N; i++) {
        printf("%d ", v[i]);
    }
    printf("]\n");
}

// --- Programa Principal (Alínea c) ---
int main() {
    int N;

    // 1. Leitura do tamanho
    printf("Quantos elementos tem o array? ");
    scanf("%d", &N);

    if (N <= 0) return 0; // Validação simples

    int v[N]; // Em C99 ou superior, isto é válido (VLA). Caso contrário, usar malloc ou tamanho fixo ex: v[100].

    // 2. Leitura dos elementos
    printf("Introduza os %d valores inteiros:\n", N);
    for (int i = 0; i < N; i++) {
        printf("Elemento %d: ", i);
        scanf("%d", &v[i]);
    }

    printf("\n--- Estado Inicial ---\n");
    imprimirArray(v, N);

    // 3. Lógica de Rotação
    // Enquanto o índice do maior elemento NÃO for o último índice (N-1)
    int contadorRotacoes = 0;
    
    while (posicaoDoMaior(v, N) != N - 1) {
        rodarDireita(v, N);
        contadorRotacoes++;
        
        // Mostrar o passo a passo (opcional, mas ajuda a visualizar)
        printf("Rotacao %d: ", contadorRotacoes);
        imprimirArray(v, N);
    }

    printf("\n--- Resultado Final ---\n");
    printf("O maior elemento encontra-se agora na ultima posicao.\n");
    imprimirArray(v, N);

    return 0;
}

