/*----------------------------------------------------------------------------+
|  Description: 与上位机通信的数据包
+----------------------------------------------------------------------------*/

#ifndef MASTER_PACKET_H
#define MASTER_PACKET_H

#include <stdint.h>
#include <stdio.h>

#define MASTER_PACKET_HEADER 0x55AA55AA

#define MASTER_PACKET_START_COLLECT_COMMAND  0x00000001
#define MASTER_PACKET_STOP_COLLECT_COMMAND   0x00000002

#define MASTER_PACKET_PREFIX_SIZE 12


// typedef struct {
//     uint32_t header;
//     uint32_t command;
//     uint32_t dataLength;
//     uint32_t *data;
// } MasterPacket;

uint32_t* createMasterPacket(uint32_t command, uint32_t *data, int dataCount);

int getMasterPacketSize(uint32_t *packet);
uint32_t* getMasterPacketData(uint32_t *packet);

void printMasterPacket(uint32_t *packet);


#endif // MASTER_PACKET_H