#include "Collect-HAL.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <poll.h>

#include "Log.h"
#include "Interrupt-HAL.h"
#include "Memory-Controller.h"


typedef struct {
} CollectHAL;

static CollectHAL *instance = NULL;


/**
 * @brief 初始化 CollectHAL单例实例
 * 
 * @note  CollectHAL 采用单例模式，此初始化函数仅需调用一次
 */
bool initCollectHAL()
{
    if (instance != NULL)  return true;

    if (!initInterruptHAL()) {
        printError("Failed to initialize interrupt HAL\n");
        goto error;
    }

    instance = (CollectHAL*)calloc(1, sizeof(CollectHAL));
    if (instance == NULL) {
        printError("Failed to allocate memory\n");
        goto error;
    }

    return true;

error:
    destroyCollectHAL();
    return false;
}


/**
 * @brief 销毁 CollectHAL单例实例并释放资源
 */
void destroyCollectHAL()
{
    if (instance == NULL) return;
    free(instance);
    instance = NULL;
}


/**
 * @brief 设置采集参数
 * 
 * @param triggerNumber  单次 trigger数量
 * @param collectNumber  单次采集数量
 * @param ttlFrequency      TTL信号频率
 * @param ttlPulseWidth     TTL脉冲宽度
 * @param ttlTransmitEnable TTL发送使能
 *
 * @retval
 */
int setCollectParameter(uint32_t triggerNumber, 
                        uint32_t collectNumber, 
                        uint32_t ttlFrequency, 
                        uint32_t ttlPulseWidth, 
                        uint32_t ttlTransmitEnable)
{
    ttlFrequency = 100000000 / ttlFrequency;
    ttlPulseWidth /= 10;
    uint32_t data[] = {triggerNumber, 
                       collectNumber, 
                       ttlFrequency, 
                       ttlPulseWidth, 
                       ttlTransmitEnable};
    

    int status = writeMemory(FPGA_COMMAND_WRITE_ADDRESS, data, sizeof(data));
    if (status < 0) {
        printError("Failed to write memory\n");
        return status;
    }

    /* 发送中断 */
    if (!sendInterrupt(setCollectParameterChannel)) {
        printError("Failed to send interrupt\n");
        return -1;
    }


    return 0;
}


/**
 * @brief 开始数据采集
 * 
 * @retval
 */
int startCollectData()
{
    /* 发送中断 */
    if (!sendInterrupt(startCollectDataChannel)) {
        printError("Failed to send interrupt\n");
        return -1;
    }


    return 0;
}


/**
 * @brief 停止数据采集
 * 
 * @retval
 */
int stopCollectData()
{
    /* 发送中断 */
    if (!sendInterrupt(stopCollectDataChannel)) {
        printError("Failed to send interrupt\n");
        return -1;
    }

    return 0;
}


/**
 * @brief 获取单次采集数据
 * 
 * @param[out] data[]    采集到的数据
 * @param[in]  dataCount 采集数量
 *
 * @return int 采集到的数据
 */
int getCollectData(int data[], uint32_t dataCount, int timeout)
{
    if (!waitForInterrupt(getCollectDataChannel, timeout))  return -1;
    int status = readMemory(FPGA_COMMAND_READ_ADDRESS, 
                            (uint32_t*)data, 
                            dataCount);

    if (status < 0) {
        printError("Failed to read memory\n");
        return status;
    }

    return dataCount;
}