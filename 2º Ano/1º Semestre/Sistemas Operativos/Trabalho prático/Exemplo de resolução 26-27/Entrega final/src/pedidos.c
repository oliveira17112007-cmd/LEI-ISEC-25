#include <string.h>

#include "pedidos.h"

int pedido_ativo(const Pedido *p) {
    return p->estado == ESTADO_POR_ATRIBUIR || p->estado == ESTADO_EM_CURSO;
}

int pedidos_por_atribuir(const GestorPedidos *g) {
    int n = 0;
    for (int i = 0; i < MAX_PEDIDOS; i++) {
        if (g->lista[i].estado == ESTADO_POR_ATRIBUIR) n++;
    }
    return n;
}

Pedido *pedidos_procurar(GestorPedidos *g, int id) {
    for (int i = 0; i < MAX_PEDIDOS; i++) {
        if (g->lista[i].estado != ESTADO_VAZIO && g->lista[i].id == id) return &g->lista[i];
    }
    return NULL;
}

Pedido *pedidos_adicionar(GestorPedidos *g, int id, const char *origem, const char *destino,
                          double peso, double valor, int prazo) {
    /* Se um gerador foi relancado, os ids repetem-se: esquece o pedido antigo. */
    Pedido *antigo = pedidos_procurar(g, id);
    if (antigo != NULL) antigo->estado = ESTADO_VAZIO;

    do {
        g->ultimo = (g->ultimo + 1) % MAX_PEDIDOS;
    } while (pedido_ativo(&g->lista[g->ultimo]));

    Pedido *p = &g->lista[g->ultimo];
    p->id = id;
    strcpy(p->origem, origem);
    strcpy(p->destino, destino);
    p->peso = peso;
    p->valor = valor;
    p->estado = ESTADO_POR_ATRIBUIR;
    p->fim = time(NULL) + prazo;
    return p;
}
