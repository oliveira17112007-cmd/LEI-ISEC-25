/*============================== UDP Chat Server =============================
 * Resolucao - Introducao as Redes de Comunicacao (Teste P1 - UDP, 2021/22)
 *
 * Nota: acrescentei <stdlib.h> e <string.h> aos includes do enunciado.
 * Linkar com wsock32.lib.
 *==============================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock.h>

#pragma comment(lib, "wsock32.lib")

#define SERV_UDP_PORT 6000
#define BUFFERSIZE    100   /* chega para 1 frase aumentada: "ip:porto# "+49 chars+'\0' */
#define MAXPHRASES    10

void Abort(const char* msg);

/*________________________________ main ________________________________________
 */
int main(int argc, char* argv[])
{
    SOCKET sockfd;
    int iResult, nbytes;
    int length_addr;
    struct sockaddr_in serv_addr, cli_addr;
    int i = 0;
    WSADATA wsaData;

    /* a) --------------------------------------------------------------------
       array FIFO com as ultimas 10 frases aumentadas, mais os buffers
       auxiliares para a frase crua recebida e para a frase aumentada.
    */
    char phrases[MAXPHRASES][BUFFERSIZE];
    char buffer[BUFFERSIZE];     /* frase tal como chega do cliente (raw) */
    char augmented[BUFFERSIZE];  /* "ip:porto# " + frase recebida */

    for (i = 0; i < MAXPHRASES; i++)
        strcpy(phrases[i], "");

    /* b) string com a concatenacao das MAXPHRASES frases do array acima,
       enviada como resposta a cada cliente que contacta o servidor. */
    char message[MAXPHRASES * BUFFERSIZE];
    strcpy(message, "");

    /*=============== WINSOCKS LIBRARY INITIALIZATION ==============*/
    iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        printf("WSAStartup failed: %d\n", iResult);
        getchar();
        exit(1);
    }

    /*============ CREATE A SOCKET TO SEND/RECEIVE DATAGRAMS ============*/
    /* c) criar um socket UDP */
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) == INVALID_SOCKET)
        Abort("Unable to obtain a socket from operating system!");

    /*=============== BINDS THE SOCKET TO THE SERVER ADDRESS ===============*/
    memset((char*)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;             /*Address Family: Internet*/
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    /* d) porto local pretendido */
    serv_addr.sin_port = htons(SERV_UDP_PORT);

    /* e) associar o socket ao porto pretendido */
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR) {
        /* f) em caso de erro, pedir ao SO um porto qualquer disponivel */
        serv_addr.sin_port = htons(0);
        if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR)
            Abort("Operating System is currently unable to bind the socket.");
    }

    /*================ ANSWER CLIENTS ITERACTIVELY =============*/
    while (1) {
        fprintf(stderr, "<CHAT SERVER>Waiting new phrases from clients.\n");

        /* g) aguardar a receção de um datagrama */
        length_addr = sizeof(cli_addr);
        nbytes = recvfrom(sockfd, buffer, BUFFERSIZE - 1, 0,
                           (struct sockaddr*)&cli_addr, &length_addr);
        if (nbytes == SOCKET_ERROR) Abort("Error while waiting to receive a new datagram.");
        buffer[nbytes] = '\0';

        /* h) construir a frase aumentada "IP:porto# frase"
           (uso "augmented" em vez de sobrepor "buffer": escrever e ler a
           mesma variavel na mesma chamada de sprintf e comportamento
           indefinido em C, por isso uso uma variavel auxiliar separada). */
        sprintf(augmented, "%s:%d# %s",
                inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port), buffer);

        /* i) inserir no array FIFO (posicao [0]=mais recente, desloca as
           restantes uma posicao acima; a posicao [9] mais antiga cai fora) */
        for (i = 9; i > -1; i--)
            strcpy(phrases[i], (i == 0) ? augmented : phrases[i - 1]);

        /* j) reconstruir a mensagem a enviar: concatenar por ordem
           cronologica (da mais antiga, indice 9, para a mais recente, indice 0) */
        strcpy(message, "");
        for (i = MAXPHRASES - 1; i >= 0; i--)
            strcat(message, phrases[i]);

        /* k) enviar a mensagem (sem confirmacao) ao cliente que contactou */
        if (sendto(sockfd, message, (int)strlen(message), 0,
                    (struct sockaddr*)&cli_addr, length_addr) == SOCKET_ERROR)
            Abort("Error while sending the answer to the client.");
    }

    closesocket(sockfd);
    exit(EXIT_SUCCESS);
}

/*________________________________ Abort________________________________________
 */
void Abort(const char* msg) {
    fprintf(stderr, "<SRV> Fatal error: <%s> (%d)\n", msg, WSAGetLastError());
    exit(EXIT_FAILURE);
}
