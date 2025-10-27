/*----------------------------------------------------------------------------+
|  File Name:   MS5614-Demo.c
+-----------------------------------------------------------------------------+
|  Description: 
+-----------------------------------------------------------------------------+
|  Date          Author        Describe
|  2025-10-10    yz            
+----------------------------------------------------------------------------*/

#include "MS5614.h"
#include "Log.h"


#include <stdio.h>
#include <endian.h>
#include <stdlib.h>
#include <stdint.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>


void generalInit();
void init();
void execute(uint16_t data);


void generalInit()
{
}


void init()
{
	if (!initMS5614()) {
		printError("Failed to init MS5614\n");
		exit(-1);
	}
}


void execute(uint16_t data)
{
	for (int i = 0; i < 4; i++) {
		if (!setMS5614OutputVoltage(i, 0, 0, data)) {
			printError("Failed to set MS5614 output voltage\n");
			exit(-1);
		}
	}
}


int main(int argc, char **argv)
{
	if (argc != 2) {
		printf("Usage: %s <dacValue>\n", argv[0]);
		exit(-1);
	}

	uint16_t dacValue = atoi(argv[1]);
	printf("dacValue =  %d\n", dacValue);
	printf("voltage = %.2lfV\n", (dacValue / 4095.0 * 2.48));


    generalInit();
    init();
    execute(dacValue);
}