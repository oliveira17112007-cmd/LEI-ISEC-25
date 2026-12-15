// Programação 2024/25
// Aula Prática 1

#include <stdio.h>

// Recebe: Tabela de inteiros a com tamanho tam
// Mostra na consola os valores armazenados na tabela
void mostraTab(int a[], int tam){
    int i;

    for(i=0; i<tam; i++)
        printf("%d\t", a[i]);
    putchar('\n');
}

// Exercicio 1
// Recebe: Tabela de inteiros a com tamanho tam
// Devolve maior valor armazenado na tabela
int maior(int a[], int tam){
    int i, m = a[0];
    for(i=1; i<tam; i++)
        if(a[i] > m)
            m = a[i];
    return m;
}

// Exercicio 2
// Recebe: Tabela de inteiros a com tamanho tam
// Devolve posição do maior valor armazenado na tabela
int posMaior(int a[], int tam){
      int i, maior = a[0], pmax = 0;
      for (i = 1; i < tam;i++) {
          if (a[i] > maior) {
              maior = a[i];
              pmax = i;
          }
      }
    return pmax;
}

// Exercicio 3
// Recebe: Tabela de inteiros a com tamanho tam
// Devolve número de ocorrências do maior valor na tabela
int contaMaior(int a[], int tam){
        int i, contador = 1, maior = a[0];
        for (i = 1; i < tam;i++) {
          if (a[i] > maior) {
              maior = a[i];
              contador = 1;
          } else
              if (a[i] == maior)
              contador++;
      }

    return contador;
}


// Exercicio 4
// Recebe: Tabela de inteiros a com tamanho tam
// Devolve o elemento mais comum da tabela
int maisComum(int a[], int tam){
    int i, j, contador, num, max_vezes = 0;
    for (j = 0; j < tam; j++) {
        contador = 0;
        for (i = 0; i < tam;i++) {
            if (a[i] == a[j]) {
                contador++;
            }
            if (contador > max_vezes) {
                max_vezes = contador;
                num = a[j];
            }else
                if (contador == max_vezes && a[j] > num)
                    num = a[j];
        }
    }
    return num;
}
// Exercicio 5
// Recebe: Tabela de inteiros a com tamanho tam
// Inverte a Tabela
 void InverteArray(int a[], int tam) {
    for (int i = tam-1; i >= 0; i--) {
        printf("%d\t", a[i]);
    }
    putchar('\n');
}
// Exercicio 6
// Deslocar 1 posicao para a direita, o ultimo passa a primeiro
void DeslocaArray(int a[], int tam) {
    int j, primeiro = a[tam-1];
    for (j = tam-1; j > 0; j--)
        a[j] = a[j-1];
    a[0] = primeiro;
}
//Exercicos complementares
//Exercicio 7
void unicos (int v[], int tam) {
    int i,j,unico;
    for (i = 0;i < tam; i++) {
        unico = 1;
        for (j = 0; j< tam; j++) {
            if (v[i] == v[j] && i!= j)
                unico = 0;
        }
        if (unico == 1)
            printf("%d ", v[i]);
    }
}
//Exercicio 8
void calculaSoma(int v[], int tam, int valor) {
    int i,j,x;
    for (i = 0; i < tam-2; i++) {
        for (j = i+1; j < tam-1;j++) {
            for (x = j+1; x < tam; x++) {
                if (v[i] + v[j]+ v[x] == valor)
                    printf("%d %d %d\t",v[i],v[j],v[x]);
            }
        }
    }
}
//Exercicio 9
//i)
 int pesquisaLinear(int v[],int tam,int valor) {
    int i;
    for (i = 0; i < tam; i++) {
        if (v[i] == valor)
            return 1;
    }
    return 0;
}
// ii)
int pesquisaBinaria(int v[], int tam, int valor) {
    int inicio = 0;
    int fim = tam-1;
    int meio;
    while(inicio <= fim) {
        meio = (inicio+fim)/2;
        if (v[meio] == valor)
            return 1;
        if (v[meio] < valor) {
            inicio = meio+1;
        }else if (v[meio] > valor)
            fim = meio-1;
    }
    return 0;
}
int main(){

    int tab1[8] = {3, 6, 8, 8, 10, 1, 4, 2};
    int tab2[6] = {5, 5, 5, 9, 1, 9};
    int tab3[5] = {1,2,4,9,15};

    printf("Tabela 1:\n");
    mostraTab(tab1, 8);
    printf("Maior: %d\n", maior(tab1, 8));
    printf("Pos Maior: %d\n", posMaior(tab1, 8));
    printf("Conta Maior: %d\n", contaMaior(tab1, 8));
    printf("Mais comum: %d\n\n", maisComum(tab1, 8));
    printf("Tabela 1 invertida:\n");
    InverteArray(tab1,8);
    printf("Tabela 1 deslocada:\n");
    DeslocaArray(tab1,8);
    mostraTab(tab1, 8);

    printf("Tabela 2:\n");
    mostraTab(tab2, 6);
    printf("Maior: %d\n", maior(tab2, 6));
    printf("Pos Maior: %d\n", posMaior(tab2, 6));
    printf("Conta Maior: %d\n", contaMaior(tab2, 6));
    printf("Mais comum: %d\n\n", maisComum(tab2, 6));
    printf("Tabela 2 invertida:\n");
    InverteArray(tab1,6);
    printf("Tabela 2 deslocada:\n");
    DeslocaArray(tab2,6);
    mostraTab(tab2, 6);
    printf("\n");
    printf("valores unicos:\n");
    unicos(tab1,8);
    printf("\n");
    printf("Grupos de 3:\n");
    calculaSoma(tab1,8,17);
    printf("\n");
    if (pesquisaLinear(tab3,5,15) == 1)
        printf("valor encontrado");
    else
        printf("valor nao encontrado");
    printf("\n");
    if (pesquisaBinaria(tab3,5,15) == 1)
        printf("valor encontrado");
    else
        printf("valor nao encontrado");
    return 0;
}
