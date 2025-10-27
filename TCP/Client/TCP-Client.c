#include "TCP-Client.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <errno.h>

#include "Log.h"

/**
 * @brief 创建 TCP客户端实例
 * @param clientIP  要绑定的 IP 地址（可以为 NULL）
 *
 * @return 成功返回客户端实例指针，失败返回 NULL
 */
TcpClient* createTcpClient(const char *clientIP)
{
    TcpClient *client = (TcpClient*)calloc(1, sizeof(TcpClient));
    if (!client)  return NULL;

    /* 1. 创建客户端的 socket */
    client->clientFd = socket(AF_INET, SOCK_STREAM, 0);
    if (client->clientFd < 0) {
        printError("Failed to create socket: %s\n", strerror(errno));
        free(client);
        return NULL;
    }

    /* 2. 绑定 IP地址和端口 */
    if (clientIP) {
        struct sockaddr_in clientAddress;
        memset(&clientAddress, 0, sizeof(clientAddress));
        clientAddress.sin_family = AF_INET;
        clientAddress.sin_port = 0;  // 系统自动分配端口
        clientAddress.sin_addr.s_addr = inet_addr(clientIP);  // 客户端源 IP地址

        int status = bind(client->clientFd, 
                          (struct sockaddr*)&clientAddress, 
                          sizeof(clientAddress));
        if (status < 0) {
            printError("Failed to bind client IP: %s\n", strerror(errno));
            close(client->clientFd);
            free(client);
            return NULL;
        }

        strncpy(client->clientIP, clientIP, sizeof(client->clientIP) - 1);
    }

    return client;
}


/**
 * @brief 连接到服务端
 *
 * @param client     客户端实例指针
 * @param serverIP   服务端 IP 地址
 * @param serverPort 服务端端口号
 */
bool tcpClientConnect(TcpClient *client, 
                      const char *serverIP, uint16_t serverPort) {
    if (client->clientFd < 0) return false;
    if (serverIP == NULL || 
        strlen(serverIP) >= sizeof(client->serverIP)) return false;

    strncpy(client->serverIP, serverIP, sizeof(client->serverIP) - 1);
    client->serverIP[sizeof(client->serverIP) - 1] = '\0';
    client->serverPort = serverPort;

    /* 向服务器发起连接请求 */
    struct sockaddr_in serverAddress;
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(client->serverPort);

    struct hostent *host;  // 用于存放服务端 IP地址（大端序）的结构体的指针
    // 把域名/主机名/字符串格式的IP转换成结构体
    host = gethostbyname(client->serverIP);
    if (!host) {
        // herror("gethostbyname");
        printError("Failed to gethostbyname: %s\n", hstrerror(h_errno));
        return false;
    }
    memcpy(&serverAddress.sin_addr, host->h_addr, host->h_length);

    // 连接服务器
    int status = connect(client->clientFd, 
                         (struct sockaddr*)&serverAddress, 
                         sizeof(serverAddress));
    if (status < 0) {
        printError("Failed to connect to %s:%d: %s\n", 
                   client->serverIP, client->serverPort, strerror(errno));

        return false;
    }

    // 获取本地端口号
    struct sockaddr_in clientAddress;
    socklen_t clientAddressLen = sizeof(clientAddress);
    getsockname(client->clientFd, 
                (struct sockaddr*)&clientAddress, 
                &clientAddressLen);
    client->clientPort = ntohs(clientAddress.sin_port);

    return true;
}

/**
 * @brief 释放客户端资源
 */
void destroyTcpClient(TcpClient *client)
{
    if (!client) return;
    if (client->clientFd != -1)  close(client->clientFd);
    free(client);
}