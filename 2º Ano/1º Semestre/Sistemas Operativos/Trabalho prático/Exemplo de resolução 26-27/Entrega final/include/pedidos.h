#ifndef PEDIDOS_H
#define PEDIDOS_H

#include <time.h>
#include "consts.h"

typedef enum {
    ESTADO_VAZIO, /* posicao da lista sem pedido */
    ESTADO_POR_ATRIBUIR,
    ESTADO_EM_CURSO,
    ESTADO_CONCLUIDO,
    ESTADO_EXPIRADO,
    ESTADO_PERDIDO
} EstadoPedido;

typedef struct {
    int id;
    char origem[TAM_LOCAL];
    char destino[TAM_LOCAL];
    double peso;
    double valor;
    EstadoPedido estado;
    time_t fim;   /* instante em que expira, se estiver por atribuir */
    int restante; /* segundos que faltavam quando foi aceite */
} Pedido;

typedef struct {
    int recebidos;
    int atribuidos;
    int concluidos;
    int expirados;
    int perdidos;
    double valor_total;
} Estatisticas;

typedef struct {
    Pedido lista[MAX_PEDIDOS];
    int ultimo;     /* ultima posicao usada na lista */
    int ultimo_id;  /* ids dos pedidos criados na consola */
    Estatisticas stats;
} GestorPedidos;

/* Devolve 1 se o pedido estiver por atribuir ou em curso. */
int pedido_ativo(const Pedido *p);

int pedidos_por_atribuir(const GestorPedidos *g);

/* Devolve NULL se nao existir. */
Pedido *pedidos_procurar(GestorPedidos *g, int id);

/* Usa a posicao seguinte da lista que nao tenha um pedido ativo. */
Pedido *pedidos_adicionar(GestorPedidos *g, int id, const char *origem, const char *destino,
                          double peso, double valor, int prazo);

#endif
