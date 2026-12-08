#define F_CPU 16000000UL
#include <util/delay.h>
#include <avr/io.h>
#include "lcd.h"
#include "led_initial.c"


int main(void)
{
	I2C_Init();
	LCD_Init();

	uint16_t counter = 0;

	char buffer[16];

	LCD_SetCursor(0, 0);
	LCD_String("Parking spots:");

	while (1)
	{
		LCD_SetCursor(0, 1);
		sprintf(buffer, "%u     ", counter);
		LCD_String(buffer);
		counter++;
		_delay_ms(1000);
	}
}

