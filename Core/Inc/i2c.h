#include "stm32f4xx_ll_bus.h"
#include "stm32f4xx_ll_gpio.h"
#include "stm32f4xx_ll_i2c.h"

void I2C1_Init(void);
void I2C1_Start(void);
void I2C1_Stop(void);
void I2C1_SendAddress_For_Write(uint8_t addr);
void I2C1_SendAddress_For_Read(uint8_t addr);
void I2C1_SendByte(uint8_t data);
uint8_t I2C1_ReceiveByte_ACK(void);
uint8_t I2C1_ReceiveByte_NACK(void);
