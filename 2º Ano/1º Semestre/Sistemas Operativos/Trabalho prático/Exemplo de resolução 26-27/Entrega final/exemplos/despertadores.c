/* Varios temporizadores em paralelo com uma so thread e sem espera ativa.
 *
 *   gcc -Wall -Wextra -pthread -o despertadores despertadores.c
 *   ./despertadores        e escrever, por exemplo:  cha 10   ovo 3
 *
 * A thread dorme ate ao despertador MAIS PROXIMO. Se entretanto for criado um
 * que toca antes, o signal acorda-a para voltar a fazer as contas.
 *
 * Experimenta: tira o pthread_cond_signal, escreve "cha 10" e logo "ovo 3".
 * O que acontece ao ovo, e porque?
 */
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define MAX 10

typedef struct { char nome[20]; time_t toca_em; int ativo; } Despertador;

static Despertador lista[MAX];
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t mudou = PTHREAD_COND_INITIALIZER;
static int terminar = 0;

/* O mesmo relogio que o pthread_cond_timedwait usa por omissao. */
static time_t agora(void) {
    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts);
    return ts.tv_sec;
}

/* So pode ser chamada com o mutex fechado. Devolve -1 se nao houver nenhum. */
static int mais_proximo(void) {
    int m = -1;
    for (int i = 0; i < MAX; i++)
        if (lista[i].ativo && (m < 0 || lista[i].toca_em < lista[m].toca_em)) m = i;
    return m;
}

static void *vigia(void *arg) {
    (void) arg;
    pthread_mutex_lock(&mutex);
    while (!terminar) {
        int i = mais_proximo();
        if (i < 0) {
            pthread_cond_wait(&mudou, &mutex);
        } else if (lista[i].toca_em <= agora()) {
            printf("TRIM! %s\n", lista[i].nome);
            fflush(stdout);
            lista[i].ativo = 0;
        } else {
            /* O instante e absoluto. O wait larga o mutex enquanto dorme. */
            struct timespec ate = { .tv_sec = lista[i].toca_em, .tv_nsec = 0 };
            pthread_cond_timedwait(&mudou, &mutex, &ate);
        }
        /* Seja qual for a razao de ter acordado, volta a verificar tudo. */
    }
    pthread_mutex_unlock(&mutex);
    return NULL;
}

int main(void) {
    pthread_t t;
    char linha[100], nome[20];
    int segundos;

    if (pthread_create(&t, NULL, vigia, NULL) != 0) return 1;

    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        if (sscanf(linha, "%19s %d", nome, &segundos) != 2) {
            printf("uso: <nome> <segundos>   (Ctrl+D termina)\n");
            continue;
        }
        pthread_mutex_lock(&mutex);
        int i = 0;
        while (i < MAX && lista[i].ativo) i++;
        if (i < MAX) {
            strcpy(lista[i].nome, nome);
            lista[i].toca_em = agora() + segundos;
            lista[i].ativo = 1;
            pthread_cond_signal(&mudou);
        } else {
            printf("Lista cheia.\n");
        }
        pthread_mutex_unlock(&mutex);
    }

    pthread_mutex_lock(&mutex);
    terminar = 1;
    pthread_cond_signal(&mudou);
    pthread_mutex_unlock(&mutex);
    pthread_join(t, NULL);
    return 0;
}
