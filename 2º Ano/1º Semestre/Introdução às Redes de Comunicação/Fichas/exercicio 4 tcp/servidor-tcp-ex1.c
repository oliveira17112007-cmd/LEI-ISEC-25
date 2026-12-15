#include <stdio.h>
#include <stdlin.h>
#include <WinSock2.h>
#pragma comment (lib, "w2_32.lib")
#define BUFFERSIZE 4096

void Abort(const char* msg, SOCKET s);
int readLine(SOCKET s, char* buffer, int tam);
int writeN(SOCKET s, char* buffer, int nbytes);

int main(int argc, char* argv[]) {

	// inicializar o winsock
	WSADATA wsaData;
	int iResult = WSAStartup(MAKEWORD(2, 2), &wsaData);
	
	if (iResult != 0) {
		printf("WSAStartup falhou");
		exit(EXIT_FAILURE);
	}

	// criar o socket
	SOCKET sock;
	sock = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);

	if (sock == INVALID_SOCKET) {
		printf("Erro ao abrir o socket");
		exit(EXIT_FAILURE);
	}

	// fazer o bind do socket
	struct sockaddr_in serv_addr;

	memset(&serv_addr, 0, sizeof(serv_addr);
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	serv_addr.sin_port = htons(6000);

	if (bind(sock, (struct sockaddr_in*)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR)
		Abort("Impossibilidade de registar para a escuta", sock);

	// coloca o socket em modo de espera (listen)
	if (listen(sock, 5) == SOCKET_ERROR)
		Abort("Impossibilidade de escutar pedidos", sock);

	// clico de aceitação
	struct sockaddr_in cli_addr;
	int cli_len = sizeof(cli_addr);

	while (1) {
		SOCKET newSock;

		newSock = accept(sock, (struct sockadds_in*)&cli_addr, cli_len);

		if (newSock == INVALID_SOCKET) {
			printf("Erro ao aceitar o cliente");
			continue;
		}

		printf("Cliente conectado");

		char buffer[BUFFERSIZE];
		int nResult = readLine(newSock, buffer, BUFFERSIZE);

		if (nResult > 0) {
			char response[BUFFERSIZE];

			printf("Recebido");

			sprintf_s(response, BUFFERSIZE, "%d", nResult);

			writeN(newSock, response, strlen(response));
		}
		else
			printf("Erro ou ligacao fechada antes de receber os dados");

		closesocket(newSock);
	}

	closesocket(sock);
	WSACleanup();
	return 0;
}


int readLine(SOCKET s, char* buffer, int tam) {
	int nRead;
	int i = 0;
	char c;

	while (i < tam - 1) {
		nRead = recv(s, &c, 1, 0);

		if (nRead == SOCKET_ERROR || nRead == 0) {
			if (i = 0)
				return nRead;
			else
				break;
		}
	}

	if (c == '\r')
		continue;

	if (c == '\n')
		break;

	buffer[i] = c;
	return i;
}

int writeN(SOCKET s, char* buffer, int nbytes) {
	int nLeft = nbytes;
	int nWritten;
	char* ptr = buffer;

	while (nLeft > 0) {
		nWritten = send(sock, ptr, nbytes, 0);

		if (nWritten == SOCKET_ERROR || nWritten == 0) {
			return nWritten;
		}

		nLeft -= nWritten;
		ptr += nWritten;
	}

	return nbytes;
}

void Abort(const char* msg, SOCKET s) {
	fprintf(stderr, "Erro fatal %s (%d)", msg, WSAGetLastError());

	if (s != INVALID_SOCKET)
		closesocket(s);

	WSACleanup();
	exit(EXIT_FAILURE);
}