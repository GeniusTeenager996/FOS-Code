#include "MS5614.h"
#include "Log.h"

#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <pthread.h>
#include <errno.h>

struct MS5614 {
    int fd;                     // 设备文件描述符
    pthread_mutex_t mutex;      // 设备访问互斥锁
    bool isInitialized;         // 初始化状态标志
};

static MS5614 *instance = NULL;
static pthread_mutex_t singletonMutex = PTHREAD_MUTEX_INITIALIZER;


bool initMS5614()
{
    if (instance == NULL) {
        pthread_mutex_lock(&singletonMutex);
        if (instance == NULL) {
            instance = (MS5614*)malloc(sizeof(MS5614));
            if (instance == NULL) {
                printError("Failed to allocate memory for MS5614 instance\n");
                pthread_mutex_unlock(&singletonMutex);
                return false;
            }

            /* 初始化实例 */
            instance->fd = -1;
            instance->isInitialized = false;
            pthread_mutex_init(&instance->mutex, NULL);

            /* 打开设备 */
            instance->fd = open(MS5614_DEVICE_PATH, O_WRONLY);
            if (instance->fd < 0) {
                printError("Failed to open MS5614 device\n");
                free(instance);
                instance = NULL;
                pthread_mutex_unlock(&singletonMutex);
                return false;
            }

            instance->isInitialized = true;
        }

    }

    return true;
}


void destroyMS5614()
{
    if (instance != NULL) {
        pthread_mutex_lock(&singletonMutex);
        if (instance != NULL) {
            if (instance->fd >= 0) {
                close(instance->fd);
            }
            pthread_mutex_destroy(&instance->mutex);
            free(instance);
            instance = NULL;
        }
        pthread_mutex_unlock(&singletonMutex);
    }
}


/**
 * @brief 设置输出电压
 * @param channel      通道号, 0-3
 * @param powerControl 功耗控制, 1: 关断模式, 0: 正常工作模式
 * @param speedControl 速率控制, 1: 快速模式, 0: 慢速模式
 * @param data         输出电压值, 0-4095
 */
bool setMS5614OutputVoltage(uint8_t channel, 
                            bool powerControl, 
                            bool speedControl, 
                            uint16_t data)
{
    if (instance == NULL || !instance->isInitialized) {
        printError("MS5614 is not initialized\n");
        return false;
    }

    if (channel > 3) {
        printError("Invalid channel number\n");
        return false;
    }

    if (data > 4095) {
        printError("Invalid DAC value\n");
        return false;
    }

    uint8_t buffer[2];
    buffer[0] = (channel << 6) | 
                (powerControl << 5) | 
                (speedControl << 4) | 
                (data >> 8);
    buffer[1] = data & 0xFF;

    pthread_mutex_lock(&instance->mutex);
    if (write(instance->fd, buffer, 2) != 2) {
        printDebug("fd: %d\n", instance->fd);
        printError("Failed to write to MS5614 device: %s\n", strerror(errno));
        pthread_mutex_unlock(&instance->mutex);
        return false;
    }
    pthread_mutex_unlock(&instance->mutex);

    return true;
}