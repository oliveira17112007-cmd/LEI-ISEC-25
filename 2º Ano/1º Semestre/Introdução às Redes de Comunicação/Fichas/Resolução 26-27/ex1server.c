
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib,'ws2_32.lib')
#define SERVER_UDP_PORT 5001
#define BUFFER_SIZE 1024
DWORD TIMEOUT = 5000; // 5 segundos
setsockopt(socket_server, SOL_SOCKET, SO_RCVTIMEO, (const char*)&TIMEOUT, sizeof(TIMEOUT));

int main(void){

    WSADATA wsaData;
    SOCKET socket_server;
    struct sockaddr_in serv_addr,cli_addr;
    char buffer[BUFFER_SIZE];
    int bytes_recebidos,cli_len = sizeof(cli_addr);




    // 1\. Inicializar a biblioteca Winsock

    if(WSAStartup(MAKEWORD(2,2), &wsaData)!= 0){
        fprintf (stderr,"Erro ao iniciar o Winsock.\n");
        return EXIT_FAILURE;
    }

    // 2\. Criar o socket UDP (IPv4, Datagrama, UDP)

    socket_server = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (socket_server == INVALID_SOCKET){
        fprintf(stderr, "Erro ao criar socket: %d\n", WSAGetLastError());
        WSACleanup();
        return EXIT_FAILURE;
    }

    // 3\. Preencher a estrutura de endereço do Servidor

    memset(&serv_addr,0,sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons (SERVER_UDP_PORT);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    // 4\. Associar o socket ao porto local (bind)

    if(bind(socket_server, (struct sockaddr*)&serv_addr,sizeof(serv_addr))== SOCKET_ERROR){
        fprintf(stderr,"Erro ao criar socket: %d\n",WSAGetLastError());
        WSACleanup();
        return EXIT_FAILURE;
    }

    printf ("=== SERVIDOR UDP À ESCUTA DO PORTO %d ===\n", SERVER_UDP_PORT);


    // 5\. Ciclo Infinito de Receção

    while (1) { // Bloqueia até receber um datagrama UDP 

        cli_len = sizeof(cli_addr);
        bytes_recebidos = recvfrom(socket_server, buffer, BUFFER_SIZE - 1, 0, (struct sockaddr*) &cli_addr,&cli_len);~


        if (bytes_recebidos == SOCKET_ERROR){
            fprintf(stderr,"Erro na receção %d\n",WSAGetLastError());
            break;
        }

        buffer[bytes_recebidos] = '\0';

        char str_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET,&cli_addr.sin_addr,str_ip,sizeof(str_ip));
        int porto_cli = ntohs (cli_addr.sin_port);

        sprintf(buffer, "Tamanho da mensagem recebida: %d bytes.",bytes_recebidos);
        fflush(stdout);

        // EX2 - Reenviar a resposta para o cliente

        sendto(socket_server,buffer,bytes_recebidos,0,(struct sockaddr*)&cli_addr,cli_len);
        printf ("Resposta ASCII enviada ao cliente: \"%s\"\n\n",buffer);
    }

    char str_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET,&cli_addr.sin_addr,str_ip,sizeof(str_ip));
    int porto_cli = ntohs (cli_addr.sin_port);
    sprintf(buffer,BUFFER_SIZE,"Mensagem recebida do cliente %s:%d -> %s\n",str_ip,porto_cli,buffer);


    // 6\. Libertar Recursos

    closesocket(socket_server);
    WSACleanup();
    return EXIT_SUCCESS;

}

//gcc ex1server.c -o ex1server.exe -lws2_32
//gcc ex1client.c -o ex1client.exe -lws2_32

//.\ex1client.exe
// .\ex1server.exe
