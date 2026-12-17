#include "config.h"
#include "ultrasonic.h"

#include <util/delay.h>

/*
 * Timer3 is used as a temporary free-running stopwatch for echo pulse width.
 * At 16 MHz / 8, one Timer3 count is 0.5 us.
 * 60000 counts = 30 ms, safely below the 16-bit timer wrap interval.
 */
#define ECHO_TIMEOUT_TICKS 60000U

static uint16_t ultrasonic_measure(uint8_t trigger_bit,
                                   uint8_t echo_bit,
                                   volatile uint8_t *trigger_port,
                                   volatile uint8_t *echo_pin)
{
    uint16_t start_count;
    uint16_t end_count;
    uint16_t pulse_ticks;

    /* Ensure trigger is low before issuing the pulse. */
    *trigger_port &= (uint8_t)~(1U << trigger_bit);
    _delay_us(3);

    *trigger_port |= (1U << trigger_bit);
    _delay_us(10);
    *trigger_port &= (uint8_t)~(1U << trigger_bit);

    /* Start Timer3 at 2 MHz. */
    TCCR3A = 0;
    TCCR3B = 0;
    TCNT3 = 0;
    TIFR3 = (1U << TOV3);
    TCCR3B = (1U << CS31);

    /* Wait for the echo rising edge. */
    while (((*echo_pin) & (1U << echo_bit)) == 0U)
    {
        if (TCNT3 >= ECHO_TIMEOUT_TICKS)
        {
            TCCR3B = 0;
            return 0;
        }
    }

    start_count = TCNT3;

    /* Wait for the echo falling edge. */
    while (((*echo_pin) & (1U << echo_bit)) != 0U)
    {
        if (TCNT3 >= ECHO_TIMEOUT_TICKS)
        {
            TCCR3B = 0;
            return 0;
        }
    }

    end_count = TCNT3;
    TCCR3B = 0;

    pulse_ticks = (uint16_t)(end_count - start_count);

    /* HC-SR04: approximately 58 us per centimetre.
       Timer3 count = 0.5 us, so centimetres ~= ticks / 116. */
    return (uint16_t)((pulse_ticks + 58U) / 116U);
}

void ultrasonic_init(void)
{
    EXIT_TRIG_DDR |= (1U << EXIT_TRIG_BIT);
    EXIT_TRIG_PORT &= (uint8_t)~(1U << EXIT_TRIG_BIT);
    EXIT_ECHO_DDR &= (uint8_t)~(1U << EXIT_ECHO_BIT);

    SAFETY_TRIG_DDR |= (1U << SAFETY_TRIG_BIT);
    SAFETY_TRIG_PORT &= (uint8_t)~(1U << SAFETY_TRIG_BIT);
    SAFETY_ECHO_DDR &= (uint8_t)~(1U << SAFETY_ECHO_BIT);

    TCCR3A = 0;
    TCCR3B = 0;
    TCNT3 = 0;
}

uint16_t ultrasonic_read_exit(void)
{
    return ultrasonic_measure(EXIT_TRIG_BIT, EXIT_ECHO_BIT,
                              &EXIT_TRIG_PORT, &EXIT_ECHO_PINREG);
}

uint16_t ultrasonic_read_safety(void)
{
    return ultrasonic_measure(SAFETY_TRIG_BIT, SAFETY_ECHO_BIT,
                              &SAFETY_TRIG_PORT, &SAFETY_ECHO_PINREG);
}
