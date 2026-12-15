#include <stdio.h>
#include <string.h>

#include "pedidos.h"

void gestor_pedidos_inicializar(GestorPedidos *g) {
    memset(g, 0, sizeof(*g));
    g->proximo_id = 1;
}

int gestor_pedidos_adicionar(GestorPedidos *g, const char *origem, const char *destino,
                              double peso, double distancia_km, double valor_euros) {
    g->stats.recebidos++;

    if (g->total_na_lista >= MAX_PEDIDOS_GUARDADOS) {
        g->stats.descartados++;
        fprintf(stderr, "[central] aviso: ja existem %d pedidos por atribuir; descartado.\n",
                MAX_PEDIDOS_GUARDADOS);
        return -1;
    }

    Pedido *p = &g->lista[g->total_na_lista++];
    p->id = g->proximo_id++;
    strncpy(p->origem, origem, sizeof(p->origem) - 1);
    p->origem[sizeof(p->origem) - 1] = '\0';
    strncpy(p->destino, destino, sizeof(p->destino) - 1);
    p->destino[sizeof(p->destino) - 1] = '\0';
    p->peso = peso;
    p->distancia_km = distancia_km;
    p->valor_euros = valor_euros;
    p->instante_criacao = time(NULL);
    p->estado = ESTADO_POR_ATRIBUIR;

    return p->id;
}

void gestor_pedidos_imprimir_stats(const GestorPedidos *g) {
    printf("Estatisticas da central:\n");
    printf("  pedidos recebidos   : %d\n", g->stats.recebidos);
    printf("  pedidos atribuidos  : %d\n", g->stats.atribuidos);
    printf("  pedidos concluidos  : %d\n", g->stats.concluidos);
    printf("  pedidos expirados   : %d\n", g->stats.expirados);
    printf("  pedidos perdidos    : %d\n", g->stats.perdidos);
    printf("  pedidos descartados : %d\n", g->stats.descartados);
    printf("  valor total (euros) : %.2f\n", g->stats.valor_total_concluidos);
}
