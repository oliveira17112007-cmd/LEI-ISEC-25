#include <stdio.h>
#define N 6 
void MostraArray (int t[],int tam) {
    int i;
    for (i = 0; i <tam;i++) {
        printf("%d",t[i]);
    }
    printf("\n");
}

int ObtemDigito(int i) {
    int num;
    do {
        printf("Digito %d:",i);
        scanf("%d",& num);
    }while (num <0|| num>9);
    return num;
}


void main(void) {
    int a[N] = {0,1,3,2,9,9}, b[N]={0,0,0,0,0,0};

    int soma, ant, i;
    printf ("Introduza os 5 digitos de um numero\n");
    for ( i = 1; i < N;i++) {
        b[i]= ObtemDigito(i);
    }
    MostraArray(a,N);
    MostraArray(b,N);
    printf("-------\n");
    int s[N];
    ant = 0;
    for ( int j = N-1; j >= 0; j--) {
        soma = a[j]+b[j]+ant;
        if (soma > 9 ) {
            s[j] = soma % 10;
            ant = soma/10;
        } else{
            s[j] = soma;
            ant = 0;
        }
    }
    MostraArray(s,N);
}
