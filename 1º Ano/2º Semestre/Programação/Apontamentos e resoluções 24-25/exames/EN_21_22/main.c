#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct cliente{
    int id;
    char cc[10];
    float valor;
    // id numérico do cliente
    // Número do cartão de cidadão
    // Valor gasto em compras desde o início do mês
    float v_divida; // Valor em divida desde o início do mês
    char cCert;
    // Cliente certificado (S/N)
};
void alteraFile (char *nomeF) {
    FILE *f;
    char dados[10] = "NA";
    struct cliente c,*clientes = NULL;
    float limite;
    int totc, nceri;
    f = fopen(nomeF,"rb+");
    if (f == NULL)
        return;
    fread(&totc,sizeof(int),1,f);
    fread(&nceri,sizeof(int),1,f);
    clientes = malloc(sizeof(struct cliente)*totc);
    if (clientes == NULL) {
        fclose(f);
        return;
    }
    fread(clientes,sizeof(struct cliente),totc,f);
    for (int i = 0; i < totc; i++) {
        strcpy(clientes[i].cc,dados);
        limite = clientes[i].valor*0.1;
        if (clientes[i].v_divida < limite) {
            nceri++;
           clientes[i].cCert = 'S';
        }else
            clientes[i].cCert = 'N';
    }
    fseek(f,-totc*sizeof(struct cliente),SEEK_CUR);
    fseek(f,-sizeof(int),SEEK_CUR);
    fwrite(&nceri,sizeof(int),1,f);
    fwrite(clientes,sizeof(struct cliente),totc,f);
    fclose(f);
    free(clientes);
}

typedef struct data{
    int dia, mes, ano;
    struct data *prox;} *pdata;

typedef struct pessoa aluno, *paluno;
struct pessoa{
char nome[100]; // Nome do aluno
int num;  // Número do aluno
int nprovas;  // Provas realizadas
int* notas;  // Ponteiro para a tabela com as notas
pdata faltas; // Ponteiro para a lista com registo de faltas
paluno prox;
};
void mostraInfo(paluno lista){
paluno aux;
aux = lista;
float media;
int soma = 0;
while (aux != NULL){
if (aux->nprovas == 0)
media = 0.0;
else{
soma = 0;
for (int i = 0; i < aux->nprovas;i++){
soma += aux->notas[i];
}
media = (float)soma/aux->nprovas;
}
printf ("%s, %d provas: %.1f",aux->nome,aux->nprovas,media);
aux = aux->prox;
}
}
int main(void) {
    printf("Hello, World!\n");
    return 0;
}
