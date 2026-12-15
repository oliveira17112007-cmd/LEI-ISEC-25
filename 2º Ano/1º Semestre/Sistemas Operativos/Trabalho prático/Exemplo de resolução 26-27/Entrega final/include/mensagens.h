#ifndef MENSAGENS_H
#define MENSAGENS_H

#include "consts.h"

/* Todas as mensagens comecam pelo campo "tipo", que diz o que ler a seguir.
 * Sao todas menores que PIPE_BUF: cada write() e atomico. */

/* ---- Para o named pipe da central ---- */
#define MSG_PEDIDO      "pedido"
#define MSG_REGISTO     "RegistoEst"

typedef struct {
    char tipo[TAM_TIPO_MSG];
    char corpo[TAM_CORPO_PEDIDO]; /* <id> <origem> <destino> <peso> */
} MsgPedido;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    char username[TAM_USERNAME];
    char pipe_para_estafeta[TAM_NOME_PIPE];
    char pipe_para_central[TAM_NOME_PIPE];
} MsgRegisto;

/* ---- Estafeta -> central, no pipe do estafeta ---- */
#define MSG_ACEITA      "Aceita"
#define MSG_ENTREGUE    "Entregue"
#define MSG_ESTADO      "Estado"
#define MSG_GANHOS      "Ganhos"
#define MSG_SAI         "Sai"

typedef struct {
    char tipo[TAM_TIPO_MSG];
    int id;
} MsgAceita;

/* Entregue, Estado, Ganhos e Sai: basta o tipo */
typedef struct {
    char tipo[TAM_TIPO_MSG];
} MsgSimples;

/* ---- Central -> estafeta, no pipe do estafeta ---- */
#define MSG_AVISO       "AvisoPed"
#define MSG_REG_OK      "RegistoOk"
#define MSG_REG_ERRO    "RegistoErro"
#define MSG_RESPOSTA    "Resposta"
#define MSG_ENCERRA     "Encerra"

typedef struct {
    char tipo[TAM_TIPO_MSG];
    int id;
    char origem[TAM_LOCAL];
    char destino[TAM_LOCAL];
    double peso;
    double valor;
    int segundos;
} MsgAviso;

/* RegistoOk, RegistoErro, Resposta e Encerra: um texto para mostrar */
typedef struct {
    char tipo[TAM_TIPO_MSG];
    char texto[TAM_TEXTO];
} MsgTexto;

#endif
