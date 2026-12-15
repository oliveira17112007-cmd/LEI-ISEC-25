#include <stdio.h>
#define N 5
int main(void) {
    int i, v[N],soma;
    float media;
    i=0; soma = 0;
    for (i=0 ; i < N; i++ ) {
        printf("Indique os valores do elementos do vetor v[%d] \n",i);
        scanf("%d", &v[i]);
        soma = soma + v[i];
    }
    media = (float) soma/ N;
    printf("A media e: %.2f",media);
    return 0;
}
