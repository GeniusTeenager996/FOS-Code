#include "Master-Packet.h"

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <endian.h>


uint32_t* createMasterPacket(uint32_t command, uint32_t *data, int dataCount)
{
    uint32_t *packet = (uint32_t*)malloc(MASTER_PACKET_PREFIX_SIZE + 
                                         sizeof(uint32_t) * dataCount);
    if (packet == NULL)  return NULL;

    packet[0] = htobe32(MASTER_PACKET_HEADER);
    packet[1] = htobe32(command);
    packet[2] = htobe32(dataCount * sizeof(uint32_t));


    if (dataCount == 0)  return packet;

    if (data == NULL) {
        free(packet);
        return NULL;
    }

    for (int i = 0; i < dataCount; i++) {
        packet[i + 3] = htobe32(data[i]);
    }

    return packet;
}


int getMasterPacketSize(uint32_t *packet)
{
    if (packet == NULL)  return 0;
    return MASTER_PACKET_PREFIX_SIZE + be32toh(packet[2]);
}


uint32_t* getMasterPacketData(uint32_t *packet)
{
    if (packet == NULL)  return NULL;
    if (getMasterPacketSize(packet) == 0)  return NULL;
    return packet + 3;
}


void printMasterPacket(uint32_t *packet)
{
    if (packet == NULL)  return;
    printf("header: 0x%08x\n", packet[0]);
    printf("command: 0x%08x\n", packet[1]);
    printf("dataCount: %d\n", be32toh(packet[2]) / sizeof(uint32_t));
    // if (packet[2] == 0)  return;

    for (int i = 0; i < 10; i++) {
        printf("data[%d]: 0x%08x\n", i, be32toh(packet[i + 3]));
    }
    printf("\n");
}