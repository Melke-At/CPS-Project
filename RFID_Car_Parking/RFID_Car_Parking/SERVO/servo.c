
#include <avr/io.h>
#include <stdint.h>

#include "servo.h"

void Servo_Init(void)
{
	// PB1 = OC1A = Timer1 PWM output
	DDRB |= (1 << DDB1);

	// Timer1 Fast PWM Mode 14
	// TOP = ICR1

	TCCR1A = (1 << COM1A1) |
	(1 << WGM11);

	TCCR1B = (1 << WGM13) |
	(1 << WGM12) |
	(1 << CS11);

	// 20 ms period at 16 MHz / 8
	ICR1 = 39999;

	// Initial servo position: 90 degrees
	OCR1A = 3000;
}

void Servo_SetAngle(uint8_t angle)
{
	uint16_t pulse;

	// Limit angle to 180 degrees
	if (angle > 180)
	{
		angle = 180;
	}

	// Map 0-180 degrees to 1000-2000 us
	pulse = 1000 + ((uint32_t)angle * 1000) / 180;

	// Timer tick = 0.5 us
	OCR1A = pulse * 2;
}
