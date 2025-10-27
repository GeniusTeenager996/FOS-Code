#ifndef INTERRUPT_HAL_H
#define INTERRUPT_HAL_H

#include <stdbool.h>

typedef enum {
    setCollectParameterChannel, 
    startCollectDataChannel, 
    stopCollectDataChannel, 
    getCollectDataChannel
} Channel;

/**
 * @brief 初始化 InterruptHAL单例实例
 * 
 * @note  InterruptHAL 采用单例模式，此初始化函数仅需调用一次
 */
bool initInterruptHAL();


/**
 * @brief 销毁 InterruptHAL单例实例并释放资源
 */
void destroyInterruptHAL();


/**
 * @brief 向 PL 发送中断信号
 *
 * @param channel 待发送的中断通道
 */
bool sendInterrupt(Channel channel);


/**
 * @brief 等待 PL 发送的中断信号
 * 
 * @param channel 待等待的中断通道
 * @param timeout 超时时间，单位：ms
 */
bool waitForInterrupt(Channel channel, int timeout);


#endif // INTERRUPT_HAL_H