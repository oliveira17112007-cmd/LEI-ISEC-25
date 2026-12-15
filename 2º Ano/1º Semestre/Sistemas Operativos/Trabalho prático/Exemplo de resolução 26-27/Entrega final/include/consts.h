#ifndef CONSTS_H
#define CONSTS_H

/* Constantes comuns a todos os programas */

#define TAM_TIPO_MSG        12   /* campo "tipo", dado pelo enunciado */
#define TAM_CORPO_PEDIDO    50   /* campo "corpo" da mensagem "pedido", dado pelo enunciado */
#define TAM_LOCAL           16   /* origem e destino: ate 15 carateres + '\0' */
#define TAM_USERNAME        32
#define TAM_NOME_PIPE       64
#define TAM_TEXTO          200
#define TAM_LINHA_CMD      256

#define PESO_MAX          1000   /* kg */

#define LIMITE_MAX_ESTAFETAS            20
#define LIMITE_MAX_PEDIDOS_POR_ATRIBUIR 30

/* Ha no maximo 50 pedidos ativos (30 por atribuir + 20 em curso). O resto guarda
 * os ja terminados, para responder "expirou" em vez de "nao existe". */
#define MAX_PEDIDOS        200

/* Valores por omissao */
#define OMISSAO_MAXESTAFETAS   10
#define OMISSAO_PRAZOACEITA    30
#define OMISSAO_INTMIN          2
#define OMISSAO_INTMAX         10
#define OMISSAO_BINDIR         "."

#define NOME_EXEC_TARIFADOR    "tarifador"

#define ESPERA_REGISTO          5   /* segundos que o estafeta espera pela central */

#endif
