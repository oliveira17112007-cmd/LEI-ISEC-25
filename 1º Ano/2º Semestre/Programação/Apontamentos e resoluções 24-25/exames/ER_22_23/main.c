#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct artigo{
    char ref[10];
    int qtd;
    float preco;
};
int atualizaProdutos (char *nomeF,char *nomeG, int limite) {
    FILE *f,*g;
    float media;
    int totProd = 0;
    struct artigo p;
    struct artigo *tab = NULL;
    int contador = 0;

    f = fopen(nomeF,"rb+");
    if (f == NULL)
        return -1;
    fread(&media,sizeof(float),1,f);
    while (fread(&p,sizeof(struct artigo),1,f)==1)
        totProd++;
    tab = malloc(sizeof(struct artigo)*totProd);
    if (tab == NULL) {
        fclose(f);
        return -1;
    }
    fseek(f,-totProd*sizeof(struct artigo),SEEK_SET);
    fread(tab,sizeof(struct artigo),totProd,f);
    for (int i = 0; i < totProd;i++)
        tab[i].preco += tab[i].preco*0.1;
    media += media * 0.1;
    fseek(f,0,SEEK_SET);
    fwrite(&media,sizeof(float),1,f);
    fwrite(tab,sizeof(struct artigo),totProd,f);
    fclose(f);
    g = fopen(nomeG,"w");
    if (g == NULL) {
        free(tab);
        return -1;
    }
    for (int i = 0; i < totProd; i++) {
        if (tab[i].qtd < limite) {
            fprintf(g,"%s %d\n",tab[i].ref,tab[i].qtd);
            contador++;
        }
    }
    fclose(g);
    free(tab);
    return contador;
}
typedef struct sala no, *pno;
struct sala{
    char id[10];
    int total;
    pno prox;
};
typedef struct pessoa{
    char nome[100], num[20];
    pno p;
}aluno;
int verificaAlunos(char *a1, char *a2, pno lista, aluno *tab, int tam) {
    int flagA1 = 0, flagA2 = 0;
    char salaA1[10], salaA2[10];
    for (int i = 0; i < tam; i++) {
        if (strcmp(a1,tab[i].nome) == 0) {
            flagA1 = 1;
            strcpy(salaA1,tab[i].p->id);
        }else if (strcmp(a2,tab[i].nome) == 0) {
            flagA2 = 1;
            strcpy(salaA2,tab[i].p->id);
        }
    }
    if (flagA1 == 0 || flagA2 == 0)
        return -1;
    if (strcmp(salaA2,salaA1) == 0)
        return 1;
    return 0;
}
pno eliminaSala(pno lista, char *nsala) {
    pno ant,atual;
    ant = NULL;
    atual = lista;
    while (atual != NULL && strcmp(atual->id,nsala) != 0) {
        ant = atual;
        atual = atual->prox;
    }
    if (ant == NULL) {
        lista = atual->prox;
        free(atual);
        return lista;
    }
    ant->prox = atual->prox;
    free(atual);
    return lista;
}
pno transfereAl (aluno *v,int tot, pno p, char *nome, char *nsala) {
    pno aux;
    aux = p;
    pno origem;
    char salaorigem[10];
    while (aux != NULL && strcmp(aux->id,nsala) != 0)
        aux = aux->prox;
    if (aux == NULL) {
        printf("Sala nao existe\n");
        return p;
    }
    for (int i = 0; i < tot; i++) {
        if(strcmp(v[i].nome,nome) == 0) {
            origem = v[i].p;
            origem->total--;
            strcpy(salaorigem,origem->id);
            v[i].p = aux;
            v[i].p->total++;
            if (origem->total == 0) {
                p = eliminaSala(p,salaorigem);
            }
        }
    }
    return p;
}
int main(void) {
    printf("Hello, World!\n");
    return 0;
}
