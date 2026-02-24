#include <spi_sd.h>
#include "stm32f4xx_ll_bus.h"

uint8_t cmd0[] = {0x40, 0, 0, 0, 0, 0x95};//command 0
uint8_t cmd8[]={0x48,0x00,0x00,0x01,0xAA,0x87};//command 8
uint8_t cmd55[] = {0x77,0,0,0,0,0x65}; //command 55
uint8_t cmd41[] = {0x69,0x40,0,0,0,0x77};//command 41
uint8_t cmd58[6] = {0x7A,0,0,0,0,0xFF};//command 58
volatile uint32_t sysTickMs = 0;



/*function to initialize the MISO and CLK pin for SPI2 */
void SPI2_GPIO_Init_PortB(void)
{
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOB);
    LL_GPIO_InitTypeDef gpio = {0};

    gpio.Pin        = LL_GPIO_PIN_13 | LL_GPIO_PIN_15;
    gpio.Mode       = LL_GPIO_MODE_ALTERNATE;
    gpio.Speed      = LL_GPIO_SPEED_FREQ_VERY_HIGH;
    gpio.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
    gpio.Pull       = LL_GPIO_PULL_NO;
    gpio.Alternate  = LL_GPIO_AF_5;

    LL_GPIO_Init(GPIOB, &gpio);
}

/*function to initialize the MOSI for SPI2*/
void SPI2_GPIO_Init_MISO(void)
{
	LL_AHB1_GRP1_EnableClock(LL_AHB1_GRP1_PERIPH_GPIOC);

    LL_GPIO_InitTypeDef gpio = {0};

    gpio.Pin        = LL_GPIO_PIN_2;
    gpio.Mode       = LL_GPIO_MODE_ALTERNATE;
    gpio.Speed      = LL_GPIO_SPEED_FREQ_VERY_HIGH;
    gpio.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
    gpio.Pull       = LL_GPIO_PULL_UP;
    gpio.Alternate  = LL_GPIO_AF_5;

    LL_GPIO_Init(GPIOC, &gpio);
}

/*function to initialize the CS pin for SPI2*/
void SD_CS_GPIO_Init(void)
{
    LL_GPIO_InitTypeDef gpio = {0};

    gpio.Pin        = SD_CS_PIN;
    gpio.Mode       = LL_GPIO_MODE_OUTPUT;
    gpio.Speed      = LL_GPIO_SPEED_FREQ_VERY_HIGH;
    gpio.OutputType = LL_GPIO_OUTPUT_PUSHPULL;
    gpio.Pull       = LL_GPIO_PULL_UP;

    LL_GPIO_Init(SD_CS_PORT, &gpio);

    LL_GPIO_SetOutputPin(SD_CS_PORT, SD_CS_PIN); // CS HIGH
}

/*function to initialize the the SPI2*/
void SPI_SD_Init(void)
{   SPI2_GPIO_Init_PortB();   // SCK, MOSI
    SPI2_GPIO_Init_MISO();    // MISO
    SD_CS_GPIO_Init();        // CS
    LL_APB1_GRP1_EnableClock(LL_APB1_GRP1_PERIPH_SPI2);

    LL_SPI_SetTransferDirection(SPI2, LL_SPI_FULL_DUPLEX);
    LL_SPI_SetClockPolarity(SPI2, LL_SPI_POLARITY_LOW);
    LL_SPI_SetClockPhase(SPI2, LL_SPI_PHASE_1EDGE);

    LL_SPI_SetBaudRatePrescaler(SPI2,
        LL_SPI_BAUDRATEPRESCALER_DIV256);

    LL_SPI_SetDataWidth(SPI2, LL_SPI_DATAWIDTH_8BIT);
    LL_SPI_SetNSSMode(SPI2, LL_SPI_NSS_SOFT);
    LL_SPI_SetMode(SPI2, LL_SPI_MODE_MASTER);

    LL_SPI_Enable(SPI2);
}

/*function to make CS pin low*/
void SD_CS_LOW(void)
{
    LL_GPIO_ResetOutputPin(SD_CS_PORT, SD_CS_PIN);
}

/*function to make CS high*/
void SD_CS_HIGH(void)
{
    LL_GPIO_SetOutputPin(SD_CS_PORT, SD_CS_PIN);
}
void delay_ms(uint32_t ms)
{
    uint32_t start = sysTickMs;
    while ((sysTickMs - start) < ms)
    {
        // wait
    }
}


/*function to transmit and receive the byte data*/
uint8_t SPI_TxRx(uint8_t data)
{
    while (!LL_SPI_IsActiveFlag_TXE(SPI2));
    LL_SPI_TransmitData8(SPI2, data);

    while (!LL_SPI_IsActiveFlag_RXNE(SPI2));
    return LL_SPI_ReceiveData8(SPI2);
}

/*function to send 10 byte dummy data to get the clock to SPI slave*/
void SD_SendDummyClocks(void)
{
    SD_CS_HIGH();
    for (int i = 0; i < 10; i++)
        SPI_TxRx(0xFF);
}

/*function to send the CMD0 and return the response of the  SD card*/
uint8_t SD_Send_CMD0(void)
{
    uint8_t resp;

    SD_CS_LOW();
    SPI_TxRx(0xFF);
    //send command
    for (int i = 0; i < 6; i++)
        SPI_TxRx(cmd0[i]);

   //get response
    for (int i = 0; i < 10; i++)
    {
        resp = SPI_TxRx(0xFF);
        if (resp == 0x01)
            break;
    }

    SD_CS_HIGH();
    SPI_TxRx(0xFF);

    return resp;
}

/*function to send the CMD8 and return the response of the  SD card*/
uint8_t SD_Send_CMD8(uint8_t *r7){
	uint8_t resp;


	SD_CS_LOW();
	//send command
	SPI_TxRx(0xFF);
	for(int i=0;i<6;i++){
		SPI_TxRx(cmd8[i]);
	}

	//get response
	for(int i=0;i<10;i++){
		resp=SPI_TxRx(0xFF);
		if(resp==0x01)
			break;
	}

	//get response
	for(int i=0;i<4;i++){
			r7[i]=SPI_TxRx(0xFF);

}
	SD_CS_HIGH();
	SPI_TxRx(0xFF);
	return resp;
}

/*function to send the CMD55,CMD41 and return the response of the  SD card*/
uint8_t SD_Send_CMD55_CMD41(void)
{
    uint8_t resp;

    do
    {
        SD_CS_LOW();
        SPI_TxRx(0xFF);
        for (int i = 0; i < 6; i++)
            SPI_TxRx(cmd55[i]);
        SPI_TxRx(0xFF);
        SD_CS_HIGH();

        SPI_TxRx(0xFF);

        SD_CS_LOW();
        SPI_TxRx(0xFF);
        for (int i = 0; i < 6; i++)
            SPI_TxRx(cmd41[i]);

        for (int i = 0; i < 10; i++)
        {
            resp = SPI_TxRx(0xFF);
            if (resp != 0xFF)
                break;
        }
        SD_CS_HIGH();
        SPI_TxRx(0xFF);

    } while (resp == 0x01);   // still idle

    return resp;  // expect 0x00
}

/*/*function to send the CMD58 and return the response of the  SD card*/
uint8_t SD_Send_CMD58(uint8_t *ocr)
{
    uint8_t resp;
    uint8_t cmd58[6] = {0x7A,0,0,0,0,0xFF};

    SD_CS_LOW();
    SPI_TxRx(0xFF);

    for (int i = 0; i < 6; i++)
        SPI_TxRx(cmd58[i]);

    for (int i = 0; i < 10; i++)
    {
        resp = SPI_TxRx(0xFF);
        if (resp == 0x00)
            break;
    }

    for (int i = 0; i < 4; i++)
        ocr[i] = SPI_TxRx(0xFF);

    SD_CS_HIGH();
    SPI_TxRx(0xFF);

    return resp;
}

/*function to initialize the SD card by send set
 * of commands and return respective response*/
uint8_t SD_Init(void)
{
    uint8_t r;
    uint8_t r7[4];
    uint8_t ocr[4];


    SD_CS_HIGH();
    for (int i = 0; i < 10; i++)
        SPI_TxRx(0xFF);   // 80 clocks

    /* 2. CMD0 */
    r = SD_Send_CMD0();
    if (r != 0x01)
        return 1;

    /* 3. CMD8 */
    r = SD_Send_CMD8(r7);
    if (r != 0x01)
        return 2;

    /* 4. ACMD41 */
    r = SD_Send_CMD55_CMD41();
    if (r != 0x00)
        return 3;

    /* 5. CMD58 */
    r = SD_Send_CMD58(ocr);
    if (r != 0x00)
        return 4;

    /* 6. Check SDHC */
    if (!(ocr[0] & 0x40))
        return 5;



    return 0;   // SUCCESS
}

/*function to send CMD17 to read the sector of SD card and
 * receive data in given buffer and return response*/
uint8_t SD_Send_CMD17(uint32_t sector, uint8_t *buf)
{
    uint8_t resp;
    uint8_t token;
    uint8_t cmd17[6] = {
        0x51,                   // CMD17
        (uint8_t)(sector >> 24),
        (uint8_t)(sector >> 16),
        (uint8_t)(sector >> 8),
        (uint8_t)(sector),
        0xFF
    };

    SD_CS_LOW();
    SPI_TxRx(0xFF);

    // Send CMD17
    for (int i = 0; i < 6; i++)
        SPI_TxRx(cmd17[i]);

    // Wait for R1 = 0x00
    for (int i = 0; i < 10; i++)
    {
        resp = SPI_TxRx(0xFF);
        if (resp == 0x00)
            break;
    }

    if (resp != 0x00)
        goto exit;

    // Wait for data token 0xFE
    for (int i = 0; i < 10000; i++)
    {
        token = SPI_TxRx(0xFF);
        if (token == 0xFE)
            break;
    }

    if (token != 0xFE)
    {
        resp = 0xFF;
        goto exit;
    }

    // Read 512 bytes
    for (int i = 0; i < 512; i++)
        buf[i] = SPI_TxRx(0xFF);

    // Discard CRC
    SPI_TxRx(0xFF);
    SPI_TxRx(0xFF);

exit:
    SD_CS_HIGH();
    SPI_TxRx(0xFF);
    return resp;
}

/*function to read the sector by calling CMD17*/
uint8_t SD_Sector_Read(uint32_t sector, uint8_t *buf)
{

    return SD_Send_CMD17(sector, buf);
}

/*function to send the CMD24 to write the data from buffer to
 * SD card and return respective response*/
static uint8_t SD_Send_CMD24(uint32_t sector, const uint8_t *buf)
{
    uint8_t resp;
    uint8_t token;
    uint8_t cmd24[6] = {
        0x58,                   // CMD24
        (uint8_t)(sector >> 24),
        (uint8_t)(sector >> 16),
        (uint8_t)(sector >> 8),
        (uint8_t)(sector),
        0xFF
    };

    SD_CS_LOW();
    SPI_TxRx(0xFF);   // CS gap

    // Send CMD24
    for (int i = 0; i < 6; i++)
        SPI_TxRx(cmd24[i]);

    // Wait for R1 = 0x00
    for (int i = 0; i < 10; i++)
    {
        resp = SPI_TxRx(0xFF);
        if (resp == 0x00)
            break;
    }

    if (resp != 0x00)
        goto exit;

    // Start block token
    SPI_TxRx(0xFF);
    SPI_TxRx(0xFE);

    // Write 512 bytes
    for (int i = 0; i < 512; i++)
        SPI_TxRx(buf[i]);

    // Dummy CRC
    SPI_TxRx(0xFF);
    SPI_TxRx(0xFF);

    // Read data response token
    token = SPI_TxRx(0xFF);
    if ((token & 0x1F) != 0x05)
    {
        resp = 0xFF;
        goto exit;
    }

    // Wait until card is not busy
    while (SPI_TxRx(0xFF) == 0x00);

exit:
    SD_CS_HIGH();
    SPI_TxRx(0xFF);

    return resp;   // 0 = success
}

/*function to write the sector by calling CMD24*/
uint8_t SD_Sector_Write(uint32_t sector, const uint8_t *buf)
{
   return SD_Send_CMD24(sector, buf);
}

