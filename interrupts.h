#ifndef INTERRUPTS_H
#define INTERRUPTS_H

#include <stdint.h>

void interrupts_init(void);
uint32_t system_ticks(void);

/* Each take_* function returns 1 once when its event is pending, otherwise 0. */
uint8_t interrupts_take_entrance_event(void);
uint8_t interrupts_take_exit_poll_event(void);

/* Called regularly by the main loop to debounce/re-arm the button interrupt. */
void interrupts_service_button(void);

#endif
