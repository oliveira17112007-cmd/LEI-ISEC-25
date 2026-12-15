#include <stdio.h>
#include <stdlib.h>
#include <WinSock2.h>
#pragma comment (lib, "w2_32.lib")
#define BUFFERSIZE 4096

void Abort(const char* msg, SOCKET s);
int writeN(SOCKET sock, char* buffer, int nbytes);
int readLine(SOCKET sock, char* buffer, int tamMax);

int main(int argc, char* argv[]) {

	if (argc != 4) {
		printf("Numero de paramentros incorretos");
		exit(EXIT_FAILURE);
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
	serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
	serv_addr.sin_port = htons(6000);

	if (server_addr.sin_addr.s_addr == INADDR_NONE) {
		struct hostent* hostInfo;

		hostInfo = gethostbyname(argv[1]);

		if (hostInfo == NULL) {
			Abort("Nao foi possivel resolver o nome do servidor", sock);
		}

		memcpy(&(serv_addr.sin_addr), hostInfo->h_addr, hostInfo->h_length);
	}

	if (connect(sock, (struct sockaddr_in*)&serv_addr, sizeof(serv_addr)) == SOCKET_ERROR) {
		printf("Erro ao conectar");
		return 1;
	}

	char msg[BUFFERSIZE];

	sprintf_s(msg, BUFFERSIZE, "%s", argv[3]);

	int total_len = strlen(msg);
	int bytes_sent_total = 0;
	int bytes_sent_now;
	char* ptr_send = msg;

	while (bytes_sent_total < total_len) {
		bytes_sent_now = send(sock, ptr_send, total_len - bytes_sent_total, 0);

		if (bytes_sent_now == SOCKET_ERROR || bytes_sent_now == 0)
			Abort("Erro no envio", sock);

		bytes_sent_total += bytes_sent_now;
		ptr_send += bytes_sent_now;
	}

	printf("Mensagem enviada");

	int idx = 0;
	char c;
	int nRead;

	while (idx < BUFFERSIZE - 1) {
		nRead = recv(sock, &c, 1, 0);

		if (nRead == SOCKET_ERROR)
			break;
		if (nRead == 0)
			continue;
		if (c == '\r')
			continue;
		if (c == '\n')
			break;

		buffer[idx++];
	}

	buffer[idx] = '\0';

	closesocket(sock);
	WSACleanup();
	getchar();
	return 0;
}

void Abort(const char* msg, SOCKET s) {
	fprintf(stderr, "Erro fatal %s (%d)", msg, WSAGetLastError());

	if (s != INVALID_SOCKET)
		closesocket(s);

	WSACleanup();
	exit(EXIT_FAILURE);
}