#include <stdio.h>
# define N 12

int ContaValores (int v[], int dim, int inf, int sup) {
    int conta = 0;
    for (int i = 0; i < dim; i++) {
        if ((v[i] >= inf ) && (v[i] <= sup))
            conta++;
    }
    return conta;
}
int main(void) {
    int vetor[N] = {12, 17, 8, 14, 7, 13, 17, 15, 12};
    int nota, primeira, segunda;
    float perc1, perc2, perc3;
    printf ("Introduza as notas dos restantes alunos!\n");
    for (int i = 9; i < N; i++) {
        do {
            printf("Aluno %d:",i+1);
            scanf("%d",&nota);
        }while (nota <0);
        vetor[i] = nota;
    }
    printf("Notas de todos os alunos:  ");
    for (int j = 0; j < N; j++) {
        printf("%d  ",vetor[j]);
    }
    primeira = vetor[0];
    segunda = vetor[0];
    for (int x = 1; x < N; x++) {
        if (vetor[x] > primeira) {
            segunda = primeira;
            primeira = vetor[x];
            if ((vetor[x] > segunda) && (vetor[x] <primeira))
                segunda = vetor[x];
        }
    }
    printf("\nAs duas melhores notas sao: %d %d\n",primeira,segunda);

    perc1 = (float)ContaValores(vetor,N, 0, 9)/(float) N * 100;
    perc2 = (float)ContaValores(vetor, N, 10, 14)/(float)N * 100;
    perc3 = (float)ContaValores(vetor, N, 15, 20)/(float)N * 100;
    printf("%.1f %% das notas estao no intervalo [0,9]\n",perc1);
    printf("%.1f %% das notas estao no intervalo [10,14]\n",perc2);
    printf("%.1f %% das notas estao no intervalo [15,20]\n",perc3);

    return 0;
}
