#include "config.h"
#include "sleep.h"
#include "interrupts.h"

#include <avr/sleep.h>
#include <avr/interrupt.h>

void sleep_init(void)
{
    set_sleep_mode(SLEEP_MODE_IDLE);
    sleep_enable();
    sleep_disable();
}

void idle_sleep(void)
{
    /*
     * The SEI followed by SLEEP sequence is intentional: AVR guarantees
     * the instruction immediately after SEI executes before servicing a
     * pending interrupt, preventing a lost-wakeup race.
     */
    cli();
    sleep_enable();
    sei();
    sleep_cpu();
    sleep_disable();
}

void wait_ticks(uint32_t ticks)
{
    uint32_t start = system_ticks();

    while ((uint32_t)(system_ticks() - start) < ticks)
    {
        idle_sleep();
    }
}
