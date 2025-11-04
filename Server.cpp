#include <winsock2.h>

#include <windows.h>

#include <ws2tcpip.h>

#include <stdlib.h>

#include <stdio.h>

#include <thread>

#define DEFAULT_BUFLEN 512

#define DEFAULT_PORT "8080"

void handleClient(SOCKET clientSocket);
int main() 

{

    WSADATA wsaData;

    int iResult;

    SOCKET ListenSocket = INVALID_SOCKET;

    SOCKET clientSocket = INVALID_SOCKET;

    struct addrinfo *result = NULL;

    struct addrinfo hints;

    int iSendResult;

    char recvbuf[DEFAULT_BUFLEN];

    int recvbuflen = DEFAULT_BUFLEN;

    

    // Initialize Winsock

    iResult = WSAStartup(MAKEWORD(2,2), &wsaData);

    if (iResult != 0) {

        printf("WSAStartup failed with error: %d\n", iResult);

        return 1;

    }

    ZeroMemory(&hints, sizeof(hints));

    hints.ai_family = AF_INET;

    hints.ai_socktype = SOCK_STREAM;

    hints.ai_protocol = IPPROTO_TCP;

    hints.ai_flags = AI_PASSIVE;

    // Resolve the server address and port

    iResult = getaddrinfo("127.0.0.1", DEFAULT_PORT, &hints, &result);

    if ( iResult != 0 ) {

        printf("getaddrinfo failed with error: %d\n", iResult);

        WSACleanup();

        return 1;

    }

    // Create a SOCKET for the server to listen for client connections.

    ListenSocket = socket(result->ai_family, result->ai_socktype, result->ai_protocol);

    if (ListenSocket == INVALID_SOCKET) {

        printf("socket failed with error: %ld\n", WSAGetLastError());

        freeaddrinfo(result);

        WSACleanup();

        return 1;

    }

    // Setup the TCP listening socket

    iResult = bind( ListenSocket, result->ai_addr, (int)result->ai_addrlen);

    if (iResult == SOCKET_ERROR) {

        printf("bind failed with error: %d\n", WSAGetLastError());

        freeaddrinfo(result);

        closesocket(ListenSocket);

        WSACleanup();

        return 1;

    }

    freeaddrinfo(result);

    iResult = listen(ListenSocket, SOMAXCONN);

    if (iResult == SOCKET_ERROR) {

        printf("listen failed with error: %d\n", WSAGetLastError());

        closesocket(ListenSocket);

        WSACleanup();

        return 1;

    }
	 while (true) {
	printf("Waiting on client...\n");
	// Accept a client socket
    clientSocket = accept(ListenSocket, NULL, NULL);
	printf("Client connected!:\n");
    if (clientSocket == INVALID_SOCKET) {

        printf("accept failed with error: %d\n", WSAGetLastError());

        closesocket(ListenSocket);

        WSACleanup();

        return 1;

    }
   		std::thread clientThread(handleClient, clientSocket);
        clientThread.join();
    } while (iResult > 0);

    // shutdown the connection since we're done

    iResult = shutdown(clientSocket, SD_SEND);

    if (iResult == SOCKET_ERROR) {

        printf("shutdown failed with error: %d\n", WSAGetLastError());

        closesocket(clientSocket);

        WSACleanup();

        return 1;

    }

    // cleanup

    closesocket(clientSocket);

    WSACleanup();

    return 0;

}


void handleClient(SOCKET clientSocket) {
    char buffer[DEFAULT_BUFLEN] = {0};
    int num1, num2, sum;

    int recvSize = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
    if (recvSize == SOCKET_ERROR) {
        printf("Failed to receive data from client.\n");
        closesocket(clientSocket);
        return;
    }

    sscanf(buffer, "%d %d", &num1, &num2);
    
    sum = num1 + num2;

    char result[50];
    sprintf(result, "%d", sum);
    printf("Processed sum request from client: %d + %d = %d\n\n", num1, num2, sum);
    send(clientSocket, result, strlen(result), 0);

    closesocket(clientSocket);
}


