#ifndef MEMORY_CONTROLLER_H
#define MEMORY_CONTROLLER_H


#define MEMORY_ERROR  0xF1000000

// 基础内存错误 (0x01 - 0x0F)
#define ALLOCATE_MEMORY_FAILURE (MEMORY_ERROR | 0x00000001) // 0xF1000001

// 设备内存错误 (0x10 - 0x1F)
#define OPEN_DEVMEM_FAILURE (MEMORY_ERROR | 0x00000010) // 0xF1000010
#define MAP_DEVMEM_FAILURE  (MEMORY_ERROR | 0x00000011) // 0xF1000011


#include <stdint.h>


int readMemory(uint32_t address, uint32_t data[], uint32_t count);
int writeMemory(uint32_t address, uint32_t data[], int count);

#endif