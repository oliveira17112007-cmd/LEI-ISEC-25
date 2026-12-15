#include <stdio.h>
typedef struct info dados;
struct info{
    int v[5];
    int *p;
    float media;
};
void imprimeStruct ( dados *tab, int tam) {
    for (int i = 0; i < tam; i++) {
        printf("Vetor:\n");
        for (int j = 0; j < 5; j++) {
            printf("%d ",tab[i].v[j]);
        }
        printf("Maior: %d\t media: %.2f\n",*tab[i].p, tab[i].media);

    }
}
int processa(dados *tab, int tam, float limA, float limB) {
    int i,j, soma = 0, contador = 0;
    for (int i = 0; i < tam; i++) {
        int *maior = &tab[i].v[0];
        soma = 0;
        for (int j = 0; j < 5;j++) {
            soma += tab[i].v[j];
            if (tab[i].v[j] > *maior) {
                maior = &tab[i].v[j];
                tab[i].p = maior;
            }
        }
        tab[i].media = (float)soma/5;
        if (tab[i].media >= limA && tab[i].media <= limB) {
            contador++;
        }
    }
    return contador;
}
int main(void) {
    struct info tab[3] = {
        {{10, 20, 30, 40, 50}, NULL, 0},
        {{5, 15, 25, 35, 45}, NULL, 0},
        {{1, 2, 3, 4, 5}, NULL, 0}
    };
    int x;
    float lim_inf = 10, lim_sup = 30;
    x = processa(tab,3,lim_inf,lim_sup);
    printf("Medias contabilizadas: %d\n",x);
    imprimeStruct(tab,3);
    return 0;
}
