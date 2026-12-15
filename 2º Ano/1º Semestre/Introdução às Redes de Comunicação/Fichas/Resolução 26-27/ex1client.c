//Desenvolva uma aplicação cliente/servidor em que os clientes enviam, via protocolo UDP, 
//uma mensagem de texto, passada como argumento através da linha de comando, para 
//um servidor específico com localização dada pelas constantes SERV_HOST_ADDR 
//(endereço IP) e SERV_UDP_PORT (porto). O servidor deve ir apresentado na saída 
//standard as mensagens que vai recebendo. 
#define _WIN32_WINNT 0x0600 
#include <stdio.h>
#include <string.h> 
#include <stdlib.h>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, 'ws2_32.lib')

#define SERVER_UDP_PORT 50000
#define SERVER_HOST_ADDR "127.0.0.1"
#define BUFFER_SIZE 1024
#define TIMEOUT 5000

int main(int argc, char *argv[]){

    //EX 5 - Loc do server seja fornecida atraves de argumentos da linha de comando

    char *serv_ip = NULL;
    int serv_port = 0;
    char *mensagem = NULL;

    for (int i=1 ; i< argc; i++){
        if(strcmp(argv[i],"-ip")==0 && i+1 < argc){ 
            serv_ip = argv[++i];
        }else if(strcmp(argv[i],"-port")== 0 && i+1 < argc){
            serv_port = atoi(argv[++i]);

        }else if(strcmp(argv[i],"-msg")== 0 && i+1 < argc ){
            mensagem = argv[++i];
        
        }
    }

    if (serv_ip == NULL || serv_port == 0 || mensagem == NULL){
        printf("Sintaxe correta : %s -ip <IP> -port <PORTO> -msg <MENSAGEM>\n", argv[0]);
        return EXIT_FAILURE;
    }

    WSADATA wsaData;
    SOCKET sock_client;
    struct sockaddr_in serv_addr,cli_addr,from_addr;
    int bytes_enviados,bytes_recebidos, loc_len = sizeof(cli_addr),from_len = sizeof(from_addr);
    char buffer_resposta[BUFFER_SIZE];

    // 1 - Vereficar a winsock

    if (WSAStartup(MAKEWORD(2,2), &wsaData) != 0){
        fprintf(stderr, "Erro ao incializar a winsock.\n");
        return EXIT_FAILURE;
    }

    // 2 Criar o socket

    sock_client = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock_client ==INVALID_SOCKET){
        fprintf(stderr, "Erro ao criar socket : %d\n",WSAGetLastError());
        WSACleanup();
        return EXIT_FAILURE;
    }

    // 3 Preencher a estrutura com a loc do server destino

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons((u_short)serv_port);
    serv_addr.sin_addr.s_addr = inet_addr(serv_ip);


    //4 enviar msg passada em argv[1]

    bytes_enviados = sendto(sock_client, mensagem,(int)strlen(mensagem), 0, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    if (bytes_enviados == SOCKET_ERROR){
        fprintf(stderr,"Erro ao enviar datagrama: %d\n", WSAGetLastError());
    }else{
        printf("Mensagem de %d bytes enviada com sucesso para %s:%d!\n",bytes_enviados,SERVER_HOST_ADDR,SERVER_UDP_PORT);

    
    }

    // EX3 - Apresentar o porto local do socket cliente 

    if(getsockname(sock_client,(struct sockaddr*)&cli_addr, &loc_len)!= SOCKET_ERROR){
        printf("MEnsagem enviada! Porto local atribuido ao cliente : %d\n", ntohs(cli_addr.sin_port));
    }else{
        fprintf(stderr,"Erro ao obter o porto local: %d\n", WSAGetLastError());
    }

    // EX2 - Esperar pelas respostas do server

    bytes_recebidos= recvfrom(sock_client,buffer_resposta,BUFFER_SIZE-1,0,(struct sockaddr*)&from_addr,&from_len);

    if (bytes_recebidos == SOCKET_ERROR){
        fprintf(stderr, "Erro ao receber a resposta do servidor: %d\n",WSAGetLastError());

    }else{
        buffer_resposta[bytes_recebidos] = '\0';

        if(from_addr.sin_addr.s_addr == serv_addr.sin_addr.s_addr && from_addr.sin_port == serv_addr.sin_port ){
            printf ("Resposta confirmada do servidor %s:%d -> %s\n",serv_ip, serv_port, buffer_resposta);
        }else{
            fprintf(stderr, "AVISO: Pacote rejeitado recebido de origem desconhecida.\n");
        }
    }





    // 5 libertar recursos

    closesocket(sock_client);
    WSACleanup();
    return EXIT_SUCCESS;

}