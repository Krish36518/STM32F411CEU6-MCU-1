
#include "stm32f411xx_gpio_driver.h"
#include "stm32f411xx.h"
/*peripheral clock control*/
/*
 * brief - Enables the peripheral clock
 *
 * parameter 1 - Base Address
 * parameter 2-  Enable or Disable Macros
 * parameter 3-
 *
 * return type - Void
 *
 * Special Note-
 *
 *
 */
void GPIO_PeriClockControl(GPIO_REGDEF_t *pGPIOx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		if(pGPIOx == GPIOA )
		{
			GPIOA_PCLK_EN();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_EN();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_EN();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_EN();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_EN();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_EN();
		}
	}
	else
	{
		if(pGPIOx == GPIOA )
		{
			GPIOA_PCLK_DI();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_PCLK_DI();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_PCLK_DI();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_PCLK_DI();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_PCLK_DI();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_PCLK_DI();
		}
	}

}

/*In it and de-init*/

/*Initialise*/
/*
 * brief - Initialise the pin
 *
 * parameter 1 - Handler address
 * parameter 2-
 * parameter 3-
 *
 * return type - Void
 *
 * Special Note-
 *
 *
 */

void GPIO_Init(GPIO_Handle_t *pGPIOHandle)
{

	// Enable the peripheral clock
	GPIO_PeriClockControl(pGPIOHandle->pGPIOx, ENABLE);

  /*1.Configure mode of gpio mode*/
	uint32_t temp = 0;
	if(pGPIOHandle->GPIO_Pinconfg.GPIO_PinMode <=  GPIO_MODE_ANALOG)
	{
		//non interrupt mode
		temp = (pGPIOHandle->GPIO_Pinconfg.GPIO_PinMode <<(2*pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber));
		pGPIOHandle->pGPIOx->MODER &= ~(0x3 <<pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber); // clearing
		pGPIOHandle->pGPIOx->MODER |= temp;

	}
	else
	{
		if(pGPIOHandle->GPIO_Pinconfg.GPIO_PinMode == GPIO_MODE_IT_FT )
		{
			// Configure for falling edge
			EXTI->FTSR |= (1 << pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber);
			// Clearing RTSR
			EXTI->RTSR &= ~(1 << pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber);

		}
		else if(pGPIOHandle->GPIO_Pinconfg.GPIO_PinMode == GPIO_MODE_IT_RT)
		{
			// Configure for rising edge
			EXTI->RTSR |= (1 << pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber);
			// clearing the ftsr
			EXTI->FTSR &= ~(1 << pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber);
		}
		else if(pGPIOHandle->GPIO_Pinconfg.GPIO_PinMode == GPIO_MODE_IT_RFT)
		{
			// configuring for both falling and rising edge
			EXTI->RTSR |= (1 << pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber);

			EXTI->FTSR |= (1 << pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber);
		}
		// Configure the GPIO port selection in SYSCFG_EXTICR
		uint8_t temp1 = pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber /4;
		uint8_t temp2 = pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber %4;
		uint8_t portcode = GPIO_BASEADDR_TOCODE(pGPIOHandle->pGPIOx);
		SYSCNFG_PCLK_EN();
		SYSCFG->EXTICR[temp1] = portcode << (temp2*4);
		//Enable the interrupt delivery using IMR
		EXTI->IMR |= (1 << pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber);
	}
	temp = 0;
	// Configure Speed of Gpio
	temp =( pGPIOHandle->GPIO_Pinconfg.GPIO_PinSpeed << (2*pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OSPEEDER &= ~(0x3 <<pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OSPEEDER |= temp;
	temp = 0;

	// Configure Pull up or pull down
	temp = (pGPIOHandle->GPIO_Pinconfg.GPIO_PinPuPdControl << (2*pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->PUPDR &= ~(0x3 <<pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->PUPDR |= temp;
	temp = 0;

	// Configure the output type
	temp = (pGPIOHandle->GPIO_Pinconfg.GPIO_PinOPTYPE << (pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber));
	pGPIOHandle->pGPIOx->OTYPER &= ~(0x1 <<pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber);
	pGPIOHandle->pGPIOx->OTYPER |= temp;
	temp = 0;

	if(pGPIOHandle->GPIO_Pinconfg.GPIO_PinMode == GPIO_MODE_ALTFN)
	{
	//Configure Alternate function mode
	uint8_t  temp1,temp2;
	temp1 = (pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber)/8;
	temp2 = (pGPIOHandle->GPIO_Pinconfg.GPIO_PinNumber)%8;
	temp =  (pGPIOHandle->GPIO_Pinconfg.GPIO_PinAltFunMode << (4*temp2));
	pGPIOHandle->pGPIOx->AFR[temp1] &= ~(0xF << (4 * temp2));
	pGPIOHandle->pGPIOx->AFR[temp1] |= temp;

	temp = 0;
	}


}
/*De-Initialise*/
/*
 * brief - De initializes the pin
 *
 * parameter 1 - Base Address
 * parameter 2-
 * parameter 3-
 *
 * return type - Void
 *
 * Special Note-
 *
 *
 */
void GPIO_DeInit(GPIO_REGDEF_t *pGPIOx)
{
	if(pGPIOx == GPIOA )
		{
			GPIOA_REG_RESET();
		}
		else if(pGPIOx == GPIOB)
		{
			GPIOB_REG_RESET();
		}
		else if(pGPIOx == GPIOC)
		{
			GPIOC_REG_RESET();
		}
		else if(pGPIOx == GPIOD)
		{
			GPIOD_REG_RESET();
		}
		else if(pGPIOx == GPIOE)
		{
			GPIOE_REG_RESET();
		}
		else if(pGPIOx == GPIOH)
		{
			GPIOH_REG_RESET();
		}
}

/* Read and Write*/

/*Read from Input Pin*/
/*
 * brief - It is used to read from a GPIO pin
 *
 * parameter 1 - GPIO base address
 * parameter 2-  Pin number
 * parameter 3-
 *
 * return type - uint8 ( 0 OR 1)
 *
 * Special Note-
 *
 *
 */
uint8_t GPIO_ReadFromInputPin(GPIO_REGDEF_t *pGPIOx,uint8_t PinNumber)
{
	uint8_t value;
	value = (uint8_t) ((pGPIOx->IDR >> PinNumber) & 0x00000001);
	return value;
}
/*Read from Input Port*/
/*
 * brief - It is used to read from a GPIO port
 *
 * parameter 1 - GPIO base address
 * parameter 2-
 * parameter 3-
 *
 * return type - uint16
 *
 * Special Note-
 *
 *
 */
uint16_t GPIO_ReadFromInputPort(GPIO_REGDEF_t *pGPIOx)
{
	uint16_t value;
	value = (uint16_t) (pGPIOx->IDR );
	return value;
}
/*Write to Output Pin*/
/*
 * brief - It is used to write to a GPIO pin
 *
 * parameter 1 - GPIO base address
 * parameter 2-  Pin number
 * parameter 3-  Value to feed
 *
 * return type - void
 *
 * Special Note-
 *
 *
 */
void GPIO_WriteToOutputPin(GPIO_REGDEF_t *pGPIOx,uint8_t PinNumber,uint8_t Value)
{
	if(Value == GPIO_PIN_SET)
	{
		pGPIOx->ODR |= (1 <<PinNumber);
	}
	else
	{
		pGPIOx->ODR &= ~(1 <<PinNumber);
	}
}
/*Write to Output Port*/
/*
 * brief - It is used to write to a GPIO port
 *
 * parameter 1 - GPIO base address
 * parameter 2-  Value to feed
 * parameter 3-
 *
 * return type - void
 *
 * Special Note-
 *
 *
 */
void GPIO_WriteToOutputPort(GPIO_REGDEF_t *pGPIOx,uint16_t Value)
{
	pGPIOx->ODR = Value;
}
/*Toggling*/
/*
 * brief - It is used to read from a GPIO pin
 *
 * parameter 1 - GPIO base address
 * parameter 2-  Pin number
 * parameter 3-
 *
 * return type - void
 *
 * Special Note-
 *
 *
 */
void GPIO_ToggleOutputPin(GPIO_REGDEF_t *pGPIOx,uint8_t PinNumber)
{
	pGPIOx->ODR ^= (1<<PinNumber);
}

/*IRQ Config and Handling*/

/*IRQ CONFIGURATION*/
/*
 * brief - It is used to Configure the interrupt request
 *
 * parameter 1 - IRQ NUMBER
 * parameter 2-  PRIORITY
 * parameter 3-  ENABLE OR DISABLE
 *
 * return type - void
 *
 * Special Note-
 *
 *
 */
void GPIO_IRQinterruptconfg(uint8_t IRQNumber,uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		if(IRQNumber <= 31)
		{
			//ISER0 REG
			*NVIC_ISER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber < 64)
		{
			//ISER1 REG
			*NVIC_ISER1 |= (1 << (IRQNumber %32));
		}
		else if(IRQNumber < 95)
		{
			//ISER2 REEG
			*NVIC_ISER2 |= (1 << (IRQNumber %64));
		}
	}
	else
	{
		if(IRQNumber <= 31)
		{
			//ICER0 REG
			*NVIC_ICER0 |= (1 << IRQNumber);
		}
		else if(IRQNumber < 64)
		{
			//ICER1 REG
			*NVIC_ICER1 |= (1 << (IRQNumber %32));
		}
		else if(IRQNumber < 95)
		{
			*NVIC_ICER2 |= (1 << (IRQNumber %64));
		}
	}
}


void GPIO_IRQPriorityconfg(uint8_t IRQNumber,uint8_t IRQPriority)
{
	uint8_t iprx = IRQNumber/4;
	uint8_t iprx_section = IRQNumber%4;
	uint8_t shift_amount = (8*iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);
	*(NVIC_PR_BASE_ADDR + (iprx)) |= ( IRQPriority << shift_amount);

}
/*
 * brief - It is used to Handle the Interrput Request
 *
 * parameter 1 - Pin number where interrupt request needs to be handled
 * parameter 2-
 * parameter 3-
 *
 * return type - void
 *
 * Special Note-
 *
 *
 */
void GPIO_IRQHandling(uint8_t PinNumber)
{
	//claer the exti pr with respect to pin no
	if (EXTI->PR & (1<<PinNumber))
	{
		EXTI->PR |= (1<<PinNumber);
	}
}
