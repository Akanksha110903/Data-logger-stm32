#include "stm32f4xx_ll_spi.h"
#include "stm32f4xx_ll_gpio.h"

#define SD_CS_PORT   GPIOB
#define SD_CS_PIN    LL_GPIO_PIN_12

void SPI2_GPIO_Init_PortB(void);
void SPI2_GPIO_Init_MISO(void);
void SD_CS_GPIO_Init(void);
void SPI_SD_Init(void);
void SD_CS_LOW(void);
void delay_ms(uint32_t ms);
uint8_t SPI_TxRx(uint8_t data);
void SD_SendDummyClocks(void);
uint8_t SD_Send_CMD0(void);
uint8_t SD_Send_CMD8(uint8_t *r7);
uint8_t SD_Send_CMD55_CMD41(void);
uint8_t SD_Send_CMD58(uint8_t *ocr);
uint8_t SD_Init(void);
uint8_t SD_Send_CMD17(uint32_t sector, uint8_t *buf);
uint8_t SD_Sector_Read(uint32_t sector, uint8_t *buf);
uint8_t SD_Sector_Write(uint32_t sector, const uint8_t *buf);
