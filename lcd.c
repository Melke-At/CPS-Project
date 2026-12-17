#include "config.h"
#include "lcd.h"

#include <util/delay.h>

/*
 * LCD driver adapted from the user's uploaded led_initial.c.
 * Assumes a PCF8574-style backpack at 7-bit I2C address 0x27
 * with the same expander-bit mapping as the supplied code.
 */

void I2C_Init(void)
{
    TWSR0 = 0x00;       /* Prescaler = 1 */
    TWBR0 = 72;         /* 100 kHz at 16 MHz */
    TWCR0 = (1U << TWEN);
}

void I2C_Start(void)
{
    TWCR0 = (1U << TWINT) | (1U << TWSTA) | (1U << TWEN);
    while (!(TWCR0 & (1U << TWINT)))
    {
        /* Wait for START condition. */
    }
}

void I2C_Stop(void)
{
    TWCR0 = (1U << TWINT) | (1U << TWSTO) | (1U << TWEN);
    _delay_us(10);
}

void I2C_Write(uint8_t data)
{
    TWDR0 = data;
    TWCR0 = (1U << TWINT) | (1U << TWEN);
    while (!(TWCR0 & (1U << TWINT)))
    {
        /* Wait for byte transmission. */
    }
}

void I2C_Send(uint8_t data)
{
    I2C_Start();
    I2C_Write((uint8_t)(LCD_ADDR << 1));
    I2C_Write(data);
    I2C_Stop();
}

void LCD_WriteNibble(uint8_t nibble, uint8_t mode)
{
    uint8_t data = (uint8_t)((nibble & 0xF0U) | mode | LCD_BLANK);

    I2C_Send((uint8_t)(data | LCD_ENABLE));
    I2C_Send(data);
    _delay_us(50);
}

void LCD_Send(uint8_t data, uint8_t mode)
{
    LCD_WriteNibble((uint8_t)(data & 0xF0U), mode);
    LCD_WriteNibble((uint8_t)(data << 4), mode);
}

void LCD_Command(uint8_t command)
{
    LCD_Send(command, 0);
    _delay_ms(2);
}

void LCD_Char(char character)
{
    LCD_Send((uint8_t)character, LCD_RESET);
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
    uint8_t address = (row == 0U) ? 0x00U : 0x40U;
    address = (uint8_t)(address + column);
    LCD_Command((uint8_t)(0x80U | address));
}

void LCD_Clear(void)
{
    LCD_Command(LCD_RESET);
    _delay_ms(2);
}

void LCD_Init(void)
{
    _delay_ms(50);

    /* Initialise the display in 4-bit mode. */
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
