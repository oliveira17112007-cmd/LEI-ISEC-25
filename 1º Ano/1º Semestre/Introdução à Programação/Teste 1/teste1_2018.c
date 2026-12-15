#include <stdio.h>

void main(void) {
    int nfun=0,nfilhos=0,idade=0,i=0,p1=0,p2=0,p3=0;
    while (nfun>=0){
        printf("\n-------------\n");
        printf("Indique o seu numero de funcionario: ");
        scanf("%d",&nfun);
        if (nfun>=0){
            printf("Indique o numero de filhos com idade inferior a 9 anos: ");
            scanf("%d",&nfilhos);
            i = 0;  // Reinicializa o contador para cada novo funcionário
            while (i<nfilhos){
                idade = 0;  // Reinicializa a idade para cada novo filho
                while (idade <= 0 || idade > 8){
                    printf("Indique a idade do filho %d: ", i+1);
                    scanf("%d",&idade);
                }
                if (idade <=1){
                    p1=p1+1;
                }
                if (idade >1 && idade <=3){
                    p2=p2+1;
                }
                if (idade >3 && idade <=8){
                    p3=p3+1;
                }
                i=i+1;
            }
        }
    }
    printf("\n--------------\n");
    printf("--------------\n");
    printf("\nResumo final:");
    printf("\nSurpresas tipo 1 (0-1 anos) = %d", p1);
    printf("\nSurpresas tipo 2 (2-3 anos) = %d", p2);
    printf("\nSurpresas tipo 3 (4-8 anos) = %d", p3);
}