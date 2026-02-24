#include "stdio.h"
#include "application_task.h"

uint32_t notifyCount;

void Accelerometer_sensor_task(void* parameters)
{
	print_menu();
	while(1)
	{
		notifyCount =ulTaskNotifyTake(pdTRUE,portMAX_DELAY);//wait to get DMA interrupt notification

		xSemaphoreTake(sensorMutex, portMAX_DELAY);//mutextake

		//update the value in sendsor buffer
		g_sensorData.accel_x = raw_x;
		g_sensorData.accel_y = raw_y;
		g_sensorData.accel_z = raw_z;

		xSemaphoreGive(sensorMutex);//mutex give

		vTaskDelay(pdMS_TO_TICKS(10));
	}
}


void Temperature_sensor_task(void* parameters)
{
	while(1)
	{

		xSemaphoreTake(sensorMutex, portMAX_DELAY);//mutextake

		//update the value in sendsor buffer
		g_sensorData.temperature = ADC_To_Temperature();


		xSemaphoreGive(sensorMutex);//mutex give

		vTaskDelay(pdMS_TO_TICKS(10));
	}
}

void Voltage_measure_task(void* parameters)
{
	while(1)
	{
		xSemaphoreTake(sensorMutex, portMAX_DELAY);//mutextake

		//update the value in sendsor buffer
		g_sensorData.voltage = ADC_To_Volt();


		xSemaphoreGive(sensorMutex);//mutex give

		vTaskDelay(pdMS_TO_TICKS(10));
	}

}

void Logging_task(void* parameters)
{
	while(1)
	{
		xSemaphoreTake(sensorMutex, portMAX_DELAY);//mutextake

		//copy the shared buffer
		copy_sensorData = g_sensorData;

		xSemaphoreGive(sensorMutex);//mutex give

		//write the sensor data to SD card;
		log_sensor(copy_sensorData);
		vTaskDelay(pdMS_TO_TICKS(1000));


		//wait to get read file notification
		if(ulTaskNotifyTake(pdTRUE,10)>0)
		{
			Read_mode();//if notification received change to read mode
		}


	}
}

void CLI_task(void* parameters)
{
	while(1)
	{
		while(1)
		{
			//receive notification from uart interrupt
			ulTaskNotifyTake(pdTRUE,portMAX_DELAY);
			//process command
			CLI_ParseCommand((char *)cmdBuf);
		}

	}
}

void Print_task(void* parameters)
{
	char rxBuf[128];
	while(1)
	{
		//receive message to print from task
		xQueueReceive(printQueue, rxBuf, portMAX_DELAY);
		USART3_SendString(rxBuf);


	}
}



void Config_task(void* parameters)
{
	uint32_t receivedValue;
	char msg[128];
	while(1)
	{
		//wait to get notification for config save
		xTaskNotifyWait(0,0,&receivedValue,portMAX_DELAY);

		//update the alarm_threshold value
		g_config.alarm_threshold = (uint16_t)receivedValue;

		//save the value to eeprom
	    Config_Save(&g_config);

	    //send the print message to print_task
	    snprintf(msg, sizeof(msg), "ALARM SET TO: %ld\r\n", receivedValue);
	    xQueueSend(printQueue,msg,portMAX_DELAY);
	    print_menu();

	}
}
