
#include <avr/io.h>
#define F_CPU 16000000UL
#include <util/delay.h>
#include "gpio_macros.h"
#define LED_MASK 0x3C

int main(void)
{
	DDRD = LED_MASK;		
	
		uint8_t a = 0b1100;
		uint8_t b = 0b1010;
	while (1)
	{
		show_nibble(a & b);
		_delay_ms(2000);
		
		show_nibble(a | b);
		_delay_ms(2000);
		
		show_nibble(a ^ b);
		_delay_ms(2000);
	
		
	
	}
}
void show_nibble(uint8_t v)
{
	PORTD = (PORTD & ~LED_MASK) | ((v & 0x0F) << 2);
}
