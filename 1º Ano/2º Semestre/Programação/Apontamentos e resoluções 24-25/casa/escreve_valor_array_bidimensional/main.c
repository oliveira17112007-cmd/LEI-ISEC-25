#include <stdio.h>
void escreve_valor ( int nLin, int n_Col, int m[nLin][n_Col]) {
    int lin, col;
    printf ("Indique a posicao: \n");
    scanf( "%d %d", &lin,&col);
    printf("O valor nessa posicao e: %d \n", m[lin][col]);
}
int main(void) {
    int m1[2][3] = {{1,2,3},{7,8,9}};
    escreve_valor(2,3,m1);
    return 0;
}
