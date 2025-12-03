

#include <stdint.h>



#include <stdint.h>

#define RCC_BASE_ADDR        0x40023800UL
#define RCC_CFGR_REG_OFFSET  0x08
#define RCC_CFGR_REG_ADDR    (RCC_BASE_ADDR + RCC_CFGR_REG_OFFSET)

#define GPIOA_BASE_ADDR      0x40020000UL


int main(void)
{
    uint32_t *pCfgrRegAddr = (uint32_t*)RCC_CFGR_REG_ADDR;
    *pCfgrRegAddr &= ~(0x3 << 21);

    *pCfgrRegAddr |= (1 << 26);
    *pCfgrRegAddr |= (1 << 25);

    uint32_t *prccahb1enr = (uint32_t*)(RCC_BASE_ADDR + 0x30);
    *prccahb1enr |= (1<<0);


    uint32_t *gpioamodereg = (uint32_t*)(GPIOA_BASE_ADDR + 0x00);
    *gpioamodereg &= ~(0x3 <<16);
    *gpioamodereg |= (0x2 <<16);

    uint32_t *gpioaaltfunhighreg = (uint32_t*)(GPIOA_BASE_ADDR + 0x24);
    *gpioaaltfunhighreg &= ~(0xf << 0);
	for(;;);
}
