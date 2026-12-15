/*=========================== UDP Chat Client ===============================
 * Resolucao - Introducao as Redes de Comunicacao (Teste P1 - UDP, 2021/22)
 * Uso: chat_client <IP_servidor> <porto_servidor>
 *      ex: chat_client 127.0.0.1 6000
 *
 * Nota: acrescentei <stdlib.h> e <string.h> aos includes do enunciado
 * porque sao necessarios para exit()/atoi() e strlen()/strcmp() respetivamente.
 * Linkar com a biblioteca wsock32.lib (ou adicionar nas Project Properties
 * do Visual Studio em Linker > Input > Additional Dependencies).
 *============================================================================*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock.h>

#pragma comment(lib, "wsock32.lib")

#define MAXPHRASE 50   /* 49 caracteres uteis ('\n' incluido) + '\0' */
#define MAXREPLY  1024 /* espaco para a resposta do servidor: ate 10 frases aumentadas */

void Abort(const char* msg);

/*________________________________ main ______________________________________
 */
int main(int argc, char* argv[])
{
    SOCKET sockfd;
    int iResult, phrase_len, nbytes;
    struct sockaddr_in serv_addr, cli_addr;
    WSADATA wsaData;

    /* a) --------------------------------------------------------------------
       phrase guarda tanto a frase escrita pelo utilizador (<=49 chars) como,
       mais tarde, a resposta do servidor (por isso tem de ser maior: MAXREPLY).
    */
    char phrase[MAXREPLY];
    int len, addr_len;

    if (argc != 3) {
        fprintf(stderr, "Uso: %s <IP servidor> <porto servidor>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    /*=============== WINSOCKS LIBRARY INITIALIZATION ==============*/
    iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (iResult != 0) {
        printf("WSAStartup failed: %d\n", iResult);
        getchar();
        exit(1);
    }

    /*=============== CREATE A SOCKET TO SEND/RECEIVE DATAGRAMS ==============*/
    /* b) criar um socket UDP (datagramas) */
    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd == INVALID_SOCKET)
        Abort("Unable to obtain a socket from operating system!");

    /*================= SETUP THE SERVER ADDRESS ====================*/
    memset((char*)&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(argv[1]);
    /* c) porto de destino vindo da linha de comando (ordem de rede!) */
    serv_addr.sin_port = htons((u_short)atoi(argv[2]));

    /*====================== SEND THE MESSAGE TO THE SERVER ==================*/
    do {
        printf("Your phrase, please (press the ENTER key to terminate): ");
        fflush(stdout);

        /* d) ler a frase, garantindo <=49 chars e terminador '\n' */
        fgets(phrase, MAXPHRASE, stdin);
        len = (int)strlen(phrase);
        if (phrase[len - 1] != '\n') {
            /* o utilizador escreveu mais que 48 caracteres: forcar '\n' na
               ultima posicao permitida (indice 48) */
            phrase[MAXPHRASE - 2] = '\n';
            phrase[MAXPHRASE - 1] = '\0';
        }

        /* e) "quit\n" termina imediatamente a aplicacao */
        if (strcmp(phrase, "quit\n") == 0) {
            closesocket(sockfd);
            WSACleanup();
            exit(EXIT_SUCCESS);
        }

        /* f) comprimento da frase em bytes */
        phrase_len = (int)strlen(phrase);

        /* g) enviar a frase ao servidor */
        if (sendto(sockfd, phrase, phrase_len, 0,
                    (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR)
            Abort("The operating system is not able to send the datagram.");

        /*====================== WAIT FOR THE ANSWER FROM THE SERVER ==========================*/
        /* h) aguardar a resposta do servidor, reaproveitando a variavel phrase */
        addr_len = sizeof(cli_addr);
        nbytes = recvfrom(sockfd, phrase, MAXREPLY - 1, 0,
                           (struct sockaddr*)&cli_addr, &addr_len);
        if (nbytes == SOCKET_ERROR) Abort("Error while receiving the server answer.");
        phrase[nbytes] = '\0';
        printf("#### On-going dialog ###\n%s\n", phrase);
    } while (1);

    /*========================= CLOSE THE SOCKET ===========================*/
    closesocket(sockfd);
    exit(EXIT_SUCCESS);
}

/*________________________________ Abort________________________________________
 */
void Abort(const char* msg) {
    fprintf(stderr, "<CLI> Fatal error: <%s> (%d)\n", msg, WSAGetLastError());
    exit(EXIT_FAILURE);
}
