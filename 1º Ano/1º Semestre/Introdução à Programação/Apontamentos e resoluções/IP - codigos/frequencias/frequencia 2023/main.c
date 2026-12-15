#include <iso646.h>
#include <stdio.h>

int main(void) {
    float nota, nota_final;
    int contadorAlunos = 1, presencas, contadorAprovados = 0;

    printf("Aluno %d: Indique a nota das avaliacao : ", contadorAlunos);
    scanf("%f", &nota);

    while (nota >= 0) {
        printf("Indique o numero de presencas (maximo 14): ");
        scanf("%d", &presencas);

        nota_final = nota;

        if (presencas > 10) {
            nota_final += 1.5;
        } else if (presencas >= 7 && presencas <= 10) {
            nota_final += 0.75;
        } else if (presencas < 3) {
            nota_final -= 1;
        }

        if (nota_final >= 10) {
            contadorAprovados++;
        }

        int notaInteira;

        notaInteira = nota_final;

        nota_final= nota_final-notaInteira;
        if (nota_final >= 0.5) {
            nota_final = 1;
        }
        nota_final = nota_final + notaInteira;

        printf("Nota final do aluno %d: %.2f\n", contadorAlunos, nota_final);

        contadorAlunos++;
        printf("Aluno %d: Indique a nota das avaliacao (ou um valor negativo para sair): ", contadorAlunos);
        scanf("%f", &nota);  // Update nota for the next loop iteration
    }

    printf("Numero de alunos aprovados: %d\n", contadorAprovados);
    return 0;
}
