#ifndef TARIFADOR_H
#define TARIFADOR_H

#include <sys/types.h>


typedef struct {
    pid_t pid;
    int   fd_para_ele;  /* central escreve -> stdin do tarifador */
    int   fd_dele;      /* central le <- stdout do tarifador */
} Tarifador;

int tarifador_iniciar(Tarifador *t, const char *bindir);

int tarifador_consultar(Tarifador *t, const char *origem, const char *destino,
                         double peso, double *distancia_km, double *valor_euros);

void tarifador_terminar(Tarifador *t);

#endif
