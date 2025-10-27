#ifndef TEMPERATURE_SERVICE_H
#define TEMPERATURE_SERVICE_H

#include <stdint.h>

#define RELATIVE_VOLTAGE_DATA_COUNT 50



int computeTemperature(int data[], uint32_t dataCount, float result[]);


#endif // TEMPERATURE_SERVICE_H