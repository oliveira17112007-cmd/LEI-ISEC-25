#include <stdio.h>
#include <stdlib.h>

typedef struct {int mes, ano;} data;
typedef struct emCurso no, *pno;
struct emCurso{
    int id;
    data inicio;
    pno prox;
};
struct completo{
    int id;
    data final;
    int duracao;  //duração em meses
};
struct gestor{
    int idG;
    pno lista;
    struct completo *v;
    int total;
};
void mostraGestores (struct gestor *tab, int tam) {
    pno aux;
    int contadorNos = 0;
    for (int i = 0; i < tam; i++) {
        aux = tab[i].lista;
        contadorNos  = 0;
        while (aux != NULL) {
            contadorNos++;
            aux = aux->prox;
        }
        if (contadorNos > tab[i].total) {
            printf("%d\n",tab[i].idG);
        }
    }
}
int finaliza (struct gestor *a, int tam, int id, data atual) {
    pno atual1, ant;
    for (int i = 0; i < tam; i++) {
        atual1 = a[i].lista;
        ant = NULL;
        while (atual1 != NULL && atual1 ->id != id) {
            ant = atual1;
            atual1 = atual1->prox;
        }
        if (atual1 != NULL && atual1->id == id) {
                if (ant == NULL) {
                  a[i].lista = atual1->prox;
                }else {
                   ant->prox = atual1->prox;
                }
          struct completo *aux = realloc(a[i].v,(a[i].total+1)*sizeof(struct completo));
            if (aux == NULL) {
                return -1;
            }
           a[i].v = aux;
            a[i].v[a[i].total].id = id;
            a[i].v[a[i].total].final.ano = atual.ano;
            a[i].v[a[i].total].final.mes = atual.mes;
            a[i].v[a[i].total].duracao = (atual.ano-atual1->inicio.ano) * 12 +
                (atual.mes - atual1->inicio.mes);
            (a[i].total++);
            free(atual1);
            for (int j = a[i].total-1; j > 0 && a[i].v[j].id < a[i].v[j - 1].id ;j--) {
               struct completo temp = a[i].v[j];
                a[i].v[j] = a[i].v[j-1];
                a[i].v[j-1] = temp;

            }
            return 1;
        }
        
    }
    return 0;

}
typedef struct a autor;
struct a{
    char nome[100];
    int idA;
    int nLivros;
};
int atualizaFile (char *nomeF, char *nomeG) {
    FILE *f,*g;
    autor *autores = NULL;
    int totA, idAutor;
    float preco,media;
    float *precoTot = NULL;

    f = fopen(nomeF,"rb+");
    if (f == NULL) {
        return 0;
    }
    fread(totA,sizeof(int),1,f);
    autores = malloc(sizeof(autor)*totA);
    if (autores == NULL) {
        printf("Erro na alocacao de memoria\n");
        fclose(f);
        return 0;
    }
    precoTot = malloc(sizeof(float)*totA);
    if (precoTot == NULL) {
        printf("Erro na alocacao de memoria\n");
        fclose(f);
        free(autores);
        return 0;
    }
    fread(autores,sizeof(autor),totA,f);
    g = fopen(nomeG,"r");
    if (g == NULL) {
        fclose(f);
        free(autores);
        free(precoTot);
        return 0;
    }
    while (fscanf(g," %*[^#] # %d # %f",&idAutor,&preco) == 2) {
        for(int i  = 0; i < totA;i++) {
            if (autores[i].idA == idAutor) {
                autores[i].nLivros++;
                precoTot[i] += preco;
            }
        }
    }
    fseek(f,-totA*sizeof(autor),SEEK_CUR);
    fwrite(autores,sizeof(autor),totA,f);
    for (int i = 0; i < totA; i++) {
        if (autores[i].nLivros != 0) {
            media = precoTot[i]/autores[i].nLivros;
            printf("O preco medio do autor %s e %f\n",autores[i].nome,media);
        }else {
            printf("O autor %s nao vendeu nenhum livro\n",autores[i].nome);
        }
    }
    fclose(f);
    fclose(g);
    free(autores);
    free(precoTot);
    return 1;
}
int main(void) {
    printf("Hello, World!\n");
    return 0;
}
