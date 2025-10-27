#ifndef COLLECT_HAL_H
#define COLLECT_HAL_H

#include <stdbool.h>
#include <stdint.h>

#define FPGA_COMMAND_READ_ADDRESS  0x40000000
#define FPGA_COMMAND_WRITE_ADDRESS 0x40013880

bool initCollectHAL();
void destroyCollectHAL();


int setCollectParameter(uint32_t triggerNumber, 
                        uint32_t collectNumber, 
                        uint32_t ttlFrequency, 
                        uint32_t ttlPulseWidth, 
                        uint32_t ttlTransmitEnable);
int startCollectData();
int stopCollectData();
int getCollectData(int data[], uint32_t dataCount, int timeout);


#endif // COLLECT_HAL_H