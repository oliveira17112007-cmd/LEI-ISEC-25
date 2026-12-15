#include <stdio.h>
int DeslocaElementos (int a1[], int d1) {
    int ultimo = a1[d1-1];
    for (int j = d1; j >0; j--) {
        a1[j] = a1[j-1];
    }
    a1[0] = ultimo;

}


int main(void) {
    int d;
    printf("Indique o numero de elementos do array\n");
    scanf("%d", &d);
    int a[d];
    for (int i = 0; i < d; i++) {
        printf("Indique os valores de a[%d]", i);
        scanf("%d", &a[i]);
    }
    DeslocaElementos(a,d);
    printf("Apos o deslocamento do vetor para uma  casa para a direita obtem-se: ");
    for (int l = 0; l < d; l++) {
        printf("%d", a[l]);
    }
    return 0;
}
