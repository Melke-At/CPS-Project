#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <stdint.h>

void ultrasonic_init(void);

/*
 * Returns distance in centimetres.
 * Returns 0 when no echo is received before the timeout.
 */
uint16_t ultrasonic_read_exit(void);
uint16_t ultrasonic_read_safety(void);

#endif
