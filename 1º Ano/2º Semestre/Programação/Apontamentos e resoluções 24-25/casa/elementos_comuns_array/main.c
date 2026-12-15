#include <stdio.h>
 int Comuns (int *a,int *b, int tamA,int tamB) {
    int i,j, contador = 0;
    int *p = a, *q;
    for (i = 0; i < tamA;i++ ) {
        for ( q = b; q < b + tamB; q++) {
            if (*q == *p)
                contador++;
        }
        p++;
    }

    return contador;
}
int commons ( int a[], int b[], int tamA, int tamB) {
     int i, j, contador = 0;
     for (i = 0; i < tamA; i++) {
         for(j = 0; j <tamB;j++) {
             if (a[i] == b[j]) {
                 contador++;
             }
         }
     }
     return contador;
 }

int main(void) {
    int a[6] = {4,5,8,12,15,16};
    int b[8] = {3,5,6,7,9,11,12,15};
     int c[6] = {4,5,8,12,15,16};
   // printf(" Existem %d elementos comuns!\n", Comuns(a,b,6,8));
     printf(" Existem %d elementos comuns!\n", commons(a,b,6,8));
    return 0;
}
