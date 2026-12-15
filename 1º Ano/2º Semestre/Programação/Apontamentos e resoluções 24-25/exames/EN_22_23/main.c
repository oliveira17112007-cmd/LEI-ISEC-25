#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct sala{
    char id[10];
    int total;
};
typedef struct pessoa no, *pno;
struct pessoa{
    char nome[100], num[20];
    // Nome e número do aluno
    struct sala* p; // Ptr. para a sala onde o aluno fará o teste
    pno prox;
};
void salaMaisOcupada ( struct pessoa *inicio,struct sala *tab, int total ) {
    struct pessoa *aux;
    char idMaior[10];
    strcpy(idMaior,tab[0].id);
    int maior = tab[0].total;
    int segundoMaior = -1;
    for (int i = 1; i < total; i++) {
        if (tab[i].total >= maior) {
            segundoMaior = maior;
            maior = tab[i].total;
            strcpy(idMaior,tab[i].id);
        }
    }
    if (segundoMaior == maior) {
        return;
    }
    aux = inicio;
    while (aux != NULL) {
        if (strcmp(aux->p->id,idMaior) == 0) {
            printf("O aluno %s \t n: %s realiza a prova na sala %s \n",aux->nome,aux->num,idMaior);
        }
        aux = aux->prox;
    }
    printf("A sala tem %d alunos",maior);

}
pno adiciona(pno lista,struct sala *s, int tot, char *nome,char *num) {
    char idSala[10];
    int menorSala = s[0].total;
    strcpy(idSala,s[0].id);
    pno ant, atual;
    for (int i = 1; i < tot; i++) {
        if (s[i].total < menorSala) {
            menorSala = s[i].total;
            strcpy(idSala,s[i].id);
        }
    }
    atual = lista;
    ant = NULL;
    while (atual != NULL && strcmp(atual->nome,nome) < 0) {
        ant = atual;
        atual = atual->prox;
    }
    pno novo = malloc(sizeof(struct pessoa));
    if (novo == NULL) {
        return lista;
    }
    for (int j = 0; j < tot; j++) {
        if (strcmp(s[j].id,idSala) == 0) {
            s[j].total++;
            novo->p = &s[j];
        }
    }
    strcpy(novo->nome,nome);
    strcpy(novo->num,num);
    novo->prox = NULL;
    if (ant ==  NULL) {
        novo->prox = atual;
        lista = novo;
    }else {
        novo->prox = atual;
        ant->prox = novo;
    }
    return lista;
}
typedef struct {int h, m;} tempo;
typedef struct Voo voo;
struct Voo{
    char codigo[6];
    char destino[4];
    int emTerra;
    tempo t;
};
voo* alteraFile (char *nomeF, tempo atual,char *codigoDest, int *total) {
    FILE *f;
    voo *tab = NULL, *voos = NULL;
    int totalVoos = 0, minutos_atuais,minVoo, contaDestIgual = 0;
    voo v;
    f = fopen(nomeF,"rb+");
    if (f == NULL)
        return NULL;
    while (fread(&v,sizeof(voo),1,f) == 1)
        totalVoos++;
    fseek(f,0,SEEK_SET);
    tab = malloc(sizeof(voo)*totalVoos);
    if (tab == NULL) {
        fclose(f);
        return NULL;
    }
    fread(tab,sizeof(voo),totalVoos,f);
    minutos_atuais = atual.h * 60 + atual.m;
    for (int i = 0; i < totalVoos; i++) {
        minVoo = tab[i].t.h * 60 + tab[i].t.m;
        if (minVoo - minutos_atuais < 0) {
            tab[i].emTerra = 0;
        }else {
            tab[i].emTerra = 1;
        }
    }
    fseek(f,-totalVoos*sizeof(voo),SEEK_CUR);
    fwrite(tab,sizeof(voo),totalVoos,f);
    for (int j = 0; j < totalVoos; j++) {
            if (strcmp(tab[j].destino,codigoDest)==0){
                contaDestIgual++;
        }
    }
    *total = contaDestIgual;
    if (contaDestIgual == 0) {
        free(tab);
        fclose(f);
        *total = 0;
        return NULL;
    }
    voos = malloc(sizeof(voo)*contaDestIgual);
    if (voos == NULL) {
        fclose(f);
        free(tab);
        return NULL;
    }
    int k = 0;
    for (int j = 0; j < totalVoos; j++) {
        if (strcmp(tab[j].destino,codigoDest)==0) {
            voos[k] = tab[j];
            k++;
        }
    }
    fclose(f);
    free(tab);
    return voos;
}
int main(void) {
    printf("Hello, World!\n");
    return 0;
}
