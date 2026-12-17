#ifndef LCD_H_
#define LCD_H_

#include <avr/io.h>
#include <stdint.h>

#define LCD_ADDR        0x27U
#define LCD_RESET       0x01U
#define LCD_ENABLE      0x04U
#define LCD_ENTRY_MODE  0x06U
#define LCD_BLANK       0x08U
#define LCD_CURSOR_OFF  0x0CU
#define LCD_LINES       0x28U

void I2C_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
void I2C_Write(uint8_t data);
void I2C_Send(uint8_t data);

void LCD_WriteNibble(uint8_t nibble, uint8_t mode);
void LCD_Send(uint8_t data, uint8_t mode);
void LCD_Command(uint8_t command);
void LCD_Char(char character);
void LCD_String(const char *string);
void LCD_SetCursor(uint8_t column, uint8_t row);
void LCD_Clear(void);
void LCD_Init(void);

#endif
