
#ifndef INC_STM32F411XX_GPIO_DRIVER_H_
#define INC_STM32F411XX_GPIO_DRIVER_H_

#include "stm32f411xx.h"

typedef struct
{
	uint8_t GPIO_PinNumber;        /*Possible values from @GPIO_PIN_NUMBERS*/
	uint8_t GPIO_PinMode;          /*Possible values from @GPIO_PIN_MODES */
	uint8_t GPIO_PinSpeed;         /*Possible values from @GPIO_PIN_OUTPUT_SPEED*/
	uint8_t GPIO_PinPuPdControl;   /*Possible values from @GPIO_PIN_PUPD*/
	uint8_t GPIO_PinOPTYPE;        /*Possible values from @GPIO_PIN_OUTPUT_TYPES*/
	uint8_t GPIO_PinAltFunMode;
}GPIO_Pinconfg_t;


typedef struct
{
	GPIO_REGDEF_t *pGPIOx;  /*Holds the base addrss of port to which gpio pin belongs*/
	GPIO_Pinconfg_t GPIO_Pinconfg;  /*Holds GPIO pin configurations*/
}GPIO_Handle_t;

/*gpio pin numbers
 * @GPIO_PIN_NUMBERS
 */
#define GPIO_PIN_NO_0           0
#define GPIO_PIN_NO_1           1
#define GPIO_PIN_NO_2           2
#define GPIO_PIN_NO_3           3
#define GPIO_PIN_NO_4           4
#define GPIO_PIN_NO_5           5
#define GPIO_PIN_NO_6           6
#define GPIO_PIN_NO_7           7
#define GPIO_PIN_NO_8           8
#define GPIO_PIN_NO_9           9
#define GPIO_PIN_NO_10          10
#define GPIO_PIN_NO_11          11
#define GPIO_PIN_NO_12          12
#define GPIO_PIN_NO_13          13
#define GPIO_PIN_NO_14          14
#define GPIO_PIN_NO_15          15


/*GPIO PIN MODES
 *@GPIO_PIN_MODES
 * */
#define GPIO_MODE_IN           0
#define GPIO_MODE_OUT          1
#define GPIO_MODE_ALTFN        2
#define GPIO_MODE_ANALOG       3
#define GPIO_MODE_IT_FT        4       /*These are interrupt modes for edges triggering*/
#define GPIO_MODE_IT_RT        5
#define GPIO_MODE_IT_RFT       6

/*GPIO PORT OUTPUT TYPE
 * @GPIO_PIN_OUTPUT_TYPES*/
#define GPIO_OP_TYPE_PP        0
#define GPIO_OP_TYPE_OD        1

/*GPIO PORT OUTPUT SPEEDS
 * @GPIO_PIN_OUTPUT_SPEED
 * */
#define GPIO_OP_SPEED_LS       0
#define GPIO_OP_SPEED_MS       1
#define GPIO_OP_SPEED_FS       2
#define GPIO_OP_SPEED_HS       3

/*GPIO PULL UP AND PULL DOWN CONFIGURATION
 * @GPIO_PIN_PUPD
 * */

#define GPIO_NO_PUPD           0
#define GPIO_PIN_PU            1
#define GPIO_PIN_PD            2

/*peripheral clock control*/
void GPIO_PeriClockControl(GPIO_REGDEF_t *pGPIOx, uint8_t ENorDI);

/*In it and de-init*/

void GPIO_Init(GPIO_Handle_t *pGPIOHandle);
void GPIO_DeInit(GPIO_REGDEF_t *pGPIOx);
/* Read and Write*/
uint8_t GPIO_ReadFromInputPin(GPIO_REGDEF_t *pGPIOx,uint8_t PinNumber);
uint16_t GPIO_ReadFromInputPort(GPIO_REGDEF_t *pGPIOx);
void GPIO_WriteToOutputPin(GPIO_REGDEF_t *pGPIOx,uint8_t PinNumber,uint8_t Value);
void GPIO_WriteToOutputPort(GPIO_REGDEF_t *pGPIOx,uint16_t Value);
void GPIO_ToggleOutputPin(GPIO_REGDEF_t *pGPIOx,uint8_t PinNumber);

/*IRQ Config and Handling*/
void GPIO_IRQinterruptconfg(uint8_t IRQNumber,uint8_t ENorDI);
void GPIO_IRQPriorityconfg(uint8_t IRQNumber,uint8_t IRQPriority);
void GPIO_IRQHandling(uint8_t PinNumber);








#endif /* INC_STM32F411XX_GPIO_DRIVER_H_ */
