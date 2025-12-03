/*
 * stm32f411xx_i2c_driver.c
 *
 *  Created on: Aug 11, 2025
 *      Author: Krish
 */
#include "stm32f411xx.h"
#include "stm32f411xx_i2c_driver.h"


static void I2C_GenerateStartCondition(I2C_REGDEF_t *pI2Cx);
static void I2C_ExecuteAddressPhaseWrite(I2C_REGDEF_t *pI2Cx ,uint8_t  SlaveAddr);
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle);
static void I2C_ExecuteAddressPhaseRead(I2C_REGDEF_t *pI2CX,uint8_t SlaveAddr);
static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle);
static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle);

static void I2C_GenerateStartCondition(I2C_REGDEF_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_START);
}
static void I2C_ExecuteAddressPhaseWrite(I2C_REGDEF_t *pI2Cx ,uint8_t SlaveAddr)
{
	SlaveAddr = SlaveAddr << 1;
	SlaveAddr &= ~1; // address + read?write bit
	pI2Cx->DR = SlaveAddr;
}
static void I2C_ClearADDRFlag(I2C_Handle_t *pI2CHandle)
{
	uint32_t dummy_Read;
	if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_MSL))
	{
		//master mode
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
		{
			if(pI2CHandle->RxSize == 1)
			{
				I2C_ManageAcking(pI2CHandle->pI2Cx, DISABLE);

				//Clear Addr flag now
				dummy_Read = pI2CHandle->pI2Cx->SR1;
				dummy_Read = pI2CHandle->pI2Cx->SR2;
				(void)dummy_Read;
			}

		}
		else
		{
			//Clear Addr flag now
			dummy_Read = pI2CHandle->pI2Cx->SR1;
			dummy_Read = pI2CHandle->pI2Cx->SR2;
			(void)dummy_Read;
		}

	}
	else
	{
		//slave mode
		//Clear Addr flag now
		dummy_Read = pI2CHandle->pI2Cx->SR1;
		dummy_Read = pI2CHandle->pI2Cx->SR2;
		(void)dummy_Read;
	}
}
void I2C_GenerateStopCondition(I2C_REGDEF_t *pI2Cx)
{
	pI2Cx->CR1 |= (1 << I2C_CR1_STOP);
}

static void I2C_ExecuteAddressPhaseRead(I2C_REGDEF_t *pI2Cx,uint8_t SlaveAddr)
{
	SlaveAddr = SlaveAddr << 1;
	SlaveAddr |= 1 << 0; // address + read?write bit
	pI2Cx->DR = SlaveAddr;
}

void I2C_PeriClockControl(I2C_REGDEF_t *pI2Cx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		if(pI2Cx == I2C1 )
		{
			I2C1_PCLK_EN();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_EN();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_EN();
		}
	}
	else
	{
		if(pI2Cx == I2C1 )
		{
			I2C1_PCLK_DI();
		}
		else if(pI2Cx == I2C2)
		{
			I2C2_PCLK_DI();
		}
		else if(pI2Cx == I2C3)
		{
			I2C3_PCLK_DI();
		}
	}
}

void I2C_Init(I2C_Handle_t *pI2CHandle)
{
	//Enabling the peripheral clocl
	I2C_PeriClockControl(pI2CHandle->pI2Cx, ENABLE);

	uint32_t tempreg = 0;
	// configuring the ack bit
	tempreg |= (pI2CHandle->I2C_Config.I2C_ACKControl << I2C_CR1_ACK);
	pI2CHandle->pI2Cx->CR1 |= tempreg;

	//Configuring the speed
	tempreg = 0;
	tempreg |= RCC_GetPCLK1Value()/ 1000000U;
	pI2CHandle->pI2Cx->CR2 =(tempreg & 0x3F);

	//Configuring the device own address
	tempreg = 0;
	tempreg |= pI2CHandle->I2C_Config.I2C_DeviceAddress  << 1;
	tempreg |= (1 << 14);
	pI2CHandle->pI2Cx->OAR1 |= tempreg;

	//CCR calculations
	uint16_t ccr_value = 0;
	tempreg = 0;
	if(pI2CHandle->I2C_Config.I2C_SCLSPEED <= I2C_SCLSPEED_SM)
	{
		//STANDARD MODE
		ccr_value = RCC_GetPCLK1Value() / (2 * pI2CHandle->I2C_Config.I2C_SCLSPEED);
		tempreg |= (ccr_value & 0xFFF);

	}
	else
	{
		//Fast Mode
		tempreg |= (1 <<15);
		tempreg |= (pI2CHandle->I2C_Config.I2C_FMDutyCycle << 14);
		if(pI2CHandle->I2C_Config.I2C_FMDutyCycle == I2C_FM_DUTY_2)
		{
			ccr_value = RCC_GetPCLK1Value() / (3 * pI2CHandle->I2C_Config.I2C_SCLSPEED);
		}
		else
		{
			ccr_value = RCC_GetPCLK1Value() / (25 * pI2CHandle->I2C_Config.I2C_SCLSPEED);
		}
		tempreg |= (ccr_value & 0xFFF);
	}
	pI2CHandle->pI2Cx->CCR = tempreg;

	//Trise calc
	if(pI2CHandle->I2C_Config.I2C_SCLSPEED <= I2C_SCLSPEED_SM)
	{
		//STANDARD MODE
		tempreg = (RCC_GetPCLK1Value()/1000000U) + 1;
	}
	else
	{
		//Fast Mode
		tempreg = ((RCC_GetPCLK1Value()*300)/1000000000) + 1;
	}
	pI2CHandle->pI2Cx->TRISE = (tempreg & 0x3F);
}

void I2C_DeInit(I2C_REGDEF_t *pI2Cx)
{
	if(pI2Cx == I2C1)
	{
		I2C1_REG_RESET();
	}
	else if(pI2Cx == I2C2)
	{
		I2C2_REG_RESET();
	}
	else if(pI2Cx == I2C3)
	{
		I2C3_REG_RESET();
	}
}
uint8_t I2C_GetFlagStatus(I2C_REGDEF_t *pI2Cx,uint32_t FlagName)
{
	if(pI2Cx->SR1 & FlagName)
	{
		return FLAG_SET;
	}
	return FLAG_RESET;
}

void I2C_ManageAcking(I2C_REGDEF_t *pI2Cx,uint8_t ENorDI)
{
	if(ENorDI == 1)
	{
		pI2Cx->CR1 |= (1 << 10);
	}
	else
	{
		pI2Cx->CR1 &= ~(1 << I2C_CR1_ACK);
	}
}

void I2C_MasterSendData(I2C_Handle_t *pI2CHandle,uint8_t *pTxbuffer , uint32_t Len, uint8_t SlaveAddr,uint8_t Sr)
{
	//Generate start function
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	//confirm start condition is generated
	while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));

	//Send slave address with read/ write bit set to 0
	I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, SlaveAddr);

	//Confirm that address phase is completed
	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));

	//Clear Addr Flag acc to its seq
	I2C_ClearADDRFlag(pI2CHandle);

	//Send Data untill Length becomes 0
	while(Len > 0)
	{
		while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE));
		pI2CHandle->pI2Cx->DR = *pTxbuffer;
		pTxbuffer++;
		Len--;
	}

	//When Len becomes 0 wait for TXE = 1 AND BTF = 1 to generate the stop condition
	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_TXE));

	while( ! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_BTF));

	//Generate the Stop Condition
	if(Sr == I2C_DISABLE_SR)
		I2C_GenerateStopCondition(pI2CHandle->pI2Cx);


}
void I2C_MasterReceiveData(I2C_Handle_t *pI2CHandle,uint8_t *pRxbuffer , uint8_t Len, uint8_t SlaveAddr,uint8_t Sr)
{
	//Generate Start condition
	I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

	//confirm start condition is generated
	while(!I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_SB));

	//Send slave address with read/ write bit set to 0
	I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, SlaveAddr);

	//Wait untill Addres phase is completed by checking the ADDR flag
	while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_ADDR));

	//Procedure to read 1 byte from slave
	if(Len == 1)
	{
		I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);

		I2C_ClearADDRFlag(pI2CHandle);

		while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

		if(Sr == I2C_DISABLE_SR)
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);

		*pRxbuffer = pI2CHandle->pI2Cx->DR;

	}
	if(Len > 1)
	{
		I2C_ClearADDRFlag(pI2CHandle);

		for(uint32_t i = Len; i > 0; i-- )
		{
			while(! I2C_GetFlagStatus(pI2CHandle->pI2Cx, I2C_FLAG_RXNE));

			if(i == 2)
			{
				I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_DISABLE);

				if(Sr == I2C_DISABLE_SR)
					I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
			}
			*pRxbuffer = pI2CHandle->pI2Cx->DR;
			 pRxbuffer ++;
		}
	}
	//re enable Acking if it intially was
	if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
	{
		I2C_ManageAcking(pI2CHandle->pI2Cx, I2C_ACK_ENABLE);
	}
}

uint8_t  I2C_MasterSendDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pTxBuffer, uint32_t Len,uint8_t SlaveAddr,uint8_t Sr)
{

	uint8_t busystate = pI2CHandle->TxRxState;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pTxBuffer = pTxBuffer;
		pI2CHandle->TxLen = Len;
		pI2CHandle->TxRxState = I2C_BUSY_IN_TX;
		pI2CHandle->DevAdd = SlaveAddr;
		pI2CHandle->Sr = Sr;

		//Implement code to Generate START Condition
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);

	}

	return busystate;

}
uint8_t I2C_MasterReceiveDataIT(I2C_Handle_t *pI2CHandle,uint8_t *pRxBuffer, uint8_t Len, uint8_t SlaveAddr,uint8_t Sr)
{

	uint8_t busystate = pI2CHandle->TxRxState;

	if( (busystate != I2C_BUSY_IN_TX) && (busystate != I2C_BUSY_IN_RX))
	{
		pI2CHandle->pRxBuffer = pRxBuffer;
		pI2CHandle->RxLen =Len ;
		pI2CHandle->TxRxState = I2C_BUSY_IN_RX;
		pI2CHandle->RxSize = Len; //Rxsize is used in the ISR code to manage the data reception
		pI2CHandle->DevAdd = SlaveAddr;
		pI2CHandle->Sr = Sr;

		//Implement code to Generate START Condition
		I2C_GenerateStartCondition(pI2CHandle->pI2Cx);

		//Implement the code to enable ITBUFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2CHandle->pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);
	}

	return busystate;
}

static void I2C_MasterHandleRXNEInterrupt(I2C_Handle_t *pI2CHandle)
{
	if(pI2CHandle->RxSize == 1)
	{
		*pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;
		pI2CHandle->RxLen--;
	}

	if(pI2CHandle->RxSize > 1)
	{
		if(pI2CHandle->RxLen == 2)
		{
			I2C_ManageAcking(pI2CHandle->pI2Cx, DISABLE);
		}
		*pI2CHandle->pRxBuffer = pI2CHandle->pI2Cx->DR;
		pI2CHandle->pRxBuffer++;
		pI2CHandle->RxLen--;
	}
	if(pI2CHandle->RxLen == 0)
	{
		//Generate stop condition
		if(pI2CHandle->Sr == I2C_DISABLE_SR)
			I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
		//Close I2C rx
		I2C_CloseReceiveData(pI2CHandle);
		//Notify the application
		I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_RX_CMPLT);
	}
}
static void I2C_MasterHandleTXEInterrupt(I2C_Handle_t *pI2CHandle)
{
	if(pI2CHandle->TxLen > 0)
	{
		pI2CHandle->pI2Cx->DR = *(pI2CHandle->pTxBuffer);

		pI2CHandle->TxLen-- ;

		pI2CHandle->pTxBuffer ++;
	}
}

void I2C_SlaveSendData(I2C_REGDEF_t *pI2Cx,uint8_t data)
{
	pI2Cx->DR = data;
}
uint8_t I2C_SlaveReceiveData(I2C_REGDEF_t *pI2Cx)
{
	return (uint8_t) pI2Cx->DR;
}




void I2C_EV_IRQHandling(I2C_Handle_t *pI2CHandle)
{
	 __vo uint8_t temp1,temp2,temp3;
	//For both master and slave devices
//	temp1 |= pI2CHandle->pI2Cx->CR2 &(1 << I2C_CR2_ITEVTEN);
//
//	temp2 |= pI2CHandle->pI2Cx->CR2 &(1 << I2C_CR2_ITBUFEN);
//
//	temp3 = pI2CHandle->pI2Cx->SR1 &(1 << I2C_SR1_SB);

	 temp1 = (pI2CHandle->pI2Cx->CR2 >> I2C_CR2_ITEVTEN) & 0x1;
	 temp2 = (pI2CHandle->pI2Cx->CR2 >> I2C_CR2_ITBUFEN) & 0x1;
	 temp3 = (pI2CHandle->pI2Cx->SR1 >> I2C_SR1_SB) & 0x1;



	//1.Check for SB
	if(temp1 && temp3)
	{
		//SB Flag is set.
		//This interrupt wont be generated in Slave mode only in master mode
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
		{
			I2C_ExecuteAddressPhaseWrite(pI2CHandle->pI2Cx, pI2CHandle->DevAdd);
		}
		else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
		{
			I2C_ExecuteAddressPhaseRead(pI2CHandle->pI2Cx, pI2CHandle->DevAdd);
		}
	}
	temp3 = pI2CHandle->pI2Cx->SR1 &(1 << I2C_SR1_ADDR);
	//2.Check for ADDR
	if(temp1 && temp3)
	{
		//ADDR Flag is set.
		I2C_ClearADDRFlag(pI2CHandle);
	}
	temp3 = pI2CHandle->pI2Cx->SR1 &(1 << I2C_SR1_BTF);
	//3. CHECK FOR BTF
	if(temp1 && temp3)
	{
		//BTF Flag is set.
		if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
		{
			if(pI2CHandle->pI2Cx->SR1 & (1 << I2C_SR1_TXE))
			{
				//Both BTF AND TXE FLAGS ARE SET
				if(pI2CHandle->TxLen == 0)
				{
					//1.Generate Stop Condition
					if(pI2CHandle->Sr == I2C_DISABLE_SR)
						I2C_GenerateStopCondition(pI2CHandle->pI2Cx);
					//2. Reset all member elements
					I2C_CloseSendData(pI2CHandle);
					//3.notify application about event complete
					I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_TX_CMPLT);
				}
			}
		}
		else if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
		{
			;
		 }
	}
	temp3 = pI2CHandle->pI2Cx->SR1 &(1 << I2C_SR1_STOPF);
	//4. CHECK FOR STOPF
	if(temp1 && temp3)
	{
		//STOPF Flag is set.
		//to clear , read SR1 and write to cr1

		pI2CHandle->pI2Cx->CR1 |= 0x0000;

		I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_STOP);
	}
	temp3 = pI2CHandle->pI2Cx->SR1 &(1 << I2C_SR1_TXE);
	//5. CHECK FOR TXE
	if(temp1 && temp2 && temp3)
	{
		//TXE Flag is set.
		//WE HAVE TO DO DATA TRANSMISSION
		if(pI2CHandle->pI2Cx->SR2 &(1 << I2C_SR2_MSL))
		{
			//Master Mode

			if(pI2CHandle->TxRxState == I2C_BUSY_IN_TX)
			{
				I2C_MasterHandleTXEInterrupt(pI2CHandle);
			}
		}
		else
		{
			//Slave mode
			if(pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA))
			{
				I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_REQ);
			}
		}
	}
	temp3 = pI2CHandle->pI2Cx->SR1 &(1 << I2C_SR1_RXNE);
	//5. CHECK FOR RXNE
	if(temp1 && temp2 && temp3)
	{
		//RXNE Flag is set.
		if(pI2CHandle->pI2Cx->SR2 &(1 << I2C_SR2_MSL))
		{
			//Master Mode
			if(pI2CHandle->TxRxState == I2C_BUSY_IN_RX)
			{
				I2C_MasterHandleRXNEInterrupt(pI2CHandle);
			}
		}
		else
		{
			//Slave mode
			if(! (pI2CHandle->pI2Cx->SR2 & (1 << I2C_SR2_TRA)))
			{
				I2C_ApplicationEventCallback(pI2CHandle, I2C_EV_DATA_RCV);
			}
		}
	}
}
void I2C_ER_IRQHandling(I2C_Handle_t *pI2CHandle)
{

	uint32_t temp1,temp2;

    //Know the status of  ITERREN control bit in the CR2
	temp2 = (pI2CHandle->pI2Cx->CR2) & ( 1 << I2C_CR2_ITERREN);


/***********************Check for Bus error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1<< I2C_SR1_BERR);
	if(temp1  && temp2 )
	{
		//This is Bus error

		//Implement the code to clear the buss error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_BERR);

		//Implement the code to notify the application about the error
	    I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_BERR);
	}

/***********************Check for arbitration lost error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_ARLO );
	if(temp1  && temp2)
	{
		//This is arbitration lost error

		//Implement the code to clear the arbitration lost error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_ARLO);

		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_ARLO);

	}

/***********************Check for ACK failure  error************************************/

	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_AF);
	if(temp1  && temp2)
	{
		//This is ACK failure error

		//Implement the code to clear the ACK failure error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_AF);

		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_AF);
	}

/***********************Check for Overrun/underrun error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_OVR);
	if(temp1  && temp2)
	{
		//This is Overrun/underrun

		//Implement the code to clear the Overrun/underrun error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_OVR);

		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_OVR);
	}

/***********************Check for Time out error************************************/
	temp1 = (pI2CHandle->pI2Cx->SR1) & ( 1 << I2C_SR1_TIMEOUT);
	if(temp1  && temp2)
	{
		//This is Time out error

		//Implement the code to clear the Time out error flag
		pI2CHandle->pI2Cx->SR1 &= ~( 1 << I2C_SR1_TIMEOUT);


		//Implement the code to notify the application about the error
		I2C_ApplicationEventCallback(pI2CHandle,I2C_ERROR_TIMEOUT);
	}

}

void I2C_IRQinterruptconfg(uint8_t IRQNumber,uint8_t ENorDI)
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
void I2C_IRQPriorityconfg(uint8_t IRQNumber,uint8_t IRQPriority)
{
	uint8_t iprx = IRQNumber/4;
	uint8_t iprx_section = IRQNumber%4;
	uint8_t shift_amount = (8*iprx_section) + (8 - NO_PR_BITS_IMPLEMENTED);
	*(NVIC_PR_BASE_ADDR + (iprx)) |= ( IRQPriority << shift_amount);
}

void I2C_PeripheralControl(I2C_REGDEF_t *pI2Cx, uint8_t ENorDI)
{
	if(ENorDI == ENABLE)
	{
		pI2Cx->CR1 |= (1 << I2C_CR1_PE);
	}
	else
	{
		pI2Cx->CR1 &= ~(1 << I2C_CR1_PE);
	}
}
void I2C_CloseReceiveData(I2C_Handle_t *pI2CHandle)
{
	//Disable ITBUFEN CTRL BIT
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);

	//DISABLE ITEVTEN CTRL BIT
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);

	pI2CHandle->TxRxState = I2C_READY;
	pI2CHandle->RxLen = 0;
	pI2CHandle->RxSize = 0;
	pI2CHandle->pRxBuffer = NULL;

	if(pI2CHandle->I2C_Config.I2C_ACKControl == I2C_ACK_ENABLE)
	{
		I2C_ManageAcking(pI2CHandle->pI2Cx, ENABLE);
	}

}

void I2C_CloseSendData(I2C_Handle_t *pI2CHandle)
{
	//Disable ITBUFEN CTRL BIT
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITBUFEN);

	//DISABLE ITEVTEN CTRL BIT
	pI2CHandle->pI2Cx->CR2 &= ~(1 << I2C_CR2_ITEVTEN);

	pI2CHandle->TxRxState = I2C_READY;
	pI2CHandle->pTxBuffer = NULL;
	pI2CHandle->TxLen = 0;
}

void I2C_SlaveEnableDisableCallbackEvents(I2C_REGDEF_t *pI2Cx,uint8_t EnorDi)
{
	if(EnorDi == ENABLE)
	{
		//Implement the code to enable ITBUFEN Control Bit
		pI2Cx->CR2 |= ( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2Cx->CR2 |= ( 1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2Cx->CR2 |= ( 1 << I2C_CR2_ITERREN);
	}
	else
	{
		pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITBUFEN);

		//Implement the code to enable ITEVFEN Control Bit
		pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITEVTEN);

		//Implement the code to enable ITERREN Control Bit
		pI2Cx->CR2 &= ~( 1 << I2C_CR2_ITERREN);
	}
}


