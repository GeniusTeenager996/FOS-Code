/*----------------------------------------------------------------------------+
|  File Name:   TCP-Server.c
|  Version:     1.0.0
|  Author:      yz
+-----------------------------------------------------------------------------+
|  Description: TCP服务器实现
+-----------------------------------------------------------------------------+
|  Date          Author        Describe
|  2025-09-09    yz            create
+----------------------------------------------------------------------------*/

#include "TCP-Server.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>

/**
 * @brief 创建 TCP服务器实例
 *
 * @param ip   要监听的 IP地址（可以为 NULL）
 * @param port 要监听的端口号
 *
 * @return 成功返回服务器实例指针，失败返回 NULL
 */
TcpServer* createTcpServer(const char *ip, uint16_t port)
{
    TcpServer* server = (TcpServer*)calloc(1, sizeof(TcpServer));
    if (!server)  return NULL;

    /* 1. 创建监听 socket */
    server->serverFd = socket(AF_INET, SOCK_STREAM, 0);
    if (server->serverFd < 0) {
        printf("Failed to create socket: %s\n", strerror(errno));
        free(server);
        return NULL;
    }

    // 设置端口复用
    int option = 1;
    setsockopt(server->serverFd, 
               SOL_SOCKET, 
               SO_REUSEADDR, 
               &option, 
               sizeof(option));

    /* 2. 绑定 IP地址和端口 */
    struct sockaddr_in serverAddress;
    memset(&serverAddress, 0, sizeof(serverAddress));
    serverAddress.sin_family = AF_INET;
    if (ip)  serverAddress.sin_addr.s_addr = inet_addr(ip);
    else     serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(port);

    int status = bind(server->serverFd, 
                      (struct sockaddr*)&serverAddress, 
                      sizeof(serverAddress));
    if (status < 0) {
        printf("Failed to bind socket: %s\n", strerror(errno));
        close(server->serverFd);
        free(server);
        return NULL;
    }

    /* 3. 监听连接 */
    if (listen(server->serverFd, 1) < 0) {
        printf("Failed to listen: %s\n", strerror(errno));
        close(server->serverFd);
        free(server);
        return NULL;
    }

    server->clientFd = -1;  // 初始无客户端

    return server;
}


/**
 * @brief 设置消息回调函数
 *
 * @param server   服务器实例
 * @param callback 消息处理回调函数
 * @param userData 传递给回调的用户数据（可以为 NULL）
 */
void setMessageCallback(TcpServer *server, 
                        TcpClientMessageCallback callback, 
                        void *userData)
{
    if (!server) return;
    
    server->callback = callback;
    server->userData = userData;
}


/**
 * @brief 接受新的客户端连接
 *
 * @param server 服务器实例
 *
 * @return 新的 clientFd，无新连接返回 -1
 */
int tcpServerAccept(TcpServer *server)
{
    struct sockaddr_in clientAddress;
    socklen_t clientAddressLen = sizeof(clientAddress);
    int clientFd = accept(server->serverFd, 
                          (struct sockaddr*)&clientAddress, &clientAddressLen);
    if (clientFd < 0) {
        printf("Failed to accept: %s\n", strerror(errno));
        return -1;
    }

    server->clientFd = clientFd;
    strncpy(server->clientIP, 
            inet_ntoa(clientAddress.sin_addr), 
            sizeof(server->clientIP) - 1);
    server->clientPort = ntohs(clientAddress.sin_port);

    return clientFd;
}


/**
 * @brief 释放服务器资源
 */
void destroyTcpServer(TcpServer *server)
{
    if (!server) return;
    if (server->clientFd != -1)  close(server->clientFd);
    if (server->serverFd != -1)  close(server->serverFd);
    free(server);
}