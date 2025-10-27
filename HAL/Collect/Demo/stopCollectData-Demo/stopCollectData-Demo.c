/*----------------------------------------------------------------------------+
|  File Name:   stopCollectData-Demo.c
+-----------------------------------------------------------------------------+
|  Description: 
+-----------------------------------------------------------------------------+
|  Date          Author        Describe
|  2025-09-29    yz            
+----------------------------------------------------------------------------*/
#include "Collect-HAL.h"
#include "Log.h"
#include "TCP-Server.h"

#include <stdint.h>
#include <stdio.h>
#include <unistd.h>
#include "Master-Packet.h"

TcpServer *server = NULL;
int serverPort = 8080;


void generalInit();
void init();
void execute();


void generalInit()
{
}


void init()
{

    initCollectHAL();
}


void execute()
{
    stopCollectData();
    destroyCollectHAL();
}


int main()
{
    init();
    execute();
    return 0;
}