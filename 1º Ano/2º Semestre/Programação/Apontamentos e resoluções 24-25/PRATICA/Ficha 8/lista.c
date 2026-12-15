#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct pessoa no, *pno;

struct pessoa{
    char nome[100];
    int id;
    float peso, altura, imc;
    pno prox;
};


// Função auxiliar para obter dados do utilizador e prencher um novo nó a inserir na lista
// Recebe endereço do nó a preencher
void getDados(pno p ,pno lista ){
    pno aux = lista;
    printf("Nome: ");
    scanf(" %[^\n]", p->nome);
    printf("ID: ");
    scanf("%d", &(p->id));
    while (aux != NULL ) {
        if (p->id == aux ->id) {
            printf("ID diferente: ");
            scanf("%d", &(p->id));
            aux = lista;
        }else {
        aux = aux ->prox;
        }
    }
    printf("Peso (Kg) e Altura (Metros): ");
    scanf("%f %f", &(p->peso), &(p->altura));
    p->imc = p->peso / (p->altura * p->altura);
    p->prox = NULL;
}

// Função para adicionar um novo nó à lista
// Recebe ponteiro de lista e devolve ponteiro de lista depois da inserção
// Esta função não está de acordo com o pedido no enunciado (2b) e tem que ser corrigida em 2 pontos:
// 1. Insere o novo nó no início da liste e não no final
// 2. Não valida se o ID é único. Esta validação poderá ser feita diretamente na função GetDados(), mas,
// para isso, terá que receber o ponteiro de lista como parâmetro adicional
pno addLista(pno lista){
    pno novo, aux = lista;

    novo = malloc(sizeof(no));
    if(novo == NULL)
        return lista;
    getDados(novo,lista);
    novo->prox = NULL;
    if (lista == NULL) {
        return novo;
    }
    while (aux ->prox != NULL) {
        aux = aux ->prox;
    }
    aux ->prox = novo;
    return lista;
}

// Função que mostra o conteúdo da lista
// Recebe ponteiro de lista como parâmetro
void mostraLista(pno lista){
    while (lista != NULL){
        printf("%d - %s\n", lista->id, lista->nome);
        printf("P: %.1f\tA: %.1f\tIMC: %.2f\n\n", lista->peso, lista->altura, lista->imc);
        lista = lista->prox;
    }
}

// Função para atualizar o peso de uma das pessoas
// Recebe ponteiro de lista, id da pessoa a atualizar e novo peso
// Deve tambem ser atualizado o imc
void atualizaPeso(pno lista, int id, float novoPeso){
    while (lista != NULL && lista ->id != id) {
        lista = lista ->prox;
    }
    if (lista != NULL) {
        lista ->peso = novoPeso;
        lista ->imc = lista ->peso / (lista->altura * lista->altura);
    }
    else {
        printf("ID nao encontrado");
    }

}

// Função para eliminar uma pessoa da lista
// Recebe ponteiro de lista e id da pessoa a eliminar
// Devolve ponteiro de lista depois da eliminação
pno elimina(pno lista, int id){
    pno anterior = NULL, atual = lista;
    while (atual != NULL && atual ->id != id) {
        anterior = atual;
        atual = atual ->prox;
    }
    if (atual == NULL) {
        printf("ID nao encontrado");
        return lista;
    }
    if (anterior == NULL) {
        lista = lista ->prox;
    }
    else {
        anterior ->prox = atual -> prox;
    }
    free(atual);
    return lista;
}
void eliminaListaCompleta( pno lista) {
    pno aux;
    while (lista != NULL) {
        aux =lista;
        lista = lista->prox;
        free(aux);
    }
}
pno eliminaIMCsSuperior (pno lista, float imc) {
    pno anterior = NULL, atual = lista;
    while (atual != NULL) {
        if (atual->imc > imc) {
            pno aux = atual;
            if (anterior == NULL) {
                lista = atual -> prox;
                atual = lista;
            }else{
                anterior -> prox = atual ->prox;
                atual = atual->prox;
            }
            free (aux);

        }
        else {
            anterior = atual;
            atual = atual ->prox;
        }
    }
        return lista;
}
int main(){
    pno lista = NULL;   // Criação do ponteiro de lista
    int i;

    for(i=0; i<2; i++)
        lista = addLista(lista);
    mostraLista(lista);

    //atualizaPeso(lista, 123, 78.5);
    //mostraLista(lista);

    //lista = elimina(lista, 456);
    //mostraLista(lista);
    lista = eliminaIMCsSuperior(lista, 18.6);
    mostraLista(lista);

    // Falta libertar a lista antes de terminar o programa

    return 0;
}
