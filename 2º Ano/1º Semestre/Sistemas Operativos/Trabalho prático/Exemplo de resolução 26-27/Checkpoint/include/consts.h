#ifndef CONSTS_H
#define CONSTS_H

/* Constantes comuns a todos os programas */

#define TAM_TIPO_MSG        12   /* campo "tipo", dado pelo enunciado */
#define TAM_CORPO_PEDIDO    50   /* campo "corpo" da mensagem "pedido", dado pelo enunciado */
#define TAM_LOCAL           16   /* origem->destino: até 15 carateres + '\0' */
#define TAM_USERNAME        32
#define TAM_NOME_PIPE       64
#define TAM_LINHA_CMD      256

#define LIMITE_MAX_ESTAFETAS            20
#define LIMITE_MAX_PEDIDOS_POR_ATRIBUIR 30

/* Valores por omissão */
#define OMISSAO_MAXESTAFETAS   10
#define OMISSAO_PRAZOACEITA    30
#define OMISSAO_INTMIN          2
#define OMISSAO_INTMAX         10
#define OMISSAO_BINDIR         "."

#define NOME_EXEC_TARIFADOR    "tarifador"

#endif
