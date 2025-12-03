#include "stm32f411xx.h"
#include "string.h"
/*SCLK -PB 13
 * MOSI-PB 15
 * MISO-PB14
 * NSS-PB 12
 * ALF FN MODE - 5
 */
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
	//SPIPins->GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_14;
	//GPIO_Init(&SPIPins);

	//NSS
	//SPIPins->GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_12;
	//GPIO_Init(&SPIPins);
}
void SPI2_Inits(void)
{
	SPI_Handle_t SPI2Handle;
	SPI2Handle.pSPIx = SPI2;
	SPI2Handle.SPI_Pinconfg.SPI_BusConfig = SPI_BUS_CONFIG_FD;
	SPI2Handle.SPI_Pinconfg.SPI_DeviceMode = SPI_DEVICE_MODE_MASTER;
	SPI2Handle.SPI_Pinconfg.SPI_SclkSpeed = SPI_SCLK_SPEDD_DIV2;
	SPI2Handle.SPI_Pinconfg.SPI_DFF = SPI_DFF_8BITS;
	SPI2Handle.SPI_Pinconfg.SPI_CPHA = SPI_CPHA_LOW;
	SPI2Handle.SPI_Pinconfg.SPI_CPOL = SPI_CPOL_LOW;
	SPI2Handle.SPI_Pinconfg.SPI_SSM = SPI_SSW_EN;

	SPI_Init(&SPI2Handle);
}

int main(void)
{
	char user_data[] = "Hello World";
	SPI2_GPIOInits();
	SPI2_Inits();

	//This automatically and internally sets the ssi pin to high and avoids MODF error which Resets Master
	SPI_SSI_CONFG(SPI2,ENABLE);

	//ENABLE spi2 PERIPH

	SPI_PeripheralControl(SPI2, ENABLE);

	//Setting information regarding length or no of bytes
	uint8_t dataLen = strlen(user_data);
	SPI_SendData(SPI2,&dataLen,1);

	// TO send actual data
	SPI_SendData(SPI2, (uint8_t*)user_data ,strlen(user_data));


	while(SPI_GetFlagStatus(SPI2, SPI_BSY_FLAG));

	SPI_PeripheralControl(SPI2, DISABLE);

	while(1);
}
