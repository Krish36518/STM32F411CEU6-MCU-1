

#include <stdint.h>
#define ADC_BASE_ADDR     0x40012000UL
#define CR1_OFFSET        0x04
#define ADC_CR1_REG_ADDR  (ADC_BASE_ADDR + CR1_OFFSET )
#define RCC_BASE_ADDR        0x40023800UL
#define RCC_APB2_ENR_OFFSET  0x44
#define RCC_APB2_ENR_ADDR    (RCC_BASE_ADDR + RCC_APB2_ENR_OFFSET)
int main(void)
{
    uint32_t *pAdcCr1Reg = (uint32_t*)ADC_CR1_REG_ADDR;
    uint32_t *pRccApb2Enr = (uint32_t*)RCC_APB2_ENR_ADDR ;

    //Enable the clock first
    *pRccApb2Enr |= (1<<8);

    //Modify adc1 register
    *pAdcCr1Reg |= (1<<8);
	for(;;);
}
