/*
 * 002led_button.c
 *
 *  Created on: Jul 29, 2025
 *      Author: Krish
 */

#include "stm32f411xx.h"
#include "stm32f411xx_gpio_driver.h"


#define BTN_PRESSED DISABLE //As in our microcontroller when button is pressed it is grounded.
void delay(void)
{
	for(uint32_t i = 0; i <500000/2;i++);
}
int main(void)
{
	GPIO_Handle_t  GPIOLed,GPIObtn;
	GPIOLed.pGPIOx = GPIOC;
	GPIOLed.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_13;
	GPIOLed.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_OUT;
	GPIOLed.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;
	GPIOLed.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_PP;
	GPIOLed.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_NO_PUPD;

	GPIO_PeriClockControl(GPIOC,ENABLE);

	GPIO_Init(&GPIOLed);


	GPIObtn.pGPIOx = GPIOA;
	GPIObtn.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_0;
	GPIObtn.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_IN;
	GPIObtn.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;
	GPIObtn.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_PIN_PU;

	GPIO_PeriClockControl(GPIOA,ENABLE);

	GPIO_Init(&GPIObtn);

	while(1)
	{
		if(GPIO_ReadFromInputPin(GPIOA,GPIO_PIN_NO_0) == BTN_PRESSED)
		{
		delay();
		GPIO_ToggleOutputPin(GPIOC,GPIO_PIN_NO_13);
		}

	}
	return 0;
}

