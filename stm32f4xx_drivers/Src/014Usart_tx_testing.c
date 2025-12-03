#include <stdio.h>
#include <string.h>
#include "stm32f411xx.h"
#include "stm32f411xx_usart_driver.h"

USART_Handle_t USART2Handle;

# define MY_ADDR        0x61
#define SLAVE_ADDR      0x68

char msg[1024] = "Testing USART Tx";

void delay(void)
{
	for(uint32_t i = 0; i <500000/2;i++);
}

/*
 * TX - A2
 * RX - A3
 *
 */
void USART2_GPIOInits(void)
{
	GPIO_Handle_t USARTPins;
	USARTPins.pGPIOx = GPIOA;
	USARTPins.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_ALTFN;
    USARTPins.GPIO_Pinconfg.GPIO_PinAltFunMode = 7;
	USARTPins.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_PP;
	USARTPins.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_PIN_PU;
	USARTPins.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;

    //FOR TX
	USARTPins.GPIO_Pinconfg.GPIO_PinNumber = 2;
	GPIO_Init(&USARTPins);

	//For RX
	USARTPins.GPIO_Pinconfg.GPIO_PinNumber = 3;
	GPIO_Init(&USARTPins);
}
void USART2_Inits(void)
{
	USART2Handle.pUSARTx = USART2;
	USART2Handle.USART_Config.USART_Baud = USART_STD_BAUD_9600;
	USART2Handle.USART_Config.USART_HWFlowControl = USART_HW_FLOW_CTRL_NONE;
	USART2Handle.USART_Config.USART_Mode = USART_MODE_ONLY_TX;
	USART2Handle.USART_Config.USART_NoOfStopBits = USART_STOPBITS_1;
	USART2Handle.USART_Config.USART_ParityControl = USART_PARITY_DISABLE;
	USART2Handle.USART_Config.USART_WordLength = USART_WORDLEN_8BITS;
	USART_Init(&USART2Handle);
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
int main(void)
{
	USART2_GPIOInits();

	USART2_Inits();

	//GPIO_ButtonInit();
	GPIO_ButtonInit();
	// I2C PIN INITS

	//I2C PERIPHERAL INITS
	USART_PeripheralControl(USART2, ENABLE);
	while(1)
	{

		while( GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0));

		delay();

		USART_SendData(&USART2Handle,(uint8_t *)msg,strlen(msg));
	}


	return 0;

}
