#define F_CPU 16000000UL
#include <util/delay.h>
#include "lcd.h"

void I2C_Init(void)
{
	TWSR0 = 0x00;       // Prescaler = 1
	TWBR0 = 72;          // SCL = 100 kHz
	TWCR0 = (1 << TWEN0);
}

void I2C_Start(void)
{
	TWCR0 = (1 << TWINT0) | (1 << TWSTA0) | (1 << TWEN0);
	while (!(TWCR0 & (1 << TWINT0)));
}

void I2C_Stop(void)
{
	TWCR0 = (1 << TWINT0) | (1 << TWSTO0) | (1 << TWEN0);
	_delay_us(10);
}

void I2C_Write(uint8_t data)
{
	TWDR0 = data;
	TWCR0 = (1 << TWINT0) |
	(1 << TWEN0);
	while (!(TWCR0 & (1 << TWINT0)));
}

void I2C_Send(uint8_t data)
{
	I2C_Start();
	I2C_Write(LCD_ADDR << 1);
	I2C_Write(data);
	I2C_Stop();
}


void LCD_WriteNibble(uint8_t nibble, uint8_t mode)
{
	uint8_t data = (nibble & 0xF0) | mode | LCD_BLANK;
	I2C_Send(data | LCD_ENABLE);
	I2C_Send(data);
	_delay_us(50);
}

void LCD_Send(uint8_t data, uint8_t mode)
{
	LCD_WriteNibble(data & 0xF0, mode);
	LCD_WriteNibble(data << 4, mode);
}

void LCD_Command(uint8_t command)
{
	LCD_Send(command, 0);
	_delay_ms(2);
}

void LCD_Char(char character)
{
	LCD_Send(character, LCD_RESET);
}

void LCD_String(const char *string)
{
	while (*string)
	{
		LCD_Char(*string++);
	}
}

void LCD_SetCursor(uint8_t column, uint8_t row)
{
	uint8_t address;
	if (row == 0)
	address = 0x00;
	else
	address = 0x40;
	address += column;
	LCD_Command(0x80 | address);
}

void LCD_Clear(void)
{
	LCD_Command(LCD_RESET);
	_delay_ms(2);
}

void LCD_Init(void)
{
	_delay_ms(50);

	// Initialize LCD in 4-bit mode
	LCD_WriteNibble(0x30, 0);
	_delay_ms(5);

	LCD_WriteNibble(0x30, 0);
	_delay_us(150);

	LCD_WriteNibble(0x30, 0);
	LCD_WriteNibble(0x20, 0);

	LCD_Command(LCD_LINES);
	LCD_Command(LCD_CURSOR_OFF);
	LCD_Command(LCD_ENTRY_MODE);

	LCD_Clear();
}