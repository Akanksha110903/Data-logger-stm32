#include "i2c.h"

#define EEPROM_I2C_ADDR  0x50


void EEPROM_Init(void);
void EEPROM_Write(uint16_t memaddr,uint8_t *data,uint8_t DataSize);
void EEPROM_Read(uint16_t memaddr,uint8_t *data,uint8_t DataSize);
