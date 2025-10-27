#include "Memory-Controller.h"

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>

#include "Log.h"


/**
 * @brief 读取内存数据
 * 
 * @param[in]  address 内存地址
 * @param[out] data[]  读取到的数据
 * @param[in]  count   读取 uint32_t数据的数量
 * 
 * @retval > 0 读取到的 uint32_t数据数量
 * @retval = 0 参数错误
 * @retval < 0 读取失败
 */
int readMemory(uint32_t address, uint32_t data[], uint32_t count)
{
    if (data == NULL || count == 0)  return 0;
    
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (fd < 0) {
        printError("Failed to open /dev/mem");
        return OPEN_DEVMEM_FAILURE;
    }


    uint32_t offset = (address & 0x00000FFF) / sizeof(uint32_t);
    address &= 0xFFFFF000;

    // 需要映射的内存大小, 大于等于 count * sizeof(uint32_t)
    uint32_t size = (count + offset) * sizeof(uint32_t);
    uint32_t *base = mmap(NULL, 
                          size, 
                          PROT_READ, 
                          MAP_SHARED, 
                          fd, 
                          address);
    
    if (base == MAP_FAILED) {
        printError("Failed to mmap /dev/mem");
        close(fd);
        return MAP_DEVMEM_FAILURE;
    }

    memcpy(data, base + offset, count * sizeof(uint32_t));

    munmap(base, size);
    close(fd);

    return count;
}


/**
 * @brief 写入内存数据
 * 
 * @param[in]  address 内存地址
 * @param[in]  data[]  写入的数据
 * @param[in]  count   写入 uint32_t数据的数量
 * 
 * @retval > 0 写入的 uint32_t数据数量
 * @retval = 0 参数错误
 * @retval < 0 写入失败
 */
int writeMemory(uint32_t address, uint32_t data[], int count)
{
    if (data == NULL || count == 0) return 0;
    
    int fd = open("/dev/mem", O_RDWR | O_SYNC);
    if (fd < 0) {
        printError("Failed to open /dev/mem");
        return OPEN_DEVMEM_FAILURE;
    }

    uint32_t offset = (address & 0x00000FFF) / sizeof(uint32_t);
    address &= 0xFFFFF000;

    // 需要映射的内存大小, 大于等于 count * sizeof(uint32_t)
    uint32_t size = (count + offset) * sizeof(uint32_t);

    uint32_t *base = mmap(NULL,
                          size,
                          PROT_WRITE,
                          MAP_SHARED, 
                          fd,
                          address);
    if (base == MAP_FAILED) {
        printError("Failed to mmap /dev/mem");
        close(fd);
        return MAP_DEVMEM_FAILURE;
    }
    
    base += offset;
    for (int i = 0; i < count; i++)
        base[i] = data[i];

    munmap(base, size);
    close(fd);

    return count;
}