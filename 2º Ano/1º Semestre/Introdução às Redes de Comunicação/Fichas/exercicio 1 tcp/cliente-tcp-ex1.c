/*=========================== Cliente basico TCP ===============================
Este cliente destina-se a enviar mensagens passadas na linha de comando, sob
a forma de um argumento, para um servidor especifico cujo socket e' fornecido através
da linha de comando. Tambem e' aguarda confirmacao (trata-se do comprimento da mensagem).

O protocolo usado e' o TCP.
==============================================================================*/

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <winsock.h>

#pragma comment (lib, "Ws2_32.lib")

#define BUFFERSIZE 4096

void Abort(const char *msg, SOCKET s);
void InitializeWinsock();
SOCKET CreateClientSocket();
void ConnectToServer(SOCKET sock, const char *ip, int port);
void SendMessageToServer(SOCKET sock, const char *message);
void ReceiveConfirmation(SOCKET sock);

/*________________________________ main ________________________________________
*/
int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Sintaxe: %s \"mensagem\" ip_destino porto_destino\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    char *message = argv[1];
    char *ip = argv[2];
    int port = atoi(argv[3]);

    // Step 1
    InitializeWinsock();
    // Step 2
    SOCKET sock = CreateClientSocket();
    // Step 3
    ConnectToServer(sock, ip, port);
    // Step 4
    SendMessageToServer(sock, message);
    // Step 5
    ReceiveConfirmation(sock);
    // Step 6
    closesocket(sock);
    
    printf("\r\nPremir <Enter>");
    getchar();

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

SOCKET CreateClientSocket() {
    SOCKET sock = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    
    if (sock == INVALID_SOCKET)
        Abort("Impossibilidade de abrir socket", sock);
    
    return sock;
}

void ConnectToServer(SOCKET sock, const char *ip, int port) {
    struct sockaddr_in serv_addr;
 
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(ip);
    serv_addr.sin_port = htons(port);

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR)
        Abort("Impossibilidade de estabelecer ligacao", sock);
}

void SendMessageToServer(SOCKET sock, const char *message) {
    int msg_len = strlen(message);
    int nbytes = send(sock, message, msg_len, 0);

    if (nbytes == SOCKET_ERROR)
        Abort("Impossibilidade de transmitir mensagem", sock);
    else if (nbytes < msg_len)
        fprintf(stderr, "<CLI> Mensagem truncada...\n");
    else
        printf("<CLI> Mensagem \"%s\" enviada.\n", message);
}

void ReceiveConfirmation(SOCKET sock) {
    char buffer[BUFFERSIZE];
    int nbytes = recv(sock, buffer, sizeof(buffer) - 1, 0);

    if (nbytes == SOCKET_ERROR)
        Abort("Impossibilidade de receber confirmacao", sock);

    buffer[nbytes] = '\0';
    printf("<CLI> Confirmacao recebida: {%s}\n", buffer);
}

/*________________________________ Abort _______________________________________
   Mostra mensagem de erro associada ao último erro Winsock e termina o programa
_______________________________________________________________________________
*/
void Abort(const char *msg, SOCKET s) {
    fprintf(stderr, "<CLI> Erro fatal: %s (codigo %d)\n", msg, WSAGetLastError());

    if (s != INVALID_SOCKET)
        closesocket(s);

    WSACleanup();
    exit(EXIT_FAILURE);
}
