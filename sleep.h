#ifndef SLEEP_H
#define SLEEP_H

#include <stdint.h>

void sleep_init(void);
void idle_sleep(void);
void wait_ticks(uint32_t ticks);

#endif
