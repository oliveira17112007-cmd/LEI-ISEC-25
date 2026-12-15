#include <stdio.h>
#define DIM_TAB 10
void OrdemDecrescente (v1[],tam) {
    int posicao_maior = 0;
    for (int i = 1; i < tam; i++) {
        if ( posicao_maior <= v1[i])
            posicao_maior = i;
    }
}
int main(void) {
    int v[DIM_TAB];
    for (int i = 0; i < DIM_TAB ;i++) {
        printf("Indique os valores de v[%d]",i);
        scanf("%d", &v[i]);
    }
    return 0;
}
