
#include <stdio.h>

#include "banco.h"

#include <string.h>

// Escreve conteudo do ficheiro binario na consola
// O nome do ficheiro érecebido como parâmetro
void printFile(char *nomeF){
    cliente a;
    FILE *f;

    f = fopen(nomeF, "rb");
    if(f == NULL){
        printf("Erro no acesso ao ficheiro.\n"); return;
    }
    while(fread(&a, sizeof(cliente), 1, f) == 1)
        printf("%s - %s - %d - %d\n", a.nome, a.morada, a.conta, a.montante);
    fclose(f);
}

// Escreve tamanho do ficheiro binario e numero de clientes armazenados na consola
// O nome do ficheiro érecebido como parâmetro
void printDados(char *nomeF){
    FILE *f;

    f = fopen(nomeF, "rb");
    if(f == NULL){
        printf("Erro no acesso ao ficheiro.\n"); return;
    }
    fseek(f, 0, SEEK_END);
    printf("\nTamanho do ficheiro: %ld\n", ftell(f));
    printf("Numero de clientes: %ld\n", ftell(f) / sizeof(cliente));

    fclose(f);
}

// Corrige morada de um cliente armazenado no ficheiro
// Recebe nome do ficheiro, nome do cliente e nova morada
// Devolve 1 se a correcao for efetuada com sucesso, ou 0, caso contrario
int corrigeMorada(char *nomeF, char *nomeC, char *nMorada){
    FILE *f;
    cliente c;
    f = fopen(nomeF, "rb+");
    if(f == NULL){
        printf("Erro no acesso ao ficheiro.\n"); return;
    }
    while(fread(&c, sizeof(cliente), 1, f) == 1) {
        if (strcmp(nomeC,c.nome)==0) {
            strcpy(c.morada,nMorada);
            fseek(f,-sizeof(cliente),SEEK_CUR);
            fwrite(&c,sizeof(cliente),1,f);
            fclose(f);
            return 1;
        }
    }
    return 0;
}

// Escreve conteudo do ficheiro binario na consola. A informação deve ser listada por ordem alfabética inversa
// O nome do ficheiro érecebido como parâmetro
void printFileInv(char *nomeF) {
    FILE *f;
    cliente c;
    int numC;
    f = fopen(nomeF, "rb");
    if(f == NULL){
        printf("Erro no acesso ao ficheiro.\n");return;
    }
    fseek(f, 0, SEEK_END);
    numC = ftell(f) / sizeof(cliente);
    int x = 1;
    while (numC != 0) {
        fseek(f,-x*sizeof(cliente),SEEK_END);
        fread(&c, sizeof(cliente), 1, f);
        printf("%s - %s - %d - %d\n", c.nome, c.morada, c.conta, c.montante);
        numC--;
        x++;
    }
    fclose(f);
}


// Transfere montante entre 2 clientes
// Recebe nome do ficheiro, identificacaos clientes envolvidos na operacaa e montante a transferir
// Devolve 1 se a transferencia for efetuada com sucesso, ou 0, caso contrario
int transfere(char *nomeF, char *or, char *dest, int valor){
    FILE *f;
    cliente c;
    f = fopen(nomeF, "rb+");
    int posOr, posDest;
    int existeOR = 0 , existeDEST = 0 ;
    if(f == NULL){
        printf("Erro no acesso ao ficheiro.\n"); return 0;
    }
    while(fread(&c, sizeof(cliente), 1, f) == 1) {
        if (strcmp(or,c.nome)==0) {
            existeOR = 1;
             posOr = ftell(f)-sizeof(cliente);
            if (c.montante < valor) {
            printf("O cliente nao tem montante suficiente para transferir\n");
            }
        }
        if (strcmp(dest,c.nome) == 0) {
            existeDEST = 1;
             posDest = ftell(f)-sizeof(cliente);
        }
    }
    if (existeOR == 1 && existeDEST == 1) {
        fseek(f,posOr,SEEK_SET);
        fread(&c,sizeof(cliente),1,f);
        printf("%s",c.nome);
        c.montante -= valor;
        fseek(f,-sizeof(cliente),SEEK_CUR);
        fwrite(&c,sizeof(cliente),1,f);
        fseek(f,posDest,SEEK_SET);
        fread(&c,sizeof(cliente),1,f);
        printf("%s",c.nome);
        c.montante += valor;
        fseek(f,-sizeof(cliente),SEEK_CUR);
        fwrite(&c,sizeof(cliente),1,f);
        fclose(f);
        return 1;
    }
    fclose(f);
    return 0;
}

// Elimina um cliente do ficheiro, mantendo a ordem alfabetica
// Recebe nome do ficheiro e nome do cliente a eliminar
// Devolve 1 se a eliminação for efetuada com sucesso, ou 0, caso contrario
int eliminaC(char *nomeF, char *nome){
    FILE *f,*g;
    cliente c;
    f = fopen(nomeF, "rb");
    int encontrou = 0;
    if(f == NULL){
        printf("Erro no acesso ao ficheiro.\n"); return 0;
    }
    g = fopen("temp","wb");
    if(g == NULL){
        printf("Erro no acesso ao ficheiro.\n"); return 0;
    }
    while(fread(&c, sizeof(cliente), 1, f) == 1) {
        printf("%s",c.nome);
        if (strcmp(c.nome,nome) == 0) {
            encontrou = 1;
        }else {
        fwrite(&c,sizeof(cliente),1,g);
        }
    }
    fclose(f);
    fclose(g);
    if (encontrou == 1) {
        printf("%d",remove(nomeF));
        rename("temp",nomeF);
        return 1;
    }
    remove("temp");
    return 0;
}