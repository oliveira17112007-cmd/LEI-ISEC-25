#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct movimento mov;
typedef struct {
    int d, m, a;
} data;
struct movimento{
    data dMov;
    char nconta[15];
    int val;
};
typedef struct {
    int n_movimentos;
    int levantamentos;
    int depositos;
    int saldoAcumulado;
}infoConta;
mov* adicionaMovimento( mov *tab , int *total) {
    mov t, *aux;
    printf("Indique a data do movimento\n");
    scanf("%2d %2d %4d",&t.dMov.d,&t.dMov.m,&t.dMov.a);
    printf("Indique o num de conta\n");
    scanf("%s",t.nconta);
    printf("Indique o valor movimentado\n");
    scanf("%d",&t.val);
    aux = realloc(tab,sizeof(mov)*(*total+1));
    if (aux != NULL) {
        tab = aux;
        tab[*total]= t;
        (*total)++;
    }
    return tab;
}
void mostraTodos (mov *tab, int total) {
    int i;
    if (total == 0) {
        printf("Nao existem movimentos\n");
    }
    for (i = 0; i < total; i++) {
        printf("Data: %02d %02d %4d \t"
               "N conta: %s \t"
               "Valor: %d \t",tab[i].dMov.d,tab[i].dMov.m,tab[i].dMov.a,tab[i].nconta,tab[i].val);
    }
}
mov* eliminaMovimentosData(mov *tab, int *total, data d) {
    mov *aux,t;
    int i;
    if (*total == 0) {
        printf("Tabela vazia\n");
        return tab;
    }
    for (i = 0; i < *total; i++) {
        if (tab[i].dMov.d == d.d && tab[i].dMov.m == d.m && tab[i].dMov.a == d.a) {
            if (*total == 1) {
                free(tab);
                tab = NULL;
                *total = 0;
                return NULL;
            }
            t = tab[i];
            tab[i] = tab[*total-1];
            aux = realloc(tab,sizeof(mov)*(*total-1));
            if (aux == NULL) {
                printf("Erro de alocação de memoria\n");
                tab[i] = t;
                return tab;
            }
            tab = aux;
            (*total)--;
        }
    }
    return tab;
}
void mostraMovPeriodo(mov *tab, int total, data d, data y) {
    int dataInicio = d.a * 10000 + d.m * 100 + d.d;
    int dataFim = y.a * 10000 + y.m * 100 + y.d;
    for (int i = 0; i < total; i++) {
        int datamov = tab[i].dMov.a*10000 + tab[i].dMov.m*100+ tab[i].dMov.d;
        if ( datamov >= dataInicio && datamov <= dataFim) {
            printf("Data: %02d %02d %4d \t"
               "N conta: %s \t"
               "Valor: %d \t",tab[i].dMov.d,tab[i].dMov.m,tab[i].dMov.a,tab[i].nconta,tab[i].val);
        }
    }
}
    infoConta obterInfor(mov *tab, int total, char *nconta ) {
        int i;
        infoConta t = {0,0,0,0};
        for (int i = 0; i < total; i++) {
            if ( strcmp(nconta,tab[i].nconta) == 0) {
                    t.n_movimentos++;
                if (tab[i].val > 0) {
                    t.depositos++;
                }
                if (tab[i].val < 0) {
                    t.levantamentos++;
                }
                t.saldoAcumulado += tab[i].val;
            }
        }
        return t;
    }
int main(void) {
    mov *tab = NULL;
    int total = 0;
    tab = adicionaMovimento(tab,&total);
    mostraTodos(tab,total);
    free(tab);
    return 0;
}
