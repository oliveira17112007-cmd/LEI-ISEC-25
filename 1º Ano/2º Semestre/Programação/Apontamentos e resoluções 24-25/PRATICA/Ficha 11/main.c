#include <stdio.h>
#include <stdlib.h>

void printFile(char *nf) {
    FILE *f;
    int x;
    f = fopen(nf,"rb");
    if (f == NULL)
        printf("Erro no acessoa ao ficheiro");
    while(fread(&x,sizeof(int),1,f) == 1) {
        printf("%d\n",x);
    }
    fclose(f);
}
void calcula(char *nf, int *soma, float *media) {
    FILE *f;
    int x,contador = 0;
    f = fopen(nf,"rb");
    if (f == NULL)
        printf("Erro no acesso ao ficheiro\n");
    while(fread(&x,sizeof(int),1,f) == 1) {
      (*soma)+= x;
      contador++;
    }
    (*media) = (float)*soma/contador;
    fclose(f);
}
int crescente (char *nf) {
    FILE *f;
    int x,maior;
    f = fopen(nf,"rb");
    if (f == NULL)
        printf("Erro no acesso ao ficheiro\n");
    maior = fread(&x,sizeof(int),1,f);
    while(fread(&x,sizeof(int),1,f) == 1) {
        if (maior > x) {
            return 0;
        }
    }
    return 1;
}
int* criaVetor (char *nf,int *tam) {
    FILE *f;
    int *p = NULL;
    int x,maior;
    f = fopen(nf,"rb");
    if (f == NULL)
        printf("Erro no acesso ao ficheiro\n");
    while(fread(&x,sizeof(int),1,f) == 1) {
        if (x % 2 == 0) {
          p = realloc(p,sizeof(int)*(*tam+1));
            if (p == NULL)
                printf("Erro na alocacao\n");
          p[*tam] = x;
          (*tam)++;
        }
    }
    fclose(f);
    return p;
}
int main(void) {
    int soma;
    float media;
    int *p;
    int tam = 0;
    printFile("valoresEX2.bin");

    calcula("valoresEX2.bin",&soma,&media);
    printf("soma: %d  media:%.2f\n",soma,media);

    printf("Res: %d\n",crescente("valoresEx2.bin"));

    p = criaVetor("valoresEX2.bin",&tam);
    for (int i = 0; i < tam; i++) {
        printf("%d ",p[i]);
    }
    free(p);
    return 0;
}
