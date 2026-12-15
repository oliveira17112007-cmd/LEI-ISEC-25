#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct dadosUc
uc, *pUc;
typedef struct dadosSala sala, *pSala;
typedef struct {int dia, mes, ano;} data;
struct dadosUc{
    char refUc[100];
    //  Nome da Unidade Curricular
    data dataEx;       //  Data do exame
    pSala lista;
    // Ponteiro para a lista de salas
};
struct dadosSala{
    char refSala[100];  //  Nome da sala
    int capacidade;
    // Capacidade de sala
    pSala prox;
};
void mostra_reservaSala(pUc *tab,int total, char *sala ) {
    pSala aux;
    for (int i = 0; i < total; i++) {
        aux = tab[i]->lista;
        while (aux != NULL) {
            if (strcmp(aux->refSala,sala)==0) {
                printf("A UC %s tem a sala %s reservada\n",tab[i]->refUc,sala);
            }
            aux = aux->prox;
        }
    }

}
pUc eliminaUc (pUc v, int *nUcs,data d) {
    pSala ant, atual;
    for (int i  = 0; i < (*nUcs); i++) {
        if ((d.ano > v[i].dataEx.ano) || (d.ano == v[i].dataEx.ano && d.mes > v[i].dataEx.mes) ||
            (d.ano == v[i].dataEx.ano && d.mes == v[i].dataEx.mes && d.dia > v[i].dataEx.dia)) {
            atual = v[i].lista;
            ant = NULL;
            while (atual != NULL) {
                ant = atual;
                atual = atual->prox;
                free(ant);
            }
            for (int j = i; j < (*nUcs)-1;j++) {
                v[j] = v[j+1];
            }
            (*nUcs)--;
            i--;
            }
    }
        pUc aux = realloc(v,(*nUcs)*sizeof( struct dadosUc));
        if (aux == NULL) {
            printf("Erro na alocacao\n");
        }else {
            v = aux;
        }
        return v;
}
typedef struct a autor;
typedef struct b livro;
struct a{
    char nome[100];
    int idA;
    int nLivros;
};
struct b{
    // Nome do autor
    // Identificador numérico do autor
    // Número de títulos no catálogo da livraria
    char titulo[100], isbn[20];
    int idA;
    float preco;
};
int atualizaFile(char *nomeF, char *nomeG, int id) {
    FILE *f, *g;
    int totA = -1, flag = 0, idMaisTit =-1,segundoMaisTit = -1, maisL =-1,totLivros =-1;
    autor c;
    livro l;
    char nomeA[100];
    int flagA = 0;
    f = fopen(nomeF,"rb+");
    if (f == NULL)
        return 0;
    fread(&totA,sizeof(int),1,f);
    for (int i = 0; i <totA;i++){
        fread(&c,sizeof(autor),1,f);
        if (c.nLivros >= maisL) {
            segundoMaisTit = maisL;
            maisL = c.nLivros;
            idMaisTit = c.idA;
        }if (c.idA == id) {
            strcpy(nomeA,c.nome);
            flagA = 1;
        }
    }
    if (maisL == segundoMaisTit) {
        flag = 1;
    }
    fread(&totLivros,sizeof(int),1,f);
    if (flag != 1) {
        for (int i = 0; i < totLivros;i++) {
            fread(&l,sizeof(livro),1,f);
            if (l.idA == idMaisTit) {
                l.preco += l.preco*0.1;
                fseek(f,-sizeof(livro),SEEK_CUR);
                fwrite(&l,sizeof(livro),1,f);
            }
        }
    }

    fseek(f,-totLivros*sizeof(livro),SEEK_CUR);
    g = fopen(nomeG,"w");
    if (g == NULL) {
        fclose(f);
        return 0;
    }
    if (flagA == 0) {
        fprintf(g,"Autor inexistente\n");
        fclose(f);
        fclose(g);
        return 1;
    }
    while (fread(&l,sizeof(livro),1,f) == 1) {
        if (l.idA == id) {
            fprintf(g,"%s - %s, %s\n",l.isbn,l.titulo,nomeA);
        }
    }
    fclose(f);
    fclose(g);
    return 1;

}
int atualizaFile2(char *nomeF, char *nomeG, int id) {
    FILE *f,*g;
    int totLivros, totA;
    autor *autores = NULL;
    livro *livros = NULL;
    char nomeA[100];
    int flagA = 0, flagEmpate = 0;
    int maisL = -1, segundoMaisL = -1, idMaisTit = -1;
    f = fopen(nomeF,"rb+");
    if (f == NULL) {
        return 0;
    }
    fread(&totA,sizeof(int),1,f);
    autores = malloc(sizeof(autor)*totA);
    if (autores == NULL) {
        printf("Erro na alocacao de memoria");
        fclose(f);
        return 0;
    }
    fread(autores,sizeof(autor),totA,f);
    fread(&totLivros,sizeof(int),1,f);
    livros = malloc(sizeof(livro)*totLivros);
    if (livros == NULL) {
        printf("Erro na alocacao de memoria");
        fclose(f);
        free(autores);
        return 0;
    }
    fread(livros,sizeof(livro),totLivros,f);
    for (int i = 0; i < totA; i++) {
        if (autores[i].nLivros >= maisL) {
            segundoMaisL = maisL;
            maisL = autores[i].nLivros;
            idMaisTit = autores[i].idA;
        }
        if (autores[i].idA == id) {
            flagA = 1;
            strcpy(nomeA,autores[i].nome);
        }
    }
    if (segundoMaisL == maisL) {
        flagEmpate = 1;
    }
    if (flagEmpate != 1) {
        for (int i = 0; i < totLivros;i++) {
            if (livros[i].idA == idMaisTit) {
                livros[i].preco += livros[i].preco * 0.1;
            }
        }
        fseek(f,-totLivros*sizeof(livro),SEEK_CUR);
        fwrite(livros,sizeof(livro),totLivros,f);
    }
    g = fopen(nomeG,"w");
    if (g == NULL) {
        fclose(f);
        free(autores);
        free(livros);
        return 0;
    }
    if (flagA == 0) {
        fprintf(g,"Autor inexistente\n");
        free(autores);
        free(livros);
        fclose(f);
        fclose(g);
        return 1;
    }
    for (int i = 0; i < totLivros; i++) {
        if (livros[i].idA == id) {
            fprintf(g," %s - %s, %s\n",livros[i].isbn,livros[i].titulo,nomeA);
        }
    }
    fclose(f);
    fclose(g);
    free(autores);
    free(livros);
    return 1;

}
int main(void)
{
    printf("Hello, World!\n");
    return 0;
}
