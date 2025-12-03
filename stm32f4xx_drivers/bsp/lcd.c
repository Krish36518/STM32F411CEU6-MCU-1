#include "lcd.h"

static void write_4bits(uint8_t i);
static void lcd_enable(void);


void lcd_send_command(uint8_t cmd)
{
	//set RS pin to 0
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_RESET);

	//Set RW pin to 0
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);

	write_4bits(cmd >> 4);

	write_4bits(cmd & 0x0F);
}

void lcd_send_char(uint8_t data)
{
	//set RS pin to 1
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_SET);

	//Set RW pin to 0
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);

	write_4bits(data >> 4);

	write_4bits(data & 0x0F);
}



void lcd_init(void)
{
	//Configyre the gpio pins for lcd configuration

	GPIO_Handle_t lcd_signal;

	lcd_signal.pGPIOx =LCD_GPIO_PORT;
	lcd_signal.GPIO_Pinconfg.GPIO_PinMode = GPIO_MODE_OUT;
	lcd_signal.GPIO_Pinconfg.GPIO_PinOPTYPE = GPIO_OP_TYPE_PP;
	lcd_signal.GPIO_Pinconfg.GPIO_PinPuPdControl = GPIO_NO_PUPD;
	lcd_signal.GPIO_Pinconfg.GPIO_PinSpeed = GPIO_OP_SPEED_FS;
	lcd_signal.GPIO_Pinconfg.GPIO_PinNumber = LCD_GPIO_RS;
	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_Pinconfg.GPIO_PinNumber = LCD_GPIO_RW;
	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_Pinconfg.GPIO_PinNumber = LCD_GPIO_EN;
	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_Pinconfg.GPIO_PinNumber = LCD_GPIO_D4;
	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_Pinconfg.GPIO_PinNumber = LCD_GPIO_D5;
	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_Pinconfg.GPIO_PinNumber = LCD_GPIO_D6;
	GPIO_Init(&lcd_signal);

	lcd_signal.GPIO_Pinconfg.GPIO_PinNumber = LCD_GPIO_D7;
	GPIO_Init(&lcd_signal);

	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_EN, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D4, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D5, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D6, GPIO_PIN_RESET);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D7, GPIO_PIN_RESET);


	//LCD INITIALISATION

	mdelay(40);

	//RS = 0
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RS, GPIO_PIN_RESET);

	//RW = 0, WRITING TO LCD
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_RW, GPIO_PIN_RESET);

	//Now we have to initialise D7,D6,D5,D4 as 0011
	write_4bits(0x3);

	mdelay(5);

	write_4bits(0x3);

	udelay(150);

	write_4bits(0x3);
	write_4bits(0x2);

	//Function Send Command
	lcd_send_command(LCD_CMD_4DL__2N_5X8F);

	//Display on and cursor on
	lcd_send_command(LCD_CMD_DON_CURON);

	lcd_display_clear();

	//entry mode set
	lcd_send_command(LCD_CMD_INCADD);

}

static void write_4bits(uint8_t i)
{
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D4,(( i >> 0) & 0x1));
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D5,(( i >> 1) & 0x1));
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D6,(( i >> 2) & 0x1));
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_D7,(( i >> 3) & 0x1));

	lcd_enable();
}

static void lcd_enable(void)
{
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_EN, GPIO_PIN_SET);
	udelay(10);
	GPIO_WriteToOutputPin(LCD_GPIO_PORT, LCD_GPIO_EN, GPIO_PIN_RESET);
	udelay(100);
}

void lcd_display_clear(void)
{
	lcd_send_command(LCD_CMD_DIS_CLEAR);

	mdelay(2);
}

void mdelay(uint32_t cnt)
{
	for(uint32_t i = 0; i < (cnt * 1000);i++);
}
void udelay(uint32_t cnt)
{
	for(uint32_t i = 0; i < cnt ;i++);
}
