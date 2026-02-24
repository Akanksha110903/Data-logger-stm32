
#include "FreeRTOS.h"
#include "task.h"
#include "spi_dma.h"
#include "logger.h"
#include "adc.h"
#include "cli.h"
#include "config.h"
#include "usart.h"


void Accelerometer_sensor_task(void* parameters);
void Temperature_sensor_task(void* parameters);
void Voltage_measure_task(void* parameters);
void Logging_task(void* parameters);
void CLI_task(void* parameters);
void Print_task(void* parameters);
void Menu_task(void* parameters);
void Config_task(void* parameters);
