/*
 * 010i2c_mmaster_senddata_testing.c
 *
 *  Created on: Aug 19, 2025
 *      Author: Krish
 */

#include <stdio.h>
#include <string.h>
#include "stm32f411xx.h"

extern void initialise_monitor_handles();

uint8_t RxCmplt  = RESET;

I2C_Handle_t I2C1Handle;

# define MY_ADDR        0x61
#define SLAVE_ADDR      0x69

uint8_t rcv_buf[32] ;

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
	setvbuf(stdout, NULL, _IONBF, 0);

	uint8_t commandcode;
	uint8_t length;

	initialise_monitor_handles();

	printf("Application is running \n");

	I2C1_GPIOInits();


	GPIO_ButtonInit();

	I2C1_Inits();

	//I2C IRQ Configurations
	I2C_IRQinterruptconfg(IRQ_NO_I2C1_EV, ENABLE);
	I2C_IRQinterruptconfg(IRQ_NO_I2C1_ER, ENABLE);

	I2C_PeripheralControl(I2C1, ENABLE);

	I2C_ManageAcking(I2C1, ENABLE);

	while(1)
	{

		while( GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0));

		delay();

		commandcode = 0x51;

		while(I2C_MasterSendDataIT(&I2C1Handle, &commandcode, 1, SLAVE_ADDR,I2C_ENABLE_SR ) != I2C_READY);

		while(I2C_MasterReceiveDataIT(&I2C1Handle, &length, 1, SLAVE_ADDR,I2C_ENABLE_SR) != I2C_READY);

		commandcode = 0x52;
		while(I2C_MasterSendDataIT(&I2C1Handle, &commandcode, 1, SLAVE_ADDR,I2C_ENABLE_SR) != I2C_READY);

		while(I2C_MasterReceiveDataIT(&I2C1Handle, rcv_buf, length, SLAVE_ADDR,I2C_DISABLE_SR) != I2C_READY);

		RxCmplt = RESET;

		while(RxCmplt != SET);

		rcv_buf[length + 1] = '\0';

		printf("Data : %s", rcv_buf);

	}

}

void I2C1_EV_IRQHandler(void)
{
	I2C_EV_IRQHandling(&I2C1Handle);
}

void I2C1_ER_IRQHandler(void)
{
	I2C_ER_IRQHandling(&I2C1Handle);
}
void I2C_ApplicationEventCallback(I2C_Handle_t *pI2CHandle,uint8_t AppEv)
{
	if(AppEv == I2C_EV_TX_CMPLT)
	{
		printf("Tx is completed \n");
	}
	else if(AppEv == I2C_EV_RX_CMPLT)
	{
		printf("Rx is completed \n");
		RxCmplt = SET;
	}
	else if(AppEv == I2C_ERROR_AF)
	{
		printf("Eroor , ACK FAILURE");

		I2C_CloseSendData(pI2CHandle);

		I2C_GenerateStopCondition(I2C1);

		while(1);
	}
}
