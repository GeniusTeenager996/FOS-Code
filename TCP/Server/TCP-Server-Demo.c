#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "TCP-Server.h"

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Usage: %s <Port>\n", argv[0]);
        printf("Example: %s 50000\n", argv[0]);
        return -1;
    }

    TcpServer *server = createTcpServer(NULL, atoi(argv[1]));
    if (!server) {
        fprintf(stderr, "Failed to create server\n");
        return -1;
    }

    printf("TCP Server listening on port %d\n", atoi(argv[1]));

    if (!tcpServerAccept(server)) {
        fprintf(stderr, "Failed to accept\n");
        destroyTcpServer(server);
        return -1;
    }
    printf("Client connected %s:%d\n", server->clientIP, server->clientPort);

    char buffer[1024];
    while (1) {
        int length = read(server->clientFd, buffer, sizeof(buffer));
        if (!length) {
            break;
        }

        printf("receive %d bytes: ", length);
        for (int i = 0; i < length; i++) {
            printf("%02x ", buffer[i]);
        }
        printf("\n");
    }

    destroyTcpServer(server);
    return 0;
}