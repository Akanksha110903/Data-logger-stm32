#include "eeprom.h"

//initializ I2C1 for EEPROM
void EEPROM_Init(void){
	I2C1_Init();
}

//for EEPROM write Delay
static void EEPROM_WriteDelay(void)
{
    for (volatile uint32_t i = 0; i < 200000; i++);
}


//function to write the data in EEPROM in given memory address
void EEPROM_Write(uint16_t memaddr,uint8_t *data,uint8_t DataSize){
	 I2C1_Start();
	 I2C1_SendAddress_For_Write(EEPROM_I2C_ADDR);
	 I2C1_SendByte(memaddr >>8);//sending MSB of memaddr
	 I2C1_SendByte(memaddr & 0xFF);//send LSB of memaddr

	 for(uint8_t i=0;i<DataSize;i++){
		 I2C1_SendByte(data[i]);
	 }

	 I2C1_Stop();
	 EEPROM_WriteDelay();
}

//function to write the data from the given memory address
void EEPROM_Read(uint16_t memaddr,uint8_t *data,uint8_t DataSize){

	I2C1_Start();
	I2C1_SendAddress_For_Write(EEPROM_I2C_ADDR);
	I2C1_SendByte(memaddr >>8);//sending MSB of memaddr
    I2C1_SendByte(memaddr & 0xFF);//send LSB of memaddr

    I2C1_Start();
    I2C1_SendAddress_For_Read(EEPROM_I2C_ADDR);

    if(DataSize==1){

    	I2C1_Stop();
    	data[0]=I2C1_ReceiveByte_NACK();

    }else{
          for(uint8_t i=0;i<DataSize;i++){
        	  if(i==(DataSize-1)){
        		  I2C1_Stop();
        		  data[i]=I2C1_ReceiveByte_NACK();


        	  }else{
              data[i]=I2C1_ReceiveByte_ACK();
   	 }
    }

    }
}


