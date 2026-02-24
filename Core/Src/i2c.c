#include "i2c.h"
volatile uint8_t flag;\
volatile uint32_t sr1,sr2;
/*function for clock initialization of I2C and gpio pheripherals
 * configuration of GPIO pins and I2C configuration*/
void I2C1_Init(void){
	//clock required for i2c and gpio
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOB);
	LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_I2C1);

	LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_6, LL_GPIO_MODE_ALTERNATE);
	LL_GPIO_SetPinMode(GPIOB, LL_GPIO_PIN_9, LL_GPIO_MODE_ALTERNATE);

	LL_GPIO_SetAFPin_0_7(GPIOB, LL_GPIO_PIN_6, LL_GPIO_AF_4);
	LL_GPIO_SetAFPin_8_15(GPIOB, LL_GPIO_PIN_9, LL_GPIO_AF_4);

	LL_GPIO_SetPinOutputType(GPIOB, LL_GPIO_PIN_6, LL_GPIO_OUTPUT_OPENDRAIN);
	LL_GPIO_SetPinOutputType(GPIOB, LL_GPIO_PIN_9, LL_GPIO_OUTPUT_OPENDRAIN);

	LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_6, LL_GPIO_PULL_UP);
	LL_GPIO_SetPinPull(GPIOB, LL_GPIO_PIN_9, LL_GPIO_PULL_UP);

	LL_GPIO_SetPinSpeed(GPIOB, LL_GPIO_PIN_6, LL_GPIO_SPEED_FREQ_HIGH);
	LL_GPIO_SetPinSpeed(GPIOB, LL_GPIO_PIN_9, LL_GPIO_SPEED_FREQ_HIGH);


	LL_I2C_Disable(I2C1);
	LL_I2C_InitTypeDef I2C_InitStruct = {0};

	    I2C_InitStruct.PeripheralMode  = LL_I2C_MODE_I2C;
	    I2C_InitStruct.ClockSpeed      = 100000;               // 100 kHz
	    I2C_InitStruct.DutyCycle       = LL_I2C_DUTYCYCLE_2;
	    I2C_InitStruct.OwnAddress1     = 0;
	    I2C_InitStruct.TypeAcknowledge = LL_I2C_ACK;
	    I2C_InitStruct.OwnAddrSize     = LL_I2C_OWNADDRESS1_7BIT;

	LL_I2C_Init(I2C1, &I2C_InitStruct);
	LL_I2C_Enable(I2C1);
}

//function for i2c start condition
void I2C1_Start(void){

	LL_I2C_GenerateStartCondition(I2C1);
	while(!LL_I2C_IsActiveFlag_SB(I2C1));

}

//generate stop condition after byte transfer
void I2C1_Stop(void)
{
    LL_I2C_GenerateStopCondition(I2C1);
    LL_I2C_AcknowledgeNextData(I2C1, LL_I2C_ACK);
}


//function to send the slave address for write operation
void I2C1_SendAddress_For_Write(uint8_t addr)
{
    LL_I2C_AcknowledgeNextData(I2C1, LL_I2C_ACK);
    LL_I2C_TransmitData8(I2C1, addr << 1);

    while (!LL_I2C_IsActiveFlag_ADDR(I2C1));
    (void)I2C1->SR1;
    (void)I2C1->SR2;
}


//function to send the slave address for read operation
void I2C1_SendAddress_For_Read(uint8_t addr)
{
    LL_I2C_AcknowledgeNextData(I2C1, LL_I2C_ACK);
    LL_I2C_TransmitData8(I2C1, (addr << 1) | 1);

    while (!LL_I2C_IsActiveFlag_ADDR(I2C1));
    (void)I2C1->SR1;
    (void)I2C1->SR2;
}


//function to send the data byte
void I2C1_SendByte(uint8_t data){
	while(!LL_I2C_IsActiveFlag_TXE(I2C1));
	LL_I2C_TransmitData8(I2C1, data);
	while(!LL_I2C_IsActiveFlag_BTF(I2C1));

}

uint8_t I2C1_ReceiveByte_ACK(void){
	LL_I2C_AcknowledgeNextData(I2C1, LL_I2C_ACK);
	while(!LL_I2C_IsActiveFlag_RXNE(I2C1));
	return LL_I2C_ReceiveData8(I2C1);

}

uint8_t I2C1_ReceiveByte_NACK(void){
	LL_I2C_AcknowledgeNextData(I2C1, LL_I2C_NACK);
	while(!LL_I2C_IsActiveFlag_RXNE(I2C1));
	return LL_I2C_ReceiveData8(I2C1);

}

