#include <stdio.h>
#define N 10

int main(void) {
    int num, digitos, A[N], B[N], Az1[N], Bz1[N];

    // Inicializar os arrays a 0
    for (int i = 0; i < N; i++) {
        Az1[i] = 0;
        Bz1[i] = 0;
    }

    // Entrada de valores para A
    printf("Indique os valores de A: ");
    scanf("%d", &num);

    int tam_A = 0;  // Contador de dígitos significativos de A
    for (int i = N - 1; i >= 0; i--) {
        if (num > 0) {  // Processar enquanto houver dígitos no número
            digitos = num % 10;
            num = num / 10;
            A[i] = digitos;
            tam_A++;  // Contar dígitos significativos
        } else {
            A[i] = -1;  // Marcar posição vazia com -1
        }
    }

    // Marcar dígitos presentes em A
    for (int i = N - tam_A; i < N; i++) {  // Apenas dígitos válidos
        Az1[A[i]] = 1;
    }

    // Entrada de valores para B
    printf("Indique os valores de B: ");
    scanf("%d", &num);

    int tam_B = 0;  // Contador de dígitos significativos de B
    for (int i = N - 1; i >= 0; i--) {
        if (num > 0) {  // Processar enquanto houver dígitos no número
            digitos = num % 10;
            num = num / 10;
            B[i] = digitos;
            tam_B++;  // Contar dígitos significativos
        } else {
            B[i] = -1;  // Marcar posição vazia com -1
        }
    }

    // Marcar dígitos presentes em B
    for (int i = N - tam_B; i < N; i++) {  // Apenas dígitos válidos
        Bz1[B[i]] = 1;
    }

    // Imprimir os arrays Az1 e Bz1
    printf("Az1: ");
    for (int i = 0; i < N; i++) {
        printf("%d ", Az1[i]);
    }
    printf("\n");

    printf("Bz1: ");
    for (int i = 0; i < N; i++) {
        printf("%d ", Bz1[i]);
    }
    printf("\n");

    // Interseção
    for (int i = 0; i < N; i++) {
        if (Az1[i] == 1 && Bz1[i] == 1)
            printf("O numero %d e comum a ambos os conjuntos\n", i);
    }

    // União
    for (int i = 0; i < N; i++) {
        if (Az1[i] == 1 || Bz1[i] == 1)
            printf("O numero %d pertence a um dos conjuntos\n", i);
    }

    return 0;
}
