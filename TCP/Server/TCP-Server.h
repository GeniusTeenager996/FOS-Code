#ifndef TCP_SERVER_H
#define TCP_SERVER_H

#include <stdbool.h>
#include <stdint.h>

typedef void (*TcpClientMessageCallback)
             (const uint8_t *message, int length, void *userData);


typedef struct
{
    int serverFd;                       // 服务器套接字
    int clientFd;                       // 当前连接的客户端套接字（-1 表示无连接）
    char clientIP[16];                  // 客户端IP
    uint16_t clientPort;                // 客户端端口号
    TcpClientMessageCallback callback;  // 客户端消息回调函数
    void *userData;                     // 客户端消息回调函数参数
} TcpServer;


/**
 * @brief 创建 TCP服务器实例
 *
 * @param ip   要监听的 IP地址（可以为 NULL）
 * @param port 要监听的端口号
 *
 * @return 成功返回服务器实例指针，失败返回 NULL
 */
TcpServer* createTcpServer(const char *ip, uint16_t port);


/**
 * @brief 设置消息回调函数
 *
 * @param server   服务器实例
 * @param callback 消息处理回调函数
 * @param userData 传递给回调的用户数据（可以为 NULL）
 */
void setMessageCallback(TcpServer *server, 
                        TcpClientMessageCallback callback, 
                        void *userData);


/**
 * @brief 接受新的客户端连接
 *
 * @return 新的 clientFd，无新连接返回 -1
 */
int tcpServerAccept(TcpServer *server);


/**
 * @brief 释放服务器资源
 */
void destroyTcpServer(TcpServer* server);

#endif // TCP_SERVER_H