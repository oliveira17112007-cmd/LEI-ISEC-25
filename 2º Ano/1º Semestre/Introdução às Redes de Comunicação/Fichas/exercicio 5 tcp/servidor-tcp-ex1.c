#include <stdio.h>
#include <stdlib.h>
#include <winsock2.h>
#pragma comment (lib, "w2_32.lib");
#define BUFFERSIZE 4096

void Abort(const char* msg, SOCKET s);
int readLine(SOCKET s, char* buffer, int tam);
int writeN(SOCKET s, char* buffer, int nbytes);
void AtendeCliente(SOCKET s);

int main(int argc, char* argv[]) {

	//inicializacao do winsock
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);

	if (iResult != 0) {
		printf("WSAStartup falhou");
		exit(EXIT_FAILURE);
	}

	//criar o socket
	SOCKET s;
	s = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (s == INVALID_SOCKET) {
		printf("Erro ao criar o socket");
		exit(EXIT_FAILURE);
	}

	//fazer o bind
	struct sockaddr_in serv_addr;

	memset(&serv_addr, 0, sizeof(serv_addr));
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	serv_addr.port_family = htons(6000);

	if (bind(sock, (struct sockaddr_in*)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR)
		Abort("Impossibilidade de se registar para a escuta", sock);

	//coloca o socket na escuta
	if (listen(sock, 5) == SOCKET_ERROR)
		Abort("Impossibilidade de escutar pedidos", sock);

	printf("Servidor a espera de clientes");

	//ciclo para atendar clientes
	struct sockaddr_in cli_addr;
	int cli_len = sizeof(cli_addr);

	while (1) {
		printf("A aguardar ligãcao dos clientes");

		SOCKET newSock = accept(sock, (struct sockaddr_in*)&cli_addr, cli_len);

		if (newSock == INVALID_SOCKET) {
			printf("Erro ao aceitar cliente");
			exit(EXIT_FAILURE);
		}

		SECURITY_ATTRIBUTES sa;
		DWORD thread_id;
		sa.nlength = sizeof(sa);
		sa.ipSecurityDescriptor = NULL;

		HANDLE WINAPI hthread = CreateThread(&sa, 0, (LPTHREAD_START_ROUTINE)ThreadCliente, );
		if (hthread == NULL) {
			closesocket(newSock);
		}
		else {
			closehandle(hthread);
		}
	}
}

DWORD WINAPI ThreadCliente(LPVOID param) {
	SOCKET sock = (SOCKET) param;

	AtendeCliente(sock);
	closesocket(sock);
	return 0;
}

int writeN(SOCKET s, char* buffer, int nbytes) {
	int nbytes_escritos = 0, n;

	while (nbytes_escritos < nbytes) {
		n = send(s, buffer + nbytes_escritos, nbytes - nbytes_escritos, 0);

		if (n == SOCKET_ERROR) {
			return SOCKET_ERROR;
		}

		if (n == 0) {
			return 0;
		}

		nbytes_escritos += n;
	}

	return nbytes_escritos;
}

int readLine(SOCKET s, char* buffer, int tam) {
	int nLidos = 0, n;
	char c;

	while (nLidos < tam - 1) {
		n = recv(s, c, 1, 0);

		if (n == SOCKET_ERROR) {
			return SOCKET_ERROR;
		}

		if (n == 0) {
			if (nLidos == 0) 
				return 0

			break;
		}
		if (c == '\n')
			break;
		if (c == '\r')
			continue;

		buffer[nLidos] = c;
		nLidos++;
	}

	buffer[nLidos] = '\0';
	return nLidos;
}

void AtendeCliente(SOCKET s) {
	static char buffer[BUFFERSIZE];
	int nBytes, nBytesSent;
	
	struct sockaddr_in addr;
	int addr_len = sizeof(addr);

	//identificar o cliente
	char* ip = NULL;
	int porta;

	if (getpeername(s, (struct sockaddr_in)&addr, addr_len) == SOCKET_ERROR)
		fprintf(stderr, "Erro no getpeername");
	else
		ip = inet_ntoa(addr.sin_addr);

	//processa o pedido
	while(1) {
		nBytes = readLine(sock, buffer, BUFFERSIZE);

		switch (nBytes) {
			case SOCKET_ERROR:
				fprintf(stderr, "Erro an rececao de dados");
				return;
			case 0:
				fprintf(stderr, "O cleinte fechou a ligacao");
				return;
			default:
				printf("(%s: %d) Mensagem recebida", ip, porta);

			if (strcmp(buffer, "SAIR") == 0)
				return;
		}
	}
}

void Abort(char* msg, SOCKET s) {
	fprintf(stderr, "Erro fatal: %s (%d)", msg, WSAGetLastError());

	if (s != INVALID_SOCKET)
		closesocket(s);

	WSACleanup();
	exit(EXIT_FAILURE);
}

/*
---- FLUXO COMPLETO DO SERVIDOR ----
WSAStartup() - inicializar o winsock
socket() - criar socket de escuta TCP
bind() - associar o socket ao porto 6000
listen() - coloca o socket em mode de escuta
while (1) {
	accept() - aceita a ligação do cliente
			 - cria um novo socket para o cliente 
	createThread() - cria uma thread para o cliente
				   - passa nem sock à thread
		  }
*/

/*
---- FLUXO DA THREAD ----
ThreadCliente() - recebe o novo socket
AtendeCliente() - trata comunicação do cliente
closesocket() - fecha a ligação
thread termina
*/
