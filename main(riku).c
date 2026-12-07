//example program with a interrupt system for the rfid and periodic detection of exit sensor

#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>
#include <avr/power.h>

volatile uint8_t exit_check_flag = 0;
volatile uint8_t rfid_flag = 0;

// Timer2 interrupt: periodic exit check
ISR(TIMER2_COMPA_vect)
{
	exit_check_flag = 1;
}

// Entrance RFID interrupt on INT0
ISR(INT0_vect)
{
	rfid_flag = 1;
}

void timer2_init(void)
{
	// Timer2 CTC mode
	TCCR2A = (1 << WGM21);

	// Prescaler 1024
	TCCR2B = (1 << CS22) |
	(1 << CS21) |
	(1 << CS20);

	// Compare match value
	OCR2A = 124;

	// Enable compare match interrupt
	TIMSK2 |= (1 << OCIE2A);
}

void enter_sleep(void)
{
	cli();

	set_sleep_mode(SLEEP_MODE_IDLE);

	sleep_enable();

	sei();
	sleep_cpu();

	sleep_disable();
}

int main(void)
{
	timer2_init();

	// Configure INT0 for RFID interrupt
	DDRD &= ~(1 << DDD2);

	EICRA |= (1 << ISC01);
	EICRA &= ~(1 << ISC00);

	EIFR |= (1 << INTF0);
	EIMSK |= (1 << INT0);

	sei();

	while (1)
	{
		if (rfid_flag)
		{
			rfid_flag = 0;

			// Read RFID card
			// Check authorization
			// Check available parking spaces
			// Open entrance gate if authorized
		}

		if (exit_check_flag)
		{
			exit_check_flag = 0;

			// Trigger exit ultrasonic sensor
			// Measure distance
			// Check if car is present

			// If car detected:
			// Process exit and open gate
		}

		enter_sleep();
	}
}
