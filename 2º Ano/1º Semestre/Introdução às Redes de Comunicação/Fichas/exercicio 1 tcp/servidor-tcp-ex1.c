/*________________________________servidorTCPv1.c___________________________________*/
/*======================= Servidor interactivo TCP ============================
Este servidor destina-se mostrar mensagens recebidas via TCP, no porto
definido pela constante SERV_TCP_PORT.
É um servidor que envia uma confirmação (o comprimento, em bytes, da
mensagem recebida).
===============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock.h>

#pragma comment (lib, "Ws2_32.lib")

#define SERV_TCP_PORT 6000
#define BUFFERSIZE    4096

void Abort(const char* msg, SOCKET s);
void InitializeWinsock();
SOCKET CreateServerSocket();
void BindServerSocket(SOCKET sock, int port);
void StartListening(SOCKET sock);
void AcceptClients(SOCKET sock);
void HandleClient(SOCKET clientSock);
void Cleanup();

int main() {
    // Step 1
    InitializeWinsock();
    // Step 2
    SOCKET serverSock = CreateServerSocket();
    // Step 3
    BindServerSocket(serverSock, SERV_TCP_PORT);
    // Step 4
    StartListening(serverSock);
    // Step 5
    AcceptClients(serverSock);
    // Step 6
    WSACleanup();

    return EXIT_SUCCESS;
}

void InitializeWinsock() {
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
 
    if (iResult != 0) {
        printf("WSAStartup failed: %d\n", iResult);
        exit(EXIT_FAILURE);
    }
}

SOCKET CreateServerSocket() {
    SOCKET sock = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);

    if (sock == INVALID_SOCKET)
        Abort("Impossibilidade de abrir socket", sock);

    return sock;
}

void BindServerSocket(SOCKET sock, int port) {
    struct sockaddr_in serv_addr;

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(port);

    if (bind(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR)
        Abort("Impossibilidade de se registar para escuta", sock);
}

void StartListening(SOCKET sock) {
    if (listen(sock, 5) == SOCKET_ERROR)
        Abort("Impossibilidade de escutar pedidos", sock);

    printf("<SERV> Servidor pronto no porto %d\n", SERV_TCP_PORT);
}

void AcceptClients(SOCKET sock) {
    struct sockaddr_in cli_addr;
    int cliaddr_len = sizeof(cli_addr);

    while (1) {
        printf("<SERV> A aguardar ligacao de clientes...\n");

        SOCKET newSock = accept(sock, (struct sockaddr*)&cli_addr, &cliaddr_len);
        
        if (newSock == SOCKET_ERROR) {
            fprintf(stderr, "<SERV> Erro ao aceitar cliente.\n");
            continue;
        }

        printf("<SERV> Ligacao aceite de {%s:%d}\n",
            inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        HandleClient(newSock);
        
        closesocket(newSock);
    }
}

void HandleClient(SOCKET sock) {
    char buffer[BUFFERSIZE];
    static unsigned int counter = 0;
    int nbytes, nSent;

    // Recebe mensagem
    nbytes = recv(sock, buffer, BUFFERSIZE - 1, 0);
    
    if (nbytes == SOCKET_ERROR) {
        fprintf(stderr, "<SERV> Erro na rececao de dados.\n");
        return;
    }else if (nbytes == 0) {
        fprintf(stderr, "<SERV> Cliente enviou zero bytes.\n");
        return;
    }

    buffer[nbytes] = '\0';
    printf("<SERV> Mensagem #%d recebida: {%s}\n", ++counter, buffer);

    // Envia confirma  o
    sprintf_s(buffer, BUFFERSIZE, "%d", nbytes);
    nbytes = strlen(buffer);

    nSent = send(sock, buffer, nbytes, 0);
    
    if (nSent == SOCKET_ERROR)
        fprintf(stderr, "<SERV> Erro ao enviar confirmacao.\n");
    else if (nSent < nbytes)
        fprintf(stderr, "<SERV> Confirmacao truncada.\n");
    else
        printf("<SERV> Confirmacao enviada com sucesso.\n");
}

/*________________________________ Abort _______________________________________
   Mostra mensagem de erro associada ao Último erro Winsock e termina o programa
_______________________________________________________________________________
*/
void Abort(const char* msg, SOCKET s) {
    fprintf(stderr, "<SERV> Erro fatal: %s (codigo %d)\n", msg, WSAGetLastError());
    
    if (s != INVALID_SOCKET)
        closesocket(s);
    
    WSACleanup();
    exit(EXIT_FAILURE);
}
