#include <stdio.h>

void main(void){
    int aprovados=0, i=0;
    float nota=0.0;
    while (nota>=0.0){
        nota= 0.0;
        int total= 0, presenca;
        i= i+1;
        printf ("\nAluno %d: Indique as notas das avaliações: ", i);
        scanf ("%f",&nota);
        do {
           printf ("Indique o numero de presenças (0 a 14): ");
           scanf ("%d",&presenca); 
           if (presenca<=0 || presenca>14){
               printf ("Número de presenças inválido. Tente novamente.\n");
           }
        } while (presenca<=0 || presenca>14);

        if (presenca>10){
            total= nota + 1.5;
        }
        if (presenca >= 7 && presenca <=10){
            total= nota+0.75;
        }
        if (presenca < 3){
            total= nota-1.0;
        }
        if (presenca >=3 && presenca <7){
            total= nota;
        }
        if (total>=10){
            aprovados= aprovados+1;
        }
    }
    printf ("\nTotal de alunos aprovados: %d\n",aprovados);
}