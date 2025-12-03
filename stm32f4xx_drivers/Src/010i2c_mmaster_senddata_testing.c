/*
 * 010i2c_mmaster_senddata_testing.c
 *
 *  Created on: Aug 19, 2025
 *      Author: Krish
 */

#include <stdio.h>
#include <string.h>
#include "stm32f411xx.h"

I2C_Handle_t I2C2Handle;

# define MY_ADDR        0x61
#define SLAVE_ADDR      0x68

uint8_t some_data[] = "We r testing I2c Master Tx";

void delay(void)
{
	for(uint32_t i = 0; i <500000/2;i++);
}

/*
 * SCL - PB10
 * SDA - PB3
 *
 */
void I2C2_GPIOInits(void)
{
	GPIO_Handle_t I2CPins;
	I2CPins.pGPIOx = GPIOB;
	I2CPins.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_ALTFN;
    I2CPins.GPIO_Pinconfg.GPIO_PinAltFunMode = 4;
	I2CPins.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_OD;
	I2CPins.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_PIN_PU;
	I2CPins.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;

    //FOR SCL
	I2CPins.GPIO_Pinconfg.GPIO_PinNumber = 10;
	GPIO_Init(&I2CPins);

	//For SDA
	I2CPins.GPIO_Pinconfg.GPIO_PinAltFunMode = 9;
	I2CPins.GPIO_Pinconfg.GPIO_PinNumber = 9;
	GPIO_Init(&I2CPins);

//	//Clearing 4
//	memset(&I2CPins, 0, sizeof(I2CPins));
//	I2CPins.pGPIOx = GPIOB;
//
//	I2CPins.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_IN;
//	I2CPins.GPIO_Pinconfg.GPIO_PinNumber = 4;
//	I2CPins.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_OD;
//	I2CPins.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_PIN_PU;
//	I2CPins.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;

	//GPIO_Init(&I2CPins);



}
void I2C2_Inits(void)
{
	I2C2Handle.pI2Cx = I2C2;
	I2C2Handle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
	I2C2Handle.I2C_Config.I2C_DeviceAddress = MY_ADDR; // Give any value except for reserved
	I2C2Handle.I2C_Config.I2C_FMDutyCycle = I2C_FM_DUTY_2;
	I2C2Handle.I2C_Config.I2C_SCLSPEED = I2C_SCLSPEED_SM;

	I2C_Init(&I2C2Handle);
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
	I2C2_GPIOInits();

	I2C2_Inits();

	//GPIO_ButtonInit();
	GPIO_ButtonInit();
	// I2C PIN INITS



	//I2C PERIPHERAL INITS
	I2C2_Inits();

	I2C_ManageAcking(I2C2, ENABLE);

	I2C2Handle.pI2Cx->CR1 |= (1 <<10);
	//I2C PERIPHERAL CONTROL
	I2C_PeripheralControl(I2C2, ENABLE);


	while(1)
	{

		while( GPIO_ReadFromInputPin(GPIOA, GPIO_PIN_NO_0));

		delay();

		//Send data
		I2C_MasterSendData(&I2C2Handle,some_data,strlen((char*)some_data),SLAVE_ADDR);
	}

}
