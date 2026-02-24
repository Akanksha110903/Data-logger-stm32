#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "usart.h"
#include "cli.h"
#include "logger.h"
#include "config.h"
#include "adc.h"

volatile char cmdBuf[CMD_BUF_SIZE];
volatile uint8_t cmdIndex = 0;
char txBuf[64];


void CLI_ParseCommand(char *cmd)
{
	char msg[128];
	float tem;
    if (strcmp(cmd, "GET STATUS") == 0)
    {
    	xSemaphoreTake(sensorMutex, portMAX_DELAY);//mutex take
    	tem = g_sensorData.temperature; //copy temperature from common buffer to local variable
    	xSemaphoreGive(sensorMutex); //mutex give
    	snprintf(msg, sizeof(msg), "CPU Temperature %.2f\r\n",tem); //add the data into message buffer
    	xQueueSend(printQueue,msg,portMAX_DELAY);//send the message buffer to print_task
    	snprintf(msg, sizeof(msg), "STATUS OK!\r\n");//add the message into message buffer
    	xQueueSend(printQueue,msg,portMAX_DELAY);//send the message buffer to print_task
    	print_menu();//print the command menu


    }
    else if (strncmp(cmd, "SET ALARM ", 10) == 0)
    {
        int value = atoi(&cmd[10]);

        //notify the config_task to save the alarm value
        xTaskNotify(config_handle,(uint32_t)value,eSetValueWithOverwrite);




    }
    else if (strcmp(cmd, "READ FILE") == 0)
    {

        snprintf(msg, sizeof(msg), "------READING FILE------\r\n");
        xQueueSend(printQueue,msg,portMAX_DELAY);//send the message to print_task
    	xTaskNotifyGive(log_handle);//notify logger_task for file read



    }
    else
    {
    	//send the unknown command message to the  print_task
    	snprintf(msg, sizeof(msg), "UNKNOWN COMMAND\r\n");
    	xQueueSend(printQueue,msg,portMAX_DELAY);//send the message to print_task
    	print_menu();//print command menu

    }
}

void print_menu(void)
{
    char msg[128];

    snprintf(msg, sizeof(msg),
             "\r\n-------- MENU --------\r\n");
    xQueueSend(printQueue, msg, portMAX_DELAY);//send the message data to print_task

    snprintf(msg, sizeof(msg),
             "GET STATUS\r\n");
    xQueueSend(printQueue, msg, portMAX_DELAY);

    snprintf(msg, sizeof(msg),
             "SET ALARM <value>\r\n");
    xQueueSend(printQueue, msg, portMAX_DELAY);

    snprintf(msg, sizeof(msg),
             "READ FILE\r\n");
    xQueueSend(printQueue, msg, portMAX_DELAY);

    snprintf(msg, sizeof(msg),
             "----------------------\r\n");
    xQueueSend(printQueue, msg, portMAX_DELAY);
}
