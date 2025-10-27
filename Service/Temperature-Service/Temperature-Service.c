#include "Temperature-Service.h"
#include <stdio.h>
#include <stdlib.h>


/*
 *
 * return 
 */
static uint32_t computeRelativeVoltage(int data[], uint32_t dataCount, 
                                       int *voltage)
{
    // int sum = data[0];
    // int i;
    // printf("data[0] = %d\n", data[0]);
    // for (i = 1; i < dataCount; i++) {
    //     // printf("data[%d] = %d\n", i, data[i]);
    //     if (abs(data[i] - data[0]) <= 5)
    //         sum += data[i];
    //     else
    //         break;
    // }

    // printf("sum = %d\n", sum);
    // printf("i = %d\n", i);

    // *voltage = sum / i;
    // printf("voltage = %d\n", *voltage);


    // return i;


    int sum = 0;
    for (int i = 3000; i < 3100; i++) {
        sum += data[i];
    }
    *voltage = sum / (3100 - 3000);
    printf("voltage = %d\n", *voltage);

    return 0;
}


int computeTemperature(int data[], uint32_t dataCount, float result[])
{
    int *data1 = data;              // 通道1电压数据
    int *data2 = data + dataCount;  // 通道2电压数据

    int relativeVoltage1, relativeVoltage2;

    int i = computeRelativeVoltage(data1, dataCount, &relativeVoltage1);
    int j = computeRelativeVoltage(data2, dataCount, &relativeVoltage2);

    // printf("channel1 index = %d, channel2 index = %d\n", i, j);
    printf("voltage1 = %d, voltage2 = %d\n", relativeVoltage1, relativeVoltage2);

    uint32_t resultCount = 0;
    j = 0;
    for(i = 100; i < 1065; i++) {
        printf("%d\n", data2[i]);
    // for(i = 100; i < dataCount; i++) {
    // for(i = 0; i < dataCount; i++) {
        // printf("relativeVoltage1 = %d\n", relativeVoltage1);
        // printf("data1[%d] = %d\n", i + 1, data1[i]);

        // printf("relativeVoltage2 = %d\n", relativeVoltage2);
        // printf("data2[%d] = %d\n", i + 1, data2[i]);

        // if (data2[i] - relativeVoltage2 <= -100)  break;
        // if (data1[i] - relativeVoltage1 <= -100)  break;
        // if (abs(data1[i] - relativeVoltage1) <= 5)  continue;
        // if (abs(data2[i] - relativeVoltage2) <= 5)  continue;

        result[resultCount++] = (float)(data1[i] - relativeVoltage1) / (float)(data2[i] - relativeVoltage2);
        // result[resultCount++] = (float)(data2[i] - relativeVoltage2) / (float)(data1[i] - relativeVoltage1);
        // result[j] = (float)data1[i] / relativeVoltage1 - (float)data2[i] / relativeVoltage2;
        // result[j] = (result[j] - 0.36) / (j + 1);
        // printf("result[%d] = %f\n", j, result[j]);
        j++;
    }

    resultCount = j;
    printf("resultCount = %d\n", resultCount);
    // for (int i = resultCount - 100; i < resultCount; i++)
        // printf("result[%d] = %f\n", i + 1, result[i]);


    return resultCount;
}


/*
 *
 * return 结果数量
 */
// int computeTemperature(int data[], uint32_t dataCount, int result[])
// {
//     int *data1 = data;              // 通道1 数据
//     int *data2 = data + dataCount;  // 通道2 数据
//     dataCount /= 2;

//     int relativeVoltage1 = 0;
//     int relativeVoltage2 = 0;

//     for (int i = 0; i < RELATIVE_VOLTAGE_DATA_COUNT; i++) {
//         relativeVoltage1 += data1[i];
//         relativeVoltage2 += data2[i];
//     }

//     relativeVoltage1 /= RELATIVE_VOLTAGE_DATA_COUNT;
//     relativeVoltage2 /= RELATIVE_VOLTAGE_DATA_COUNT;


//     int i = computeRelativeVoltage(data1, dataCount, &relativeVoltage1);
//     int j = computeRelativeVoltage(data2, dataCount, &relativeVoltage2);

//     printf("channel1 index = %d, channel2 index = %d\n", i, j);
//     printf("voltage1 = %d, voltage2 = %d\n", relativeVoltage1, relativeVoltage2);

//     uint32_t resultCount = 0;
//     for(; i < dataCount; i++) {
//         if (data1[i] - relativeVoltage1 <= 10 && 
//             data1[i] - relativeVoltage1 >= -10)  continue;
//         if (data2[i] - relativeVoltage2 <= 10 && 
//             data2[i] - relativeVoltage2 >= -10)  continue;

//         result[resultCount++] = (float)data1[i] / relativeVoltage1 - (float)data2[i] / relativeVoltage2;
//         // printf("result[%d] = %f\n", resultCount-1, result[resultCount-1]);
//     }

//     return resultCount;
// }



