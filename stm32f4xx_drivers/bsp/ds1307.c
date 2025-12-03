#include "ds1307.h"
#include <stdint.h>
#include <string.h>

static void ds1307_i2c_pin_config();
static void ds1307_i2c_config();
static void ds1307_write(uint8_t value,uint8_t reg_addr);
static uint8_t ds1307_read(uint8_t reg_addr);
static uint8_t binary_to_bcd(uint8_t value);
static uint8_t bcd_to_binary(uint8_t value);


I2C_Handle_t   g_ds1307I2CHandle;

//Returns 1 : CH = 1: Init failed
//Returns 0 : CH = 0 :Init success
uint8_t ds1307_init()
{
	// Initialise I2C PINS
	ds1307_i2c_pin_config();
	//Initialise I2C PERIPHERALS
	ds1307_i2c_config();

	//Enable I2C peripheral
	I2C_PeripheralControl(DS1307_I2C, ENABLE);

	//make clock halt = 0
	ds1307_write(0x00,DS1307_ADDR_SEC);

	//Read the clovk halt bit
	uint8_t clock_state = ds1307_read(DS1307_ADDR_SEC);

	return ((clock_state >> 7 )& 0x01);

}

void ds1307_set_current_date(RTC_DATE_t *rtc_date)
{
	ds1307_write(binary_to_bcd(rtc_date->date), DS1307_ADDR_DATE);

	ds1307_write(binary_to_bcd(rtc_date->day), DS1307_ADDR_DAY);

	ds1307_write(binary_to_bcd(rtc_date->month), DS1307_ADDR_MONTH);

	ds1307_write(binary_to_bcd(rtc_date->year), DS1307_ADDR_YEAR);
}
void ds1307_get_current_date(RTC_DATE_t *rtc_date)
{
	rtc_date->date = bcd_to_binary(ds1307_read(DS1307_ADDR_DATE));

	rtc_date->day = bcd_to_binary(ds1307_read(DS1307_ADDR_DAY));

	rtc_date->month = bcd_to_binary(ds1307_read(DS1307_ADDR_MONTH));

	rtc_date->year = bcd_to_binary(ds1307_read(DS1307_ADDR_YEAR));

}

void ds1307_set_current_time(RTC_TIME_t *rtc_time)
{
	uint8_t seconds,hrs;
	seconds = binary_to_bcd(rtc_time->seconds);
	seconds &= ~(1 << 7);
	ds1307_write(seconds, DS1307_ADDR_SEC);
	ds1307_write(binary_to_bcd(rtc_time->minutes), DS1307_ADDR_MIN);

	hrs = binary_to_bcd(rtc_time->hour);
	if(rtc_time->time_format == TIME_FORMAT_24HRS)
	{
		hrs &= ~(1 <<6);
	}
	else
	{
		hrs|= (1 << 6);
		hrs = (rtc_time->time_format == TIME_FORMAT_12HRS_PM) ? hrs | (1 <<5) : hrs & ~(1 << 5);
	}
	ds1307_write(hrs,DS1307_ADDR_HOUR);
}
void ds1307_get_current_time(RTC_TIME_t *rtc_time)
{
	uint8_t seconds, hrs;

	seconds = ds1307_read(DS1307_ADDR_SEC);

	seconds &= ~(1 << 7);

	rtc_time->seconds = bcd_to_binary(seconds);
	rtc_time->minutes = bcd_to_binary(ds1307_read(DS1307_ADDR_MIN));


	hrs = ds1307_read(DS1307_ADDR_HOUR);
	if(hrs & (1 << 6))
	{
		// 12 Hrs format
		rtc_time->time_format = !((hrs & (1 << 5)) == 0);
		hrs &= ~(0x3 << 5);
	}
	else
	{
		//24 Hrs format
		rtc_time->time_format = TIME_FORMAT_24HRS;
	}
	rtc_time->hour = bcd_to_binary(hrs);
}

static void ds1307_i2c_pin_config()
{
	GPIO_Handle_t i2c_scl;
	GPIO_Handle_t i2c_sda;

	memset(&i2c_scl,0,sizeof(i2c_scl));
	memset(&i2c_sda,0,sizeof(i2c_sda));

	i2c_sda.pGPIOx = DS1307_GPIO_PORT;
	i2c_sda.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_ALTFN;
	i2c_sda.GPIO_Pinconfg.GPIO_PinAltFunMode = 4;
	i2c_sda.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_OD;
	i2c_sda.GPIO_Pinconfg.GPIO_PinPuPdControl = DS1307_I2C_PUPD;
	i2c_sda.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;
	i2c_sda.GPIO_Pinconfg.GPIO_PinNumber = DS1307_I2C_SDA_PIN;

	GPIO_Init(&i2c_sda);

	i2c_scl.pGPIOx = DS1307_GPIO_PORT;
	i2c_scl.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_ALTFN;
	i2c_scl.GPIO_Pinconfg.GPIO_PinAltFunMode = 4;
	i2c_scl.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_OD;
	i2c_scl.GPIO_Pinconfg.GPIO_PinPuPdControl = DS1307_I2C_PUPD;
	i2c_scl.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;
	i2c_scl.GPIO_Pinconfg.GPIO_PinNumber = DS1307_I2C_SCL_PIN;

	GPIO_Init(&i2c_scl);

}


static void ds1307_i2c_config()
{
	g_ds1307I2CHandle.pI2Cx = DS1307_I2C;
	g_ds1307I2CHandle.I2C_Config.I2C_SCLSPEED = DS1307_I2C_SPEED;
	g_ds1307I2CHandle.I2C_Config.I2C_ACKControl = I2C_ACK_ENABLE;
	I2C_Init(&g_ds1307I2CHandle);
}
static void ds1307_write(uint8_t value,uint8_t reg_addr)
{
	uint8_t Tx[2];
	Tx[0] = reg_addr;
	Tx[1] = value;
	I2C_MasterSendData(&g_ds1307I2CHandle, Tx, 2, DS1307_I2C_ADDRESS, 0);
}
static uint8_t ds1307_read(uint8_t reg_addr)
{
	uint8_t data;
	I2C_MasterSendData(&g_ds1307I2CHandle, &reg_addr, 1, DS1307_I2C_ADDRESS, 0);
	I2C_MasterReceiveData(&g_ds1307I2CHandle, &data, 1, DS1307_I2C_ADDRESS, 0);

	return data;
};

static uint8_t binary_to_bcd(uint8_t value)
{
	uint8_t m,n;
	uint8_t bcd;

	bcd = value;
	if(value >= 10)
	{
		m = value / 10;
		n = value % 10;
		bcd = (m << 4) | n;
	}

	return bcd;
}
static uint8_t bcd_to_binary(uint8_t value)
{
	uint8_t m,n;
	uint8_t bin;

	m = (uint8_t)(value >> 4) * 10;
	n = value & (uint8_t)0x0F;

	bin = m + n;
	return bin;
}






