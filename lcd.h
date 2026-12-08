#ifndef LCD_H_
#define LCD_H_


#include <avr/io.h>
#include <stdio.h>
#include <stdint.h>

#define LCD_ADDR 0x27			//I2C address

#define LCD_RESET  0x01			// Pin functions Clear display
#define LCD_ENABLE  0x04		// Pin functions
#define LCD_ENTRY_MODE 0x06		//Pin function Entry mode
#define LCD_BLANK  0x08			// Pin functions Display off Cursor off
#define LCD_CURSOR_OFF  0x0C	// Pin functions Display on Cursor off
#define LCD_LINES 0x28			// Pin functions 4-bit, 2 line

#endif /* LCD_H_ */