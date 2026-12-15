#ifndef PEDIDOS_H
#define PEDIDOS_H

#include <time.h>
#include "consts.h"


typedef enum {
    ESTADO_POR_ATRIBUIR = 0,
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
    double distancia_km;
    double valor_euros;
    time_t instante_criacao;
    EstadoPedido estado;
} Pedido;

typedef struct {
    int recebidos;
    int atribuidos;
    int concluidos;
    int expirados;
    int perdidos;
    int descartados;
    double valor_total_concluidos;
} Estatisticas;

#define MAX_PEDIDOS_GUARDADOS LIMITE_MAX_PEDIDOS_POR_ATRIBUIR

typedef struct {
    Pedido lista[MAX_PEDIDOS_GUARDADOS];
    int total_na_lista;
    int proximo_id;
    Estatisticas stats;
} GestorPedidos;

void gestor_pedidos_inicializar(GestorPedidos *g);

int gestor_pedidos_adicionar(GestorPedidos *g, const char *origem, const char *destino,
                              double peso, double distancia_km, double valor_euros);

void gestor_pedidos_imprimir_stats(const GestorPedidos *g);

#endif
