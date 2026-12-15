#include <stdio.h>
#include <stdlib.h>
#include <WinSock2.h>
#pragma comment (lib, "w2_32.lib")
#define BUFFERSIZE 4096

void Abort(const char* msg, SOCKET s);
int readLine(SOCKET s, char* buffer, int tam);
int writeN(SOCKET s, char* buffer, int nbytes);

int main(int argc, char* argv[]) {

	if (argc != 4) {
		printf("Numero de paramentros incorretos");
		return 1;
	}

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

	memset(&serv_addr, 0, sizeof(serv_addr));
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_addr.s_addr = htonl(argv[2]);
	serv_addr.sin_port = htons(atoi(argv[3]));

	if (connect(sock, (struct sockaddr_in*)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR) {
		printf("Erro ao conectar");
		return 1;
	}

	char msg[BUFFERSIZE];

	sprintf_s(msg, BUFFERSIZE, "%s", argv[1]);

	nResulta = writeN(sock, msg, strlen(msg));

	if (nResult == SOCKET_ERROR) {
		printf("Erro ao enviar dados");
	} else {
		printf("Dados enviados");

		nResult = readLine(sock, buffer, BUFFERSIZE);

		if (nResult > 0) {
			printf("O servidor confirmou o tamanho");
		} else {
			printf("Erro ao receber resposta");
		}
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