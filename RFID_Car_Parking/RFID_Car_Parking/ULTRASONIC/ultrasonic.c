
#define F_CPU 16000000UL

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#include "ultrasonic.h"



// HC-SR04 connections
#define TRIG_PIN PD4
#define ECHO_PIN PD5

// Maximum waiting time: 30 Timer0 overflows
#define MAX_OVERFLOWS 30

// Initialize ultrasonic sensor and Timer0
void Ultrasonic_Init(void)
{
	// TRIG = output
	DDRD |= (1 << TRIG_PIN);

	// ECHO = input
	DDRD &= ~(1 << ECHO_PIN);

	// Ensure trigger starts LOW
	PORTD &= ~(1 << TRIG_PIN);

	// Timer0 normal mode
	TCCR0A = 0x00;

	// Prescaler = 64
	TCCR0B = (1 << CS01) | (1 << CS00);

	// Reset counter
	TCNT0 = 0;

	// Clear Timer0 overflow flag
	TIFR0 = (1 << TOV0);
}

// Wait for ECHO to become HIGH
static uint8_t Wait_For_Echo(void)
{
	uint8_t overflow_count = 0;

	TCNT0 = 0;
	TIFR0 = (1 << TOV0);

	while (!(PIND & (1 << ECHO_PIN)))
	{
		if (TIFR0 & (1 << TOV0))
		{
			TIFR0 = (1 << TOV0);

			overflow_count++;

			if (overflow_count >= MAX_OVERFLOWS)
			{
				return 0;
			}
		}
	}

	return 1;
}

// Measure the HIGH duration of ECHO
static uint16_t Measure_Echo_Pulse(void)
{
	uint16_t overflow_count = 0;

	TCNT0 = 0;
	TIFR0 = (1 << TOV0);

	while (PIND & (1 << ECHO_PIN))
	{
		if (TIFR0 & (1 << TOV0))
		{
			TIFR0 = (1 << TOV0);

			overflow_count++;

			if (overflow_count >= MAX_OVERFLOWS)
			{
				return 0;
			}
		}
	}

	// Include a pending overflow if one occurred
	// just before ECHO became LOW.
	if (TIFR0 & (1 << TOV0))
	{
		overflow_count++;
		TIFR0 = (1 << TOV0);
	}

	return ((uint32_t)overflow_count * 256)
	+ TCNT0;
}

// Read distance in centimeters
uint16_t Ultrasonic_ReadDistanceCm(void)
{
	// distance variable
	uint16_t distance = 0;
	
	uint16_t timer_ticks;
	uint32_t echo_time_us;

	// Ensure TRIG is LOW
	PORTD &= ~(1 << TRIG_PIN);
	_delay_us(2);

	// Send 10 us trigger pulse
	PORTD |= (1 << TRIG_PIN);
	_delay_us(10);
	PORTD &= ~(1 << TRIG_PIN);

	// Wait for ECHO rising edge
	if (!Wait_For_Echo())
	{
		return 0;
	}

	// Measure ECHO HIGH pulse
	timer_ticks = Measure_Echo_Pulse();

	if (timer_ticks == 0)
	{
		return 0;
	}

	// Timer tick = 4 us
	echo_time_us = (uint32_t)timer_ticks * 4;

	// Distance in centimeters
	return (uint16_t)(echo_time_us / 58);
	distance = (echo_time_us / 58);
	
}