#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <spi_sd.h>
#include "logger.h"
#include "cli.h"


//#include "usart.h"
#define LINE_SIZE 80
#define NUM_LINE 10

extern FATFS USERFatFS;
extern char USERPath[4];

static FIL logFile;
static UINT bw;
static UINT rd;

static char logBuf[128];
static char readFileBuf[800];



/*function to intiaze the logging initialize SPI
 * peripherals, RTC and mount and open the file in read and write mode*/
void log_init(void){
	SPI_SD_Init();
	FRESULT fr;
	RTC_LL_Init();
	fr = f_mount(&USERFatFS, USERPath, 1);
	fr=f_open(&logFile, "log.csv", FA_OPEN_APPEND  | FA_READ | FA_WRITE);
}


/*function to send the sensor data along
 *  with time stamp to write in the file*/
void log_sensor(sensor_state_t sensor_data)
{
	FRESULT fr;
    rtc_time_t now;
    RTC_LL_GetTimeDate(&now);

    int len = snprintf(
        logBuf, sizeof(logBuf),
        "20%02d-%02d-%02d %02d:%02d:%02d,"
        "x=%+06d,y=%+06d,z=%+06d,tem=%+08.2f,vol=%+08.2f\r\n",
        now.year, now.month, now.day,
        now.hour, now.min, now.sec,
        sensor_data.accel_x, sensor_data.accel_y,sensor_data.accel_z, sensor_data.temperature, sensor_data.voltage );


    fr = f_write(&logFile, logBuf, len, &bw);
    fr = f_sync(&logFile);

}

/*function to change from writing the file to read the file and
 *  send the read file last ten lines via uart and
 *  then go back to writing the file*/
void Read_mode(void)
{
    FRESULT fr;
    char msg[128];

    snprintf(msg, sizeof(msg), "------FILE START------\r\n");
    xQueueSend(printQueue,msg,portMAX_DELAY);


    // Flush pending writes
    fr = f_sync(&logFile);
    if (fr != FR_OK)
    {
    	snprintf(msg, sizeof(msg), "f_sync failed\r\n");
    	xQueueSend(printQueue,msg,portMAX_DELAY);
        snprintf(msg, sizeof(msg), "------FILE END------\r\n");
        xQueueSend(printQueue,msg,portMAX_DELAY);
    	print_menu();

        return;
    }

    // Go to last 10 lines of the file
    fr = f_lseek(&logFile, f_size(&logFile) - NUM_LINE * LINE_SIZE);
    if (fr != FR_OK)
    {
    	snprintf(msg, sizeof(msg), "f_lseek start failed\r\n");
    	xQueueSend(printQueue,msg,portMAX_DELAY);
        snprintf(msg, sizeof(msg), "------FILE END------\r\n");
        xQueueSend(printQueue,msg,portMAX_DELAY);
    	print_menu();

        return;
    }

    // Read one chunk (820 bytes)
    fr = f_read(&logFile, readFileBuf, 800, &rd);
    if (fr != FR_OK)
    {
    	snprintf(msg, sizeof(msg), "f_read failed\r\n");
    	xQueueSend(printQueue,msg,portMAX_DELAY);
        snprintf(msg, sizeof(msg), "------FILE END------\r\n");
        xQueueSend(printQueue,msg,portMAX_DELAY);
    	print_menu();

        return;
    }

    // Send exactly  bytes over UART

    UINT bytesRemaining = rd;
    UINT offset = 0;

    while(bytesRemaining > 0)
    {
        UINT chunkSize = (bytesRemaining > 127) ? 127 : bytesRemaining;

        memcpy(msg, &readFileBuf[offset], chunkSize);

        msg[chunkSize] = '\0';

        xQueueSend(printQueue, msg, portMAX_DELAY);

        offset += chunkSize;
        bytesRemaining -= chunkSize;
    }

    snprintf(msg, sizeof(msg), "------FILE END------\r\n");
    xQueueSend(printQueue, msg, portMAX_DELAY);

    print_menu();

    // Go back to end for logging
    fr = f_lseek(&logFile, f_size(&logFile));
    if (fr != FR_OK)
    {
    	snprintf(msg, sizeof(msg), "f_lseek end failed\r\n");
    	xQueueSend(printQueue,msg,portMAX_DELAY);
        snprintf(msg, sizeof(msg), "------FILE END------\r\n");
        xQueueSend(printQueue,msg,portMAX_DELAY);
    	print_menu();
        return;
    }
}


/*function to deinitialize the logging
 * the sensor data by closing the file*/
void log_deinit(void)
{

    f_close(&logFile);
}

