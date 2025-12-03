
#include "stm32f411xx_spi_driver.h"
#include "stm32f411xx.h"

/*
 * brief - Enables the peripheral clock
 *
 * parameter 1- base addr
 * param 2 - Enable or Disable
 * param 3-
 *
 *
 * return type - void
 *
 * special note
 *
 */
void SPI_PeriClockControl(SPI_REGDEF_t *pSPIx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		if(pSPIx == SPI1 )
		{
			SPI1_PCLK_EN();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_EN();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_EN();
		}
		else if(pSPIx == SPI4)
		{
			SPI4_PCLK_EN();
		}
		else if(pSPIx == SPI5)
		{
			SPI5_PCLK_EN();
		}
	}
	else
	{
		if(pSPIx == SPI1 )
		{
			SPI1_PCLK_DI();
		}
		else if(pSPIx == SPI2)
		{
			SPI2_PCLK_DI();
		}
		else if(pSPIx == SPI3)
		{
			SPI3_PCLK_DI();
		}
		else if(pSPIx == SPI4)
		{
			SPI4_PCLK_DI();
		}
		else if(pSPIx == SPI5)
		{
			SPI5_PCLK_DI();
		}
	}
}

	/*
	 * brief - Used to initialize the SPIn pin
	 *
	 * parameter 1- SPI handle pointer
	 * param 2 -
	 * param 3-
	 *
	 *
	 * return type - void
	 *
	 * special note
	 *
	 */
void SPI_Init(SPI_Handle_t *pSPIHandle)
{

	SPI_PeriClockControl(pSPIHandle->pSPIx,ENABLE);
	uint32_t tempreg = 0;
	//1.Configure the device Mode.
	tempreg |= (pSPIHandle->SPI_Pinconfg.SPI_DeviceMode  << 2);

	//2. Configuring Bus Configuration

	if(pSPIHandle->SPI_Pinconfg.SPI_BusConfig == SPI_BUS_CONFIG_FD)
	{
		tempreg &= ~(1 << SPI_CR1_BIDIMODE);
	}
	else if(pSPIHandle->SPI_Pinconfg.SPI_BusConfig == SPI_BUS_CONFIG_HD)
	{
		tempreg |= (1 << SPI_CR1_BIDIMODE);
	}
	else if(pSPIHandle->SPI_Pinconfg.SPI_BusConfig == SPI_BUS_CONFIG_SIMPLEX_RXONLY)
	{
		tempreg &= ~(1 << SPI_CR1_BIDIMODE);
		tempreg |= (1 << SPI_CR1_RXONLY);
	}
	//3.Configure the clock speed
	tempreg |= pSPIHandle->SPI_Pinconfg.SPI_SclkSpeed << SPI_CR1_BR;

	//4.Configure DFF
	tempreg |= pSPIHandle->SPI_Pinconfg.SPI_DFF << SPI_CR1_DFF;

	//5.Configure the CPOL
	tempreg |= pSPIHandle->SPI_Pinconfg.SPI_CPOL << SPI_CR1_CPOL;

	//6.Configure the CPHA
	tempreg |= pSPIHandle->SPI_Pinconfg.SPI_CPHA << SPI_CR1_CPHA;

	//Configure the SSM
	tempreg |= pSPIHandle->SPI_Pinconfg.SPI_SSM << SPI_CR1_SSM;

	pSPIHandle->pSPIx->CR1 = tempreg;

}

	 /* brief - Used to de- initialize the SPIn pin
	 *
	 * parameter 1- SPI base address pointer
	 * param 2 -
	 * param 3-
	 *
	 *
	 * return type - void
	 *
	 * special note
	 *
	 */
void SPI_DeInit(SPI_REGDEF_t *pSPIx)
{

	if(pSPIx == SPI1 )
	{
		SPI1_REG_RESET();
	}
	else if(pSPIx == SPI2)
	{
		SPI2_REG_RESET();
	}
	else if(pSPIx == SPI3)
	{
		SPI3_REG_RESET();
	}
	else if(pSPIx == SPI4)
	{
		SPI4_REG_RESET();
	}
	else if(pSPIx == SPI5)
	{
		SPI5_REG_RESET();
	}
}

uint8_t SPI_GetFlagStatus(SPI_REGDEF_t *pSPIx,uint32_t FlagName)
{
	if(pSPIx->SR & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}
/* brief - Used to Send data
*
* parameter 1- SPI base address pointer
* param 2 - Pointer to buffer
* param 3- Length of data to send
*
*
* return type - void
*if
* special note
*
*/
void SPI_SendData(SPI_REGDEF_t *pSPIx, uint8_t *pTxBuffer ,uint32_t Len)
{
	while(Len > 0)
	{
		while(SPI_GetFlagStatus(pSPIx,SPI_TXE_FLAG) == FLAG_RESET);
		if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
		{
			pSPIx->DR = *((uint16_t *)pTxBuffer);
			Len--;
			Len--;
			(uint16_t *)pTxBuffer++;
		}
		else
		{
			pSPIx->DR = *pTxBuffer;
			Len--;
			pTxBuffer++;
		}

	}
}
/* brief - Used For peripheral controlling
*
* parameter 1- SPI base address pointer
* param 2 - Enable or disable
* param 3-
*
*
* return type - void
*
* special note
*
*/
void SPI_PeripheralControl(SPI_REGDEF_t *pSPIx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		pSPIx->CR1 |= (1 << SPI_CR1_SPE);
	}
	else
	{
		pSPIx->CR1 &= ~(1 << SPI_CR1_SPE);
	}
}
/* brief - Used For peripheral controlling
*
* parameter 1- Used to enable or disable the SSI
* param 2 - Enable or disable
* param 3-
*
*
* return type - void
*
* special note
*
*/
void SPI_SSI_CONFG(SPI_REGDEF_t *pSPIx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		pSPIx->CR1 |= (1 << SPI_CR1_SSI);
	}
	else
	{
		pSPIx->CR1 &= ~(1 << SPI_CR1_SSI);
	}
}
/* brief - Used For Enabling or Disabling SSOE
*
* parameter 1- SPI base address pointer
* param 2 - Enable or disable
* param 3-
*
*
* return type - void
*
* special note
*
*/
void SPI_SSOE_CONFG(SPI_REGDEF_t *pSPIx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		pSPIx->CR2 |= (1 << SPI_CR2_SSOE);
	}
	else
	{
		pSPIx->CR2 &= ~(1 << SPI_CR2_SSOE);
	}
}
/* brief - Used to Receive data
*
* parameter 1- SPI base address pointer
* param 2 - Pointer to buffer
* param 3- Length of data to send
*
*
* return type - void
*if
* special note
*
*/
void SPI_ReceiveData(SPI_REGDEF_t *pSPIx, uint8_t *pRxBuffer ,uint32_t Len)
{
	while(Len > 0)
	{
	while(SPI_GetFlagStatus(pSPIx,SPI_RXNE_FLAG) == FLAG_RESET);
	if(pSPIx->CR1 & (1 << SPI_CR1_DFF))
	{
		// For 16 bit Transfer
	    *((uint16_t *)pRxBuffer) = pSPIx->DR;
		Len--;
		Len--;
		(uint16_t *)pRxBuffer++;
	}
	else
	{
		// For 8 bit
		*pRxBuffer = pSPIx->DR;
		Len--;
		pRxBuffer++;
	}

	}

}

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
void SPI_IRQinterruptconfg(uint8_t IRQNumber,uint8_t ENorDI)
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


void SPI_IRQPriorityconfg(uint8_t IRQNumber,uint8_t IRQPriority)
{
	uint8_t iprx = IRQNumber/4;
	uint8_t iprx_section = IRQNumber%4;
	uint8_t shift_amount = (8*iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);
	*(NVIC_PR_BASE_ADDR + (iprx)) |= ( IRQPriority << shift_amount);

}

uint8_t SPI_SendDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pTxBuffer ,uint32_t Len)
{
	uint8_t state = pSPIHandle->TxState;
	if(state != SPI_BUSY_IN_TX)
	{
		// Saving address and length to variables
		pSPIHandle->pTxBuffer = pTxBuffer;
		pSPIHandle->TxLen = Len;
		// Marking Spi state as busy
		pSPIHandle->TxState = SPI_BUSY_IN_TX;

		//Enable TXEIE Control bit to get interrupt
		pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_TXEIE);
	}

	return state;
}


uint8_t SPI_ReceiveDataIT(SPI_Handle_t *pSPIHandle, uint8_t *pRxBuffer ,uint32_t Len)
{
	uint8_t state = pSPIHandle->RxState;
	if(state != SPI_BUSY_IN_RX)
	{
		// Saving address and length to variables
		pSPIHandle->pRxBuffer = pRxBuffer;
		pSPIHandle->RxLen = Len;
		// Marking Spi state as busy
		pSPIHandle->RxState = SPI_BUSY_IN_RX;

		//Enable TXEIE Control bit to get interrupt
		pSPIHandle->pSPIx->CR2 |= (1 << SPI_CR2_RXNEIE);
	}

	return state;
}
static void SPI_TXE_INTERRUPT_HANDLE(SPI_Handle_t *pHandle);
static void SPI_RXNE_INTERRUPT_HANDLE(SPI_Handle_t *pHandle);
static void SPI_OVRR_INTERRUPT_HANDLE(SPI_Handle_t *pHandle);

void SPI_IRQHandling(SPI_Handle_t *pHandle)
{
	uint8_t temp1,temp2;
	//First checking for TXE INTERRUPT
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_TXE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_TXEIE);
	if(temp1 && temp2)
	{
		SPI_TXE_INTERRUPT_HANDLE(pHandle);
	}

	// Checking for RXNE interrupt
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_RXNE);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_RXNEIE);
	if(temp1 && temp2)
	{
		SPI_RXNE_INTERRUPT_HANDLE(pHandle);
	}

	//Checking for overflow interrupt
	temp1 = pHandle->pSPIx->SR & (1 << SPI_SR_OVR);
	temp2 = pHandle->pSPIx->CR2 & (1 << SPI_CR2_ERRIE);
	if(temp1 && temp2)
	{
		SPI_OVRR_INTERRUPT_HANDLE(pHandle);
	}
}

static void SPI_TXE_INTERRUPT_HANDLE(SPI_Handle_t *pSPIHandle)
{
	if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
	{
		pSPIHandle->pSPIx->DR = *((uint16_t *)pSPIHandle->pTxBuffer);
		pSPIHandle->TxLen--;
		pSPIHandle->TxLen--;
		pSPIHandle->pTxBuffer += 2;
	}
	else
	{
		pSPIHandle->pSPIx->DR = *pSPIHandle->pTxBuffer;
		pSPIHandle->TxLen--;
		pSPIHandle->pTxBuffer++;
	}

	if( ! pSPIHandle->TxLen)
	{
		// Tx len is 0 , so close spi transmission and inform that TX is over
		SPI_CloseTransmission(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_TX_CMPLT);
	}
}
static void SPI_RXNE_INTERRUPT_HANDLE(SPI_Handle_t *pSPIHandle)
	{
	if(pSPIHandle->pSPIx->CR1 & (1 << SPI_CR1_DFF))
	{
		// For 16 bit Transfer
		*((uint16_t *)pSPIHandle->pRxBuffer) = pSPIHandle->pSPIx->DR;
		pSPIHandle->RxLen--;
		pSPIHandle->RxLen--;
		pSPIHandle->pRxBuffer += 2;
	}
	else
	{
		// For 8 bit
		*pSPIHandle->pRxBuffer = pSPIHandle->pSPIx->DR;
		pSPIHandle->RxLen--;
		pSPIHandle->pRxBuffer++;
	}
	if(! pSPIHandle -> RxLen)
	{
		SPI_CloseReception(pSPIHandle);
		SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_RX_CMPLT);

	}
}
static void SPI_OVRR_INTERRUPT_HANDLE(SPI_Handle_t *pSPIHandle)
{
	//CLEAR THE OVER FLAG
	uint8_t temp;
	if(pSPIHandle->TxState != SPI_BUSY_IN_TX)
	{
		temp = pSPIHandle->pSPIx->DR;
		temp = pSPIHandle->pSPIx->SR;
	}
	(void)temp;
	SPI_ApplicationEventCallback(pSPIHandle,SPI_EVENT_OVR_ERR);
}

void SPI_CloseTransmission(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_TXEIE);
	pSPIHandle->pTxBuffer = NULL;
	pSPIHandle->TxState = SPI_READY;
	pSPIHandle->TxLen = 0;
}
void SPI_CloseReception(SPI_Handle_t *pSPIHandle)
{
	pSPIHandle->pSPIx->CR2 &= ~(1 << SPI_CR2_RXNEIE);
	pSPIHandle->pRxBuffer = NULL;
	pSPIHandle->RxState = SPI_READY;
	pSPIHandle->RxLen = 0;
}
void SPI_ClearOvrFlag(SPI_REGDEF_t *pSPIx)
{
	uint8_t temp;
	temp = pSPIx->DR;
	temp = pSPIx->SR;
	(void)temp;
}


__weak void SPI_ApplicationEventCallback(SPI_Handle_t *pSPIHandle,uint8_t AppEv)
{
	//This is a weak application, the application might override this function.
}
