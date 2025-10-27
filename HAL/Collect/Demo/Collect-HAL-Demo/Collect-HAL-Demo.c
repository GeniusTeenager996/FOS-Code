/*----------------------------------------------------------------------------+
|  File Name:   Collect-HAL-Demo.c
+-----------------------------------------------------------------------------+
|  Description: 
+-----------------------------------------------------------------------------+
|  Date          Author         Describe
|  2025-10-15    yz            
+----------------------------------------------------------------------------*/
#include "Collect-HAL.h"
#include "TCP-Server.h"

#include <endian.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/poll.h>
#include <time.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <poll.h>
#include <pthread.h>

#include "Master-Packet.h"
#include "Temperature-Service.h"


TcpServer *server = NULL;
int serverPort = 12345;


void generalInit();
void init();
void execute();


void generalInit()
{
    /* 初始化 TCP服务器 */
    server = createTcpServer(NULL, serverPort);
    tcpServerAccept(server);
}


void init()
{
    generalInit();

    initCollectHAL();
}


bool isCollect = false;
uint32_t dataNumber = 0;


void* processDataThread(void* arg)
{
    uint32_t triggerNumber = *(uint32_t*)arg;
    uint32_t collectNumber = *(uint32_t*)(arg + 4);

    printf("triggerNumber: %d\n", triggerNumber);
    printf("collectNumber: %d\n", collectNumber);

    int i = 1;
    while(isCollect) {
        printf("i = %d\n\n", i);

        int data[3 * collectNumber];
        if (getCollectData(data, 2 * collectNumber, -1) < 0) {
            isCollect = false;
            printf("i = %d\n", i);
            return NULL;
        }

        // 打印前 5 个数据
        // for (int j = 0; j < 5; j++) {
        //     printf("data[%d] = %d 0x%08x\n", j + 1, data[j], data[j]);
        // }
        // printf("\n");

        // 打印后 5 个数据
        // for (int j = 2 * collectNumber - 1 - 5; j < 2 * collectNumber; j++) {
        //     printf("0x%08x\n", data[j]);
        // }

        /* 计算平均值 */
        for (int j = 0; j < 2 * collectNumber; j++) {
            data[j] /= (int)triggerNumber;
        }

        float result[collectNumber];
        uint32_t resultCount = 0;
        resultCount = computeTemperature((int*)data, collectNumber, result);


        int x[collectNumber];
        for (int j = 0; j < resultCount; j++) {
            x[j] = result[j] * 1000000;
        }

        memcpy(data + 2 * collectNumber, x, (resultCount) * sizeof(int));

        uint32_t *packet;
        packet = createMasterPacket(MASTER_PACKET_START_COLLECT_COMMAND, 
                                    (uint32_t*)data, 
                                    2 * collectNumber + resultCount);
        printf("packet size: %d\n", getMasterPacketSize(packet));



        /* 发送数据给上位机 */
        int bytes = write(server->clientFd, 
                          packet, 
                          getMasterPacketSize(packet));
        printf("send bytes: %d\n", bytes);

        i++;
    }
    printf("count = %d\n", i + 1);

    return NULL;
}


void execute()
{
    struct pollfd pfd;
    pfd.fd = server->clientFd;
    pfd.events = POLLIN;

    int timeout = 500;
    while (1) {
        int status = poll(&pfd, 1, timeout);
        if (status < 0) {
            printf("poll error");
            break;
        }

        if (pfd.revents & POLLIN) {
            uint32_t buffer[8];
            int recvBytes = read(server->clientFd, buffer, sizeof(buffer));
            if (recvBytes <= MASTER_PACKET_PREFIX_SIZE)  continue;
            uint32_t header = be32toh(buffer[0]);
            uint32_t command = be32toh(buffer[1]);
            uint32_t dataLength = be32toh(buffer[2]);

            if (header != MASTER_PACKET_HEADER)  continue;
            if (dataLength != recvBytes - MASTER_PACKET_PREFIX_SIZE)  continue;

            if (command == MASTER_PACKET_START_COLLECT_COMMAND) {
                uint32_t triggerNumber;
                uint32_t collectNumber;
                uint32_t ttlFrequency;
                uint32_t ttlPulseWidth;
                uint32_t ttlTransmitEnable;

                triggerNumber  = be32toh(buffer[3]);
                collectNumber  = be32toh(buffer[4]);
                ttlFrequency      = be32toh(buffer[5]);
                ttlPulseWidth     = be32toh(buffer[6]);
                ttlTransmitEnable = be32toh(buffer[7]);

                printf("triggerNumber: %d\n", triggerNumber);
                printf("collectNumber: %d\n", collectNumber);
                printf("ttlFrequency: %d\n", ttlFrequency);
                printf("ttlPulseWidth: %d\n", ttlPulseWidth);
                printf("ttlTransmitEnable: %d\n", ttlTransmitEnable);

                setCollectParameter(triggerNumber, 
                                    collectNumber, 
                                    ttlFrequency, 
                                    ttlPulseWidth, 
                                    ttlTransmitEnable);

                startCollectData();

                /* 创建分离线程 */
                isCollect = true;
                pthread_attr_t attribute;
                pthread_attr_init(&attribute);
                pthread_attr_setdetachstate(&attribute, PTHREAD_CREATE_DETACHED);

                pthread_t threadId = 0;
                uint32_t arg[2] = {triggerNumber, collectNumber};
                pthread_create(&threadId, &attribute, processDataThread, arg);

            } else if (command == MASTER_PACKET_STOP_COLLECT_COMMAND) {
                isCollect = false;
                stopCollectData();

                uint32_t data = 1;
                uint32_t *packet = createMasterPacket(MASTER_PACKET_STOP_COLLECT_COMMAND, &data, sizeof(data));
                int bytes = write(server->clientFd, packet, getMasterPacketSize(packet));
                printf("send bytes: %d\n", bytes);
            }


            printf("\n");
        }
    }
}


int main()
{
    init();
    execute();

    // dualChannel();

    // singleExecute();
    return 0;
}