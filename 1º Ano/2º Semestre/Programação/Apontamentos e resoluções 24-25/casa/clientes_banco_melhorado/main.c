#include <stdio.h>
#include <string.h>
#define MAX 3
typedef struct dados {
    char nome [100];
    char nconta [15];
    int montante;
}cliente;
cliente inicializaEstrutura () {
    cliente a;
    printf("Digite o nome do cliente: \n");
    scanf(" %99[^\n]",a.nome);
    printf("Digite o numero de conta: \n");
    scanf(" %14s",a.nconta);
    printf("Digite o montante do cliente\n");
    scanf("%d",&a.montante);
    return a;
}
void mostra_info (cliente y) {
    printf("Nome : %s \n",y.nome);
    printf("Numero de conta: %s \n",y.nconta);
    printf("Montante: %d \n",y.montante);
}
void mostraTodos ( cliente tab[], int n) {
    for (int i = 0; i < n; i++) {
        mostra_info(tab[i]);
    }
}
int adicionaCliente( cliente tab[], int *n) {
    if (*n >= MAX) {
        printf("Tabela completa\n");
        return 0;
    }
    tab[*n] = inicializaEstrutura();
    (*n)++;
    return 1;
}
int eliminaCliente ( cliente tab [], int *n) {
    char st[15];
    int i;
    printf("Indique o numero de conta do cliente a elimiar:\n");
    scanf("%14s", st);
    for (i = 0; i < *n && strcmp(st,tab[i].nconta) != 0; i++)
        ;
    if (i == *n) {
        printf("Cliente nao existe!\n");
        return 0;
    }
    tab[i] = tab[*n-1];
    (*n)--;
    return 1;
}
void ordenaMontante(cliente tab[], int n) {
    int i, j;
    if (n == 0) {
        printf("Sem clientes\n");
        return;
    }
    for ( i = 0; i < n-1;i++) {
      int indice_maior = i;
        for( j = i+1; j < n; j++) {
            if(tab[indice_maior].montante < tab[j].montante) {
                indice_maior = j;
            }
        }
            if(indice_maior != i) {
                cliente temp = tab[i];
                tab[i] = tab[indice_maior];
                tab[indice_maior] = temp;
            }
    }
}
void procuraMaisRico (cliente tab[], int n) {
    int i, index = 0;
    if (n == 0) {
        printf("Sem clientes\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        if (tab[i].montante >tab[index].montante) {
            index = i;
        }
    }
    printf("Cliente com maior saldo: \n");
    mostra_info(tab[index]);

}
void atualizaMontante (cliente tab[], int n) {
    char st[100];
    int i, novo_montante;
    printf("Indique o nome do cliente a atualizar:\n");
    scanf(" %99[^\n]",st);
    for ( i = 0; i < n && strcmp(st,tab[i].nome )!= 0; i++)
        ;
    if (i == n) {
        printf("Cliente nao encontrado!\n");
        return;
    }
    printf("Indique o novo montante:\n");
    scanf("%d", &novo_montante);
    tab[i].montante = novo_montante;
}
void procuraClienteNome(cliente tab[], int n) {
    int i;
    char st[100];
    printf("Indique o nome do cliente\n");
    scanf(" %99[^\n]",st);
    for (i = 0; i < n && strcmp(st,tab[i].nome) !=0 ; i++)
        ;
    if (i == n) {
        printf("Cliente nao encontrado!\n");
        return;
    }
    mostra_info(tab[i]);
}
float mediaMontantes( cliente tab [], int n) {
    int i, soma = 0;
    float media = 0;
    if (n == 0) {
        printf("nao existem clientes! \n");
        return 0;
    }
    for (i = 0; i < n; i++) {
        soma += tab[i].montante;
    }
    media = (float)soma/n;
    return media;
}
void mostraClientesAcimaValor( cliente tab[], int n) {
    int i, valor;
    printf("Indique o valor:\n");
    scanf("%d",&valor);
    for ( i = 0; i < n; i++) {
        if(tab[i].montante > valor) {
            mostra_info(tab[i]);
        }
    }
}
int main(void) {
    cliente banco [MAX];
    int total = 0;
    adicionaCliente(banco, &total);
    adicionaCliente(banco, &total);
    adicionaCliente(banco, &total);
    adicionaCliente(banco, &total);
    mostraTodos( banco,total);
    eliminaCliente(banco, &total);
    mostraTodos( banco, total);
    ordenaMontante(banco, total);
    mostraTodos(banco,total);
    return 0;
}
