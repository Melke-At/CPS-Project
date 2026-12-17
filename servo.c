#include "config.h"
#include "servo.h"

#include <avr/interrupt.h>
#include <stdint.h>
#include <util/atomic.h>

static void servo_set_pulse_us(uint16_t pulse_us)
{
    /* Timer1 runs at 2 MHz (0.5 us per count) with a prescaler of 8. */
    uint16_t compare_value = (uint16_t)(pulse_us * 2U);

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        OCR1B = compare_value;
    }
}

ISR(TIMER1_COMPA_vect)
{
    /* Start each servo pulse at the beginning of the 20 ms frame. */
    SERVO_PORT |= (1U << SERVO_BIT);
}

ISR(TIMER1_COMPB_vect)
{
    /* End the pulse after the selected pulse width. */
    SERVO_PORT &= (uint8_t)~(1U << SERVO_BIT);
}

void servo_init(void)
{
    SERVO_DDR |= (1U << SERVO_BIT);
    SERVO_PORT &= (uint8_t)~(1U << SERVO_BIT);

    /* Timer1 CTC: 16 MHz / 8 = 2 MHz; 40000 counts = 20 ms. */
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;
    OCR1A = 39999;
    OCR1B = (uint16_t)(SERVO_CLOSED_US * 2U);

    TIFR1 = (1U << OCF1A) | (1U << OCF1B);
    TIMSK1 = (1U << OCIE1A) | (1U << OCIE1B);

    TCCR1B = (1U << WGM12) | (1U << CS11);
}

void servo_open(void)
{
    servo_set_pulse_us(SERVO_OPEN_US);
}

void servo_close(void)
{
    servo_set_pulse_us(SERVO_CLOSED_US);
}
