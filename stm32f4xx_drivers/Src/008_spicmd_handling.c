
#include "stm32f411xx.h"
#include "string.h"
#include "stm32f411xx_spi_driver.h"
/*SCLK -PB 13
 * MOSI-PB 15
 * MISO-PB14
 * NSS-PB 12
 * ALF FN MODE - 5
 */

//Command codes
#define CMD_LED_CTRL           0x50
#define CMD_SENSOR_READ        0x51
#define CMD_LED_READ           0x52
#define CMD_PRINT              0x53
#define CMD_ID_READ            0x54

#define LED_ON                 1
#define LED_OFF                0

// DEFINING ANALOG PINS
#define ANALOG_PIN0            0
#define ANALOG_PIN1            1
#define ANALOG_PIN2            2
#define ANALOG_PIN3            3
#define ANALOG_PIN4            4


#define LED_PIN                9

void delay(void)
{
	for(uint32_t i = 0; i <500000/2;i++);
}

void SPI2_GPIOInits(void)
{
	GPIO_Handle_t SPIPins;
	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_Pinconfg.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	SPIPins.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;

	//SCLK
	SPIPins.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIO_Init(&SPIPins);

	//MOSI
	SPIPins.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_15;
	GPIO_Init(&SPIPins);

	//MISO
	SPIPins.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_14;
	GPIO_Init(&SPIPins);

	//NSS
	SPIPins.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_12;
	GPIO_Init(&SPIPins);
}
void SPI2_Inits(void)
{
	SPI_Handle_t SPI2Handle;
	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPI_Pinconfg.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handle.SPI_Pinconfg.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPI_Pinconfg.SPI_SclkSpeed = SPI_SCLK_SPEDD_DIV8;
	SPI2Handle.SPI_Pinconfg.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.SPI_Pinconfg.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.SPI_Pinconfg.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handle.SPI_Pinconfg.SPI_SSM = SPI_SSW_DI;

	SPI_Init(&SPI2Handle);
}

void GPIO_ButtonInit(void)
{
        GPIO_Handle_t GPIObtn;

	    GPIObtn.pGPIOx = GPIOA;
		GPIObtn.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_0;
		GPIObtn.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_IN;
		GPIObtn.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;
		GPIObtn.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_PIN_PU;

		GPIO_Init(&GPIObtn);
}
uint8_t SPI_VerifyResponse(uint8_t ackbyte)
{
	if(ackbyte == 0xF5)
	{
		return 1;
	}
	return 0;
}
int main(void)
{
	uint8_t dummy_write = 0xff;
	uint8_t dummy_read ;
	GPIO_ButtonInit();
	SPI2_GPIOInits();
	SPI2_Inits();

	//This automatically and internally sets the ssi pin to high and avoids MODF error which Resets Master
	//SPI_SSI_CONFG(SPI2,ENABLE);

	//It makes NSS 1
	SPI_SSOE_CONFG(SPI2,ENABLE);
	while(1)
	{

		while(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0));

		delay();

		//ENABLE spi2 PERIPH

		SPI_PeripheralControl(SPI2, ENABLE);

		//COMMAND LED CTRL
		uint8_t commandcode = CMD_LED_CTRL;
		uint8_t ackbyte;
		uint8_t args[2];
		SPI_SendData(SPI2,&commandcode, 1);

		//We have to clear RXNE as it also recicves something from slave after transmission
		SPI_ReceiveData(SPI2,&dummy_read,1);

		// Sending some dummy byte to fetch the data from slave for ACK OD NACK
		SPI_SendData(SPI2,&dummy_write, 1);

		//Receive Data
		SPI_ReceiveData(SPI2,&ackbyte,1);

		if(SPI_VerifyResponse(ackbyte))
		{
			// Acknowledged so we can send arguments
			args[0] = LED_PIN;
			args[1] = LED_ON;
			SPI_SendData(SPI2,args,2);
		}

		// Command Sensor Read
		while(GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0));

		delay();

		commandcode = CMD_SENSOR_READ;
		SPI_SendData(SPI2,&commandcode, 1);

		//We have to clear RXNE as it also recicves something from slave after transmission
		SPI_ReceiveData(SPI2,&dummy_read,1);

		// Sending some dummy byte to fetch the data from slave for ACK OD NACK
		SPI_SendData(SPI2,&dummy_write, 1);

		//Receive Data
		SPI_ReceiveData(SPI2,&ackbyte,1);

		if(SPI_VerifyResponse(ackbyte))
		{
			// Acknowledged so we can send arguments
			args[0] = ANALOG_PIN0;
			SPI_SendData(SPI2,args,1);
		}


		SPI_ReceiveData(SPI2,&dummy_read,1);

		delay();

		SPI_SendData(SPI2,&dummy_write, 1);

		uint8_t analog_read;
		SPI_ReceiveData(SPI2,&analog_read,1);

		// to disable first we need to confirm spi is not busy
		while(SPI_GetFlagStatus(SPI2, SPI_BSY_FLAG));

		SPI_PeripheralControl(SPI2, DISABLE);

	}
}



