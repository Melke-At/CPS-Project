#include "config.h"
#include "interrupts.h"

#include <avr/interrupt.h>
#include <util/atomic.h>

static volatile uint32_t g_system_ticks = 0;
static volatile uint8_t g_entrance_event = 0;
static volatile uint8_t g_exit_poll_event = 0;

static volatile uint8_t g_button_waiting_for_release = 0;
static volatile uint8_t g_release_timing = 0;
static uint32_t g_release_start_tick = 0;

ISR(TIMER2_COMPA_vect)
{
    g_system_ticks++;

    /* Request one exit-sensor polling cycle every 125 * 8 ms = 1 second. */
    if ((g_system_ticks % TICKS_PER_SECOND) == 0U)
    {
        g_exit_poll_event = 1;
    }
}

ISR(INT0_vect)
{
    /* Active-low button. Disable INT0 until the button has been released. */
    EIMSK &= (uint8_t)~(1U << INT0);
    g_entrance_event = 1;
    g_button_waiting_for_release = 1;
    g_release_timing = 0;
}

void interrupts_init(void)
{
    /* Timer2: CTC mode, 8 ms tick, prescaler 1024. */
    TCCR2A = (1U << WGM21);
    TCCR2B = 0;
    TCNT2 = 0;
    OCR2A = 124;
    TIFR2 = (1U << OCF2A);
    TIMSK2 = (1U << OCIE2A);
    TCCR2B = (1U << CS22) | (1U << CS21) | (1U << CS20);

    /* Entrance button on PD2 / INT0, internal pull-up, falling-edge interrupt. */
    ENTRANCE_BUTTON_DDR &= (uint8_t)~(1U << ENTRANCE_BUTTON_BIT);
    ENTRANCE_BUTTON_PORT |= (1U << ENTRANCE_BUTTON_BIT);

    EICRA &= (uint8_t)~((1U << ISC00) | (1U << ISC01));
    EICRA |= (1U << ISC01); /* ISC01=1, ISC00=0: falling edge */
    EIFR = (1U << INTF0);
    EIMSK |= (1U << INT0);

    sei();
}

uint32_t system_ticks(void)
{
    uint32_t result;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        result = g_system_ticks;
    }

    return result;
}

uint8_t interrupts_take_entrance_event(void)
{
    uint8_t result;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        result = g_entrance_event;
        g_entrance_event = 0;
    }

    return result;
}

uint8_t interrupts_take_exit_poll_event(void)
{
    uint8_t result;

    ATOMIC_BLOCK(ATOMIC_RESTORESTATE)
    {
        result = g_exit_poll_event;
        g_exit_poll_event = 0;
    }

    return result;
}

void interrupts_service_button(void)
{
    uint32_t now;

    if (!g_button_waiting_for_release)
    {
        return;
    }

    /* Button is active LOW. Start the release debounce only after it reads HIGH. */
    if ((ENTRANCE_BUTTON_PINREG & (1U << ENTRANCE_BUTTON_BIT)) == 0U)
    {
        g_release_timing = 0;
        return;
    }

    now = system_ticks();

    if (!g_release_timing)
    {
        g_release_start_tick = now;
        g_release_timing = 1;
        return;
    }

    if ((uint32_t)(now - g_release_start_tick) >= BUTTON_RELEASE_TICKS)
    {
        g_button_waiting_for_release = 0;
        g_release_timing = 0;

        EIFR = (1U << INTF0);
        EIMSK |= (1U << INT0);
    }
}
