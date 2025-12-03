/*
 * 010i2c_mmaster_senddata_testing.c
 *
 *  Created on: Aug 19, 2025
 *      Author: Krish
 */

#include <stdio.h>
#include <string.h>
#include "stm32f411xx.h"

I2C_Handle_t I2C1Handle;
#define SLAVE_ADDR      0x68
# define MY_ADDR        SLAVE_ADDR

uint8_t Tx_buf[32] = "Hey Krish here" ;

void delay(void)
{
	for(uint32_t i = 0; i <500000/2;i++);
}

/*
 * SCL - PB6
 * SDA - PB7
 *
 */
void I2C1_GPIOInits(void)
{
	GPIO_Handle_t I2CPins;
	I2CPins.pGPIOx = GPIOB;
	I2CPins.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_ALTFN;
	I2CPins.GPIO_Pinconfg.GPIO_PinAltFunMode = 4;
	I2CPins.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_OD;
	I2CPins.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_PIN_PU;
	I2CPins.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_MS;

    //FOR SCL
	I2CPins.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_6;
	GPIO_Init(&I2CPins);

	//For SDA
	I2CPins.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_7;
	GPIO_Init(&I2CPins);




}
void I2C1_Inits(void)
{
	I2C1Handle.pI2Cx = I2C1;
	I2C1Handle.I2C_Config.I2C_ACKControl = 1;
	I2C1Handle.I2C_Config.I2C_DeviceAddress = MY_ADDR; // Give any value except for reserved
	I2C1Handle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2;
	I2C1Handle.I2C_Config.I2C_SCLSPEED = I2C_SCLSPEED_SM;

	I2C_Init(&I2C1Handle);
}

//void GPIO_ButtonInit(void)
//{
//        GPIO_Handle_t GPIObtn;
//
//	    GPIObtn.pGPIOx = GPIOA;
//		GPIObtn.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_0;
//		GPIObtn.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_IN;
//		GPIObtn.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;
//		GPIObtn.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_PIN_PU;
//
//		GPIO_Init(&GPIObtn);
//}
int main(void)
{

	I2C1_GPIOInits();


	//GPIO_ButtonInit();

	I2C1_Inits();

	//I2C IRQ Configurations
	I2C_IRQinterruptconfg(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQinterruptconfg(IRQ_NO_I2C1_ER, ENABLE);

	I2C_SlaveEnableDisableCallbackEvents(I2C1,ENABLE);

	I2C_PeripheralControl(I2C1, ENABLE);

	I2C_ManageAcking(I2C1, ENABLE);

	while(1);
}


void I2C1_EV_IRQHandler(void)
{
	I2C_EV_IRQHandling(&I2C1Handle);
}

void I2C1_ER_IRQHandler(void)
{
	I2C_ER_IRQHandling(&I2C1Handle);
}

uint8_t Commandcode = 0;
uint8_t Cnt = 0;
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,uint8_t AppEv)
{
	if(AppEv == I2C_EV_DATA_REQ)
	{
		//Master wants some data, slave has to send it
		if(Commandcode == 0x51)
		{
			I2C_SlaveSendData(pI2CHandle->pI2Cx, strlen((char*)Tx_buf));
		}
		else if( Commandcode == 0x52)
		{
			I2C_SlaveSendData(pI2CHandle->pI2Cx,Tx_buf[Cnt++]);
		}
	}
	else if(AppEv == I2C_EV_DATA_RCV)
	{
		//Data is waiting for slave to be read
		Commandcode = I2C_SlaveReceiveData(pI2CHandle->pI2Cx);
	}
	else if(AppEv == I2C_ERROR_AF)
	{
		//this happens only during slave tx, master needs no more data
		Commandcode = 0xff;
		Cnt = 0;
	}
	else if(AppEv == I2C_EV_STOP)
	{
		//This happens only during slave rcv,Master has ended the commuication with the slave

	}
}
