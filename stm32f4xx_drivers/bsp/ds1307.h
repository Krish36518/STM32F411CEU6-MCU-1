

#include "stm32f411xx.h"

#ifndef DS1307_H_
#define DS1307_H_

//Application Configuration Macros
#define DS1307_I2C					 I2C1
#define DS1307_GPIO_PORT		     GPIOB
#define DS1307_I2C_SDA_PIN           GPIO_PIN_NO_7
#define DS1307_I2C_SCL_PIN           GPIO_PIN_NO_6
#define DS1307_I2C_SPEED			 I2C_SCLSPEED_SM
#define DS1307_I2C_PUPD              GPIO_PIN_PU


#define DS1307_ADDR_SEC              0x000
#define DS1307_ADDR_MIN              0x001
#define DS1307_ADDR_HOUR             0x002
#define DS1307_ADDR_DAY              0x003
#define DS1307_ADDR_DATE             0x004
#define DS1307_ADDR_MONTH            0x005
#define DS1307_ADDR_YEAR             0x006

#define TIME_FORMAT_12HRS_AM         0
#define TIME_FORMAT_12HRS_PM         1
#define TIME_FORMAT_24HRS            2

#define DS1307_I2C_ADDRESS           0x68

#define SUNDAY                       1
#define MONDAY                       2
#define TUESDAY                      3
#define WEDNESDAY                    4
#define THURSDAY                     5
#define FRIDAY                       6
#define SATURDAY                     7

typedef struct
{
	uint8_t date;
	uint8_t day;
	uint8_t month;
	uint8_t year;
}RTC_DATE_t;

typedef struct
{
	uint8_t seconds;
	uint8_t minutes;
	uint8_t hour;
	uint8_t time_format;
}RTC_TIME_t;

uint8_t ds1307_init();

void ds1307_set_current_date(RTC_DATE_t *);
void ds1307_get_current_date(RTC_DATE_t *);

void ds1307_set_current_time(RTC_TIME_t *);
void ds1307_get_current_time(RTC_TIME_t *);




#endif /* DS1307_H_ */

