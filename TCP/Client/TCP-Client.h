#ifndef TCP_CLIENT_H
#define TCP_CLIENT_H

#include <stdbool.h>
#include <stdint.h>

typedef struct
{
    int clientFd;
    char serverIP[16];
    char clientIP[16];
    uint16_t serverPort;
    uint16_t clientPort;
} TcpClient;

/**
 * @brief 创建 TCP客户端实例
 * @param clientIP  要绑定的 IP 地址（可以为 NULL）
 *
 * @return 成功返回客户端实例指针，失败返回 NULL
 */
TcpClient* createTcpClient(const char *clientIP);


/**
 * @brief 连接到服务端
 *
 * @param client     客户端实例指针
 * @param serverIP   服务端 IP 地址
 * @param serverPort 服务端端口号
 */
bool tcpClientConnect(TcpClient *client, 
                      const char *serverIP, uint16_t serverPort);

/**
 * @brief 释放客户端资源
 */
void destroyTcpClient(TcpClient *client);


#endif // TCP_CLIENT_H