#ifndef RTOS_HANDLES_H
#define RTOS_HANDLES_H

#include "FreeRTOS.h"
#include "semphr.h"
#include "task.h"



typedef struct
{
    int16_t accel_x;
    int16_t accel_y;
    int16_t accel_z;

    float temperature;
    float voltage;

} sensor_state_t;


extern TaskHandle_t accelero_handle;
extern TaskHandle_t tem_handle;
extern TaskHandle_t volt_handle;
extern TaskHandle_t log_handle;
extern TaskHandle_t cli_handle;
extern TaskHandle_t print_handle;
extern TaskHandle_t config_handle;
extern sensor_state_t g_sensorData;
extern sensor_state_t copy_sensorData;
extern SemaphoreHandle_t sensorMutex;
extern QueueHandle_t printQueue;


#endif
