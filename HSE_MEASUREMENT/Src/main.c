
#include <stdint.h>

#define RCC_BASE_ADDR        0x40023800UL
#define RCC_CR_REG_OFFSET    0x00
#define RCC_CR_REG_ADDR      (RCC_BASE_ADDR + RCC_CR_REG_OFFSET)

#define RCC_CFGR_REG_OFFSET  0x08
#define RCC_CFGR_REG_ADDR    (RCC_BASE_ADDR + RCC_CFGR_REG_OFFSET)

#define GPIOA_BASE_ADDR      0x40020000UL


int main(void)
{
    uint32_t *phseon = (uint32_t*)RCC_CR_REG_ADDR;
    *phseon |= (1<<16);

    while(!(*phseon & (1<<17)));

    uint32_t *prcccfgrreg = (uint32_t*)RCC_CFGR_REG_ADDR;
    *prcccfgrreg |= (1<<0);

   *prcccfgrreg |= (1<<22);

   *prcccfgrreg |= (1 << 26);
   *prcccfgrreg |= (1 << 25);

   uint32_t *prccahb1enr = (uint32_t*)(RCC_BASE_ADDR + 0x30);
   *prccahb1enr |= (1<<0);


   uint32_t *gpioamodereg = (uint32_t*)(GPIOA_BASE_ADDR + 0x00);
   *gpioamodereg &= ~(0x3 <<16);
   *gpioamodereg |= (0x2 <<16);

   uint32_t *gpioaaltfunhighreg = (uint32_t*)(GPIOA_BASE_ADDR + 0x24);
   *gpioaaltfunhighreg &= ~(0xf << 0);
   for(;;);
}

