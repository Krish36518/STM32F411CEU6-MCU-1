/*
 * 009spi_sendmsg.c
 *
 *  Created on: Aug 7, 2025
 *      Author: Krish
 */
#include <stdio.h>
#include <string.h>
#include "stm32f411xx.h"
#include "stm32f411xx_spi_driver.h"
#define MAX_LEN 500

char RcvBuff[MAX_LEN];

volatile char ReadByte;

volatile uint8_t rcvStop = 0;

volatile uint8_t dataAvailable = 0;

SPI_Handle_t SPI2Handle;

void delay(void)
{
	for(uint32_t i = 0; i <500000/2;i++);
}
void Slave_GPIO_interrupt_pinInit(void)
{
	GPIO_Handle_t spiInitPin;
	memset(&spiInitPin,0,sizeof(spiInitPin));

	spiInitPin.pGPIOx = GPIOB;
	spiInitPin.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_6;
	spiInitPin.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_IT_FT;
	spiInitPin.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_LS;
	spiInitPin.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_Init(&spiInitPin);

	GPIO_IRQPriorityconfg(IRQ_NO_EXTI9_5,NVIC_IRQ_PR15);
	GPIO_IRQinterruptconfg(IRQ_NO_EXTI9_5, ENABLE);
}

void SPI2_GPIOInits(void)
{
	GPIO_Handle_t SPIPins;
	SPIPins.pGPIOx = GPIOB;
	SPIPins.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_ALTFN;
	SPIPins.GPIO_Pinconfg.GPIO_PinAltFunMode = 5;
	SPIPins.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_PP;
	SPIPins.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_PIN_PU;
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
	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPI_Pinconfg.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handle.SPI_Pinconfg.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPI_Pinconfg.SPI_SclkSpeed = SPI_SCLK_SPEDD_DIV32;
	SPI2Handle.SPI_Pinconfg.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.SPI_Pinconfg.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.SPI_Pinconfg.SPI_CPOL = SPI_CPOL_LOW;
	//SPI2Handle.SPI_Pinconfg.SPI_SSM = SPI_SSW_DI;

	SPI_Init(&SPI2Handle);
}
int main(void)
{
	uint8_t dummy = 0xff;

	Slave_GPIO_interrupt_pinInit();

	SPI2_GPIOInits();

	SPI2_Inits();


	SPI_SSOE_CONFG(SPI2,ENABLE);

	SPI_IRQinterruptconfg(IRQ_NO_SPI2,ENABLE);

	while(1)
	{
		rcvStop = 0;

		while(!dataAvailable);

		//while data is available at a certain slave and the master is reading it all the others will
		// be disabled.
		GPIO_IRQinterruptconfg(IRQ_NO_EXTI9_5,DISABLE);

		SPI_PeripheralControl(SPI2, ENABLE);

		if(!rcvStop)
		{
			while(SPI_SendDataIT(&SPI2Handle,&dummy,1) == SPI_BUSY_IN_TX);
			while(SPI_ReceiveDataIT(&SPI2Handle,&ReadByte,1) == SPI_BUSY_IN_RX);
		}

		//Confirm SPI is not busy
		while(SPI_GetFlagStatus(SPI2, SPI_BSY_FLAG));

		SPI_PeripheralControl(SPI2, DISABLE);

		printf("RECEIVED DATA = %s\n", RcvBuff);

		dataAvailable = 0;

		GPIO_IRQinterruptconfg(IRQ_NO_EXTI9_5,ENABLE);

	}
	return 0;
}

void SPI2_IRQHandler(void)
{
	SPI_IRQHandling(&SPI2Handle);
}

void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle, uint8_t AppEv)
{
	static uint32_t i = 0;

	if(AppEv == SPI_EVENT_RX_CMPLT)
	{
		RcvBuff[i++] = ReadByte;
		if( ReadByte == '\0' || (i == MAX_LEN))
		{
			rcvStop = 1;
			RcvBuff[i-1] = 0;
			i = 0;
		}
	}
}


//Slave data available interrupt Handler
 void EXTI9_5_IRQHandler(void)
 {
	 GPIO_IRQHandling(GPIO_PIN_NO_6);
	 dataAvailable = 1;
 }
