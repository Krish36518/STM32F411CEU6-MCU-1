#include <stdio.h>
#include "stm32f411xx.h"
#include "string.h"



void GPIO_SWO(void);

int main(void)
{
	setvbuf(stdout, NULL, _IONBF, 0);

	printf("Hey");
	while(1);
}
//void GPIO_SWO(void)
//{
//    GPIO_Handle_t gpio;
//    memset(&gpio, 0, sizeof(gpio));
//
//    gpio.pGPIOx = GPIOB;
//    gpio.GPIO_Pinconfg.GPIO_PinNumber = GPIO_PIN_NO_3;
//    gpio.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_ALTFN;
//    gpio.GPIO_Pinconfg.GPIO_PinAltFunMode = 0;  // AF0 for SWO
//    gpio.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_PP;
//    gpio.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_NO_PUPD;
//    gpio.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;
//
//    GPIO_Init(&gpio);

    // Enable SWO trace output
//    CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
//    ITM->LAR  = 0xC5ACCE55; // Unlock
//    ITM->TCR  = ITM_TCR_ITMENA_Msk | ITM_TCR_TSENA_Msk;
//    ITM->TER  = 1;
//}


