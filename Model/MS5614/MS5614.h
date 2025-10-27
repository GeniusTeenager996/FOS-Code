#ifndef MS5614_H
#define MS5614_H

#include <stdbool.h>
#include <stdint.h>


#define MS5614_DEVICE_PATH "/dev/spidev1.0"

typedef struct MS5614 MS5614;


bool initMS5614();
void destroyMS5614();

/**
 * @brief 设置输出电压
 * @param channel      通道号
 * @param powerControl 功耗控制, 1: 关断模式, 0: 正常工作模式
 * @param speedControl 速率控制, 1: 快速模式, 0: 慢速模式
 * @param data         输出电压值, 0-4095
 */
bool setMS5614OutputVoltage(uint8_t channel, 
                            bool powerControl, 
                            bool speedControl, 
                            uint16_t data);

#endif // MS5614_H