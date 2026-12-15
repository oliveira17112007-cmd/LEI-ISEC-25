#include <stdio.h>

int main(void) {
    float nota_1, nota_2, nota_final, soma_notas=0, media;
    int aluno, reprovados = 0,aprovados = 0, presencas;
    for (aluno = 1; aluno <= 12; aluno++) {
        printf("Indique a nota do teste 1\n");
        scanf("%f",&nota_1);
        printf("Indique a nota do teste 2\n");
        scanf("%f",&nota_2);
        printf("Indique o numero de presencas\n");
        scanf("%d", &presencas);

        }
        nota_final = (nota_1 + nota_2) / 2;
        if ( (nota_final >= 9.5) && (presencas >= 50*0.25) ) {
            soma_notas = soma_notas+nota_final;
            aprovados++;
            media = soma_notas/aprovados;
        } else {
            reprovados++;
        printf("O numero de aprovados e: %d", aprovados);
        printf("O numero de reprovados e: %d",reprovados);
        printf("A media das notas da turma e: %.2f", media);

    }



    return 0;
}
