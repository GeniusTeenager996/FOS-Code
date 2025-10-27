#include "Interrupt-HAL.h"

#include <stdio.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>

#include "Log.h"

#define CHANNEL_NUMBER 4

int fd[] = {-1, -1, -1, -1};
bool isInitialized = false;


/**
 * @brief 初始化 InterruptHAL单例实例
 * 
 * @note  InterruptHAL 采用单例模式，此初始化函数仅需调用一次
 */
bool initInterruptHAL()
{
    if (isInitialized)  return true;

    char device[64];
    sprintf(device, "/dev/setCollectParameterChannel");
    fd[0] = open(device, O_WRONLY);
    if (fd[0] < 0) {
        printError("Failed to open %s\n", device);
        goto error;
    }

    sprintf(device, "/dev/startCollectDataChannel");
    fd[1] = open(device, O_WRONLY);
    if (fd[1] < 0) {
        printError("Failed to open %s\n", device);
        goto error;
    }

    sprintf(device, "/dev/stopCollectDataChannel");
    fd[2] = open(device, O_WRONLY);
    if (fd[2] < 0) {
        printError("Failed to open %s\n", device);
        goto error;
    }

    sprintf(device, "/dev/getCollectDataChannel");
    fd[3] = open(device, O_RDONLY);
    if (fd[3] < 0) {
        printError("Failed to open %s\n", device);
        goto error;
    }

    isInitialized = true;
    return true;

error:
    destroyInterruptHAL();
    return false;
}


/**
 * @brief 销毁 InterruptHAL单例实例并释放资源
 */
void destroyInterruptHAL()
{
    for (int i = 0; i < CHANNEL_NUMBER; i++) {
        if (fd[i] >= 3) {
            close(fd[i]);
            fd[i] = -1;
        }
    }

    isInitialized = false;
}


/**
 * @brief 向 PL 发送中断信号
 *
 * @param channel 待发送的中断通道
 */
bool sendInterrupt(Channel channel)
{
    if (channel >= 3)  return false;

    uint8_t buffer[1] = {1};

    if (write(fd[channel], buffer, sizeof(buffer)) != 1)
        return false;

    return true;
}


/**
 * @brief 等待 PL 发送的中断信号
 * 
 * @param channel 待等待的中断通道
 * @param timeout 超时时间，单位：ms
 */
bool waitForInterrupt(Channel channel, int timeout)
{
    if (channel != 3)  return false;

    struct pollfd pfd;
    pfd.events = POLLIN;
    pfd.fd = fd[channel];
    int status = poll(&pfd, 1, timeout);
    if (status < 0)  return false;

    /* 收到中断 */
    if (pfd.revents & POLLIN)
        return true;

    return false;
}