#include <stdio.h>

// Versão A
// Recebe nome de ficheiro de texto com notas de alunos
// Apresenta na consola o número de alunos e número de provas
void printDadosA(char *nomeF){
    FILE *f;
    int a, b;

    f = fopen(nomeF, "r");
    if(f == NULL){ printf("Erro no acesso ao ficheiro\n"); return;}

    while(fgetc(f) != ':')  // Procurar o caracter relevante -> ':'
        ;
    fscanf(f, "%d", &a);    // A seguir está um inteiro

    while(fgetc(f) != ':')  // Voltar a procurar o caracter relevante -> ':'
        ;
    fscanf(f, "%d", &b);    // A seguir está o outro inteiro

    fclose(f);
    printf("Versao A: Alunos: %d\tProvas: %d\n", a, b);
}

// Versão B
// Recebe nome de ficheiro de texto com notas de alunos
// Apresenta na consola o número de alunos e número de provas
void printDadosB(char *nomeF){
    FILE *f;
    int a, b,c[6],d[6];
    float nota = 0;
    f = fopen(nomeF, "r");
    if(f == NULL){
        printf("Erro no acesso ao ficheiro\n"); return;
    }

    fscanf(f, " %*[^:] : %d", &a); // %* ler ate : e deita fora, n guarda
    fscanf(f, " %*[^:] : %d", &b);

    fscanf(f, " %*[^:] :");
    for (int i = 0; i < b; i++) {
        fscanf(f,"%d",&c[i]);
    }
    fscanf(f, " %*[^:] :");
    for (int i = 0; i < b; i++) {
        fscanf(f,"%d",&d[i]);
    }
    for (int i = 0; i < b; i++) {
        nota += d[i]*c[i]/100.0;
    }

    fclose(f);
    printf("Versao B: Alunos: %d\tProvas: %d\n", a, b);
    for (int i = 0; i < b; i++) {
        printf("%d ",c[i]);
    }
    printf("\nnota: %.2f",nota);
}

// Versão C
// Recebe nome de ficheiro de texto com notas de alunos
// Apresenta na consola o número de alunos e número de provas
void printDadosC(char *nomeF){
    FILE *f;
    int a, b;

    f = fopen(nomeF, "r");
    if(f == NULL){
        printf("Erro no acesso ao ficheiro\n"); return;
    }

    fscanf(f, " Numero de alunos: %d", &a);
    fscanf(f, " Numero de provas: %d", &b);

    fclose(f);
    printf("Versao C: Alunos: %d\tProvas: %d\n", a, b);
}

// Recebe nome de ficheiro de texto com notas de alunos
// Apresenta na consola as notas finais de cada aluno
void calculaNotasFinais(char *nomeF){
    FILE *f;

    f = fopen(nomeF, "r");
    if(f == NULL){
        printf("Erro no acesso ao ficheiro\n"); return;
    }


    fclose(f);
}
void printFile(char *nome) {
    FILE *f;
    char c;
    f = fopen(nome,"r");
    if (f == NULL) {
        printf("Erro no acesso ao ficheiro\n"); return;
    }
    while ( (c =fgetc(f)) != EOF){
        putchar(c);
    }
    fclose(f);
}
void  printFileNum(char *nome) {
    FILE *f;
    char c;
    int linha = 1;
    f = fopen(nome,"r");
    if (f == NULL) {
        printf("Erro no acesso ao ficheiro\n"); return;
    }
    printf("%d \t",linha);
    linha++;
    while ( (c =fgetc(f)) != EOF){
        putchar(c);
        if ( c == '\n' ) {
            printf("%d \t",linha);
            linha++;
        }
    }
    fclose(f);
}
printFileLinha (char *nome, int nlinha) {
    FILE *f;
    char c;
    int linha = 1;
    f = fopen(nome,"r");
    if (f == NULL) {
        printf("Erro no acesso ao ficheiro\n"); return;
    }
    printf("%d",nlinha);
    while ( (c =fgetc(f)) != EOF){
            if (nlinha == linha) {
                putchar(c);
            }
            if (c == '\n') {
                linha++;
            }
    }
    fclose(f);
}
int main(){

    // 3 versões para mostrar o número de alunos e de provas
    //printDadosA("notas_ex9.txt");
    printDadosB("notas_ex9.txt");
    //printDadosC("notas_ex9.txt");
    //printFile("CMakeCache.txt");
    //printf("\n");
    //printFileNum("CMakeCache.txt");
    //printf("\n");
   // printFileLinha("CMakeCache.txt",45);
    //calculaNotasFinais("notas_ex9.txt");


    return 0;
}