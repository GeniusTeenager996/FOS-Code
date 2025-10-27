#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>

#include "TCP-Client.h"

int main(int argc, char *argv[])
{
    if (argc != 3) {
        printf("Usage: %s <IP> <Port>\n", argv[0]);
        return -1;
    }

    TcpClient *client = createTcpClient(NULL);

    if (!tcpClientConnect(client, argv[1], atoi(argv[2]))) {
        fprintf(stderr, "Failed to Connect\n");
        return -1;
    }

    uint8_t buffer[1024];
    
    // 生成随机数
    int fd = open("/dev/urandom", O_RDONLY);
    read(fd, buffer, 16);
    close(fd);

    // 发送随机数
    int n = write(client->clientFd, buffer, 16);
    if (n != 16) {
        fprintf(stderr, "Failed to Send Data\n");
        return -1;
    }


    destroyTcpClient(client);
    return 0;
}