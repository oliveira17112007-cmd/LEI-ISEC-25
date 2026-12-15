#ifndef MENSAGENS_H
#define MENSAGENS_H

#include "consts.h"


#define MSG_TIPO_PEDIDO        "pedido"
#define MSG_TIPO_REGISTOEST    "RegistoEst"
#define MSG_TIPO_AVISOPED      "AvisoPed"
#define MSG_TIPO_CANCELAPED    "CancelaPed"
#define MSG_TIPO_ACEITA        "Aceita"
#define MSG_TIPO_RESPACEITA    "RespAceita"
#define MSG_TIPO_ENTREGUE      "Entregue"
#define MSG_TIPO_PEDESTADO     "PedEstado"
#define MSG_TIPO_RESPESTADO    "RespEstado"
#define MSG_TIPO_PEDGANHOS     "PedGanhos"
#define MSG_TIPO_RESPGANHOS    "RespGanhos"
#define MSG_TIPO_SAI           "Sai"
#define MSG_TIPO_ENCERRA       "Encerra"

typedef struct {
    char tipo[TAM_TIPO_MSG];
    char corpo[TAM_CORPO_PEDIDO];
} MsgPedido;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    char username[TAM_USERNAME];
    char pipe_central_para_estafeta[TAM_NOME_PIPE];
    char pipe_estafeta_para_central[TAM_NOME_PIPE];
} MsgRegistoEstafeta;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    int  id;
    char origem[TAM_LOCAL];
    char destino[TAM_LOCAL];
    double peso;
    double valor_euros;
    int  segundos_restantes;
} MsgAvisoPedido;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    int  id;
} MsgCancelaPedido;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    char username[TAM_USERNAME];
    int  id;
} MsgAceita;

typedef enum {
    ACEITA_OK = 0,
    ACEITA_JA_ATRIBUIDO,
    ACEITA_EXPIRADO,
    ACEITA_INEXISTENTE
} ResultadoAceitacao;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    int  id;
    ResultadoAceitacao resultado;
} MsgRespostaAceita;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    char username[TAM_USERNAME];
} MsgEntregue;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    char username[TAM_USERNAME];
} MsgPedidoEstado;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    int  ocupado;
    int  id_entrega_atual;
    char origem[TAM_LOCAL];
    char destino[TAM_LOCAL];
    double valor_euros;
} MsgRespostaEstado;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    char username[TAM_USERNAME];
} MsgPedidoGanhos;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    int  entregas_concluidas;
    double total_euros;
} MsgRespostaGanhos;

typedef struct {
    char tipo[TAM_TIPO_MSG];
    char username[TAM_USERNAME];
} MsgSai;

typedef struct {
    char tipo[TAM_TIPO_MSG];
} MsgEncerra;

#endif
