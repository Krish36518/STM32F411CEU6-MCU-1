/*
 * 001ledtoggle.c
 *
 *  Created on: Jul 28, 2025
 *      Author: Krish
 */


#include "stm32f411xx.h"
#include "stm32f411xx_gpio_driver.h"


void delay(void)
{
	for(uint32_t i = 0; i <500000 ;i++);
}
int main(void)
{
	GPIO_Handle_t  GPIOLed;
	GPIOLed.pGPIOx = GPIOC;
	GPIOLed.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIOLed.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_OUT;
	GPIOLed.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_OD;
	GPIOLed.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;
	GPIOLed.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_PIN_PU;

	GPIO_PeriClockControl(GPIOC,ENABLE);

	GPIO_Init(&GPIOLed);

	while(1)
	{
		GPIO_ToggleOutputPin(GPIOC,GPIO_PIN_NO_13);
		delay();
	}



}
