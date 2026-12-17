#ifndef CONFIG_H
#define CONFIG_H

// Defining the CPU clock before including <util/delay.h> anywhere
#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>

/* Parking capacity */
#define PARKING_CAPACITY             3U

/* ATmega328PB pin assignments
 *
 * Entrance pushbutton: PD2 / INT0, active LOW, connect button to GND.
 * Servo signal:        PB1
 * Exit HC-SR04 TRIG:   PC0
 * Exit HC-SR04 ECHO:   PC1
 * Safety HC-SR04 TRIG: PC2
 * Safety HC-SR04 ECHO: PC3
 * Green LED:           PD4
 * Red LED:             PD5
 * I2C LCD SDA:         PC4
 * I2C LCD SCL:         PC5
 */

/* Button and indicator pins */
#define ENTRANCE_BUTTON_DDR     DDRD
#define ENTRANCE_BUTTON_PORT    PORTD
#define ENTRANCE_BUTTON_PINREG  PIND
#define ENTRANCE_BUTTON_BIT     PD2

#define GREEN_LED_DDR           DDRD
#define GREEN_LED_PORT          PORTD
#define GREEN_LED_BIT           PD4

#define RED_LED_DDR             DDRD
#define RED_LED_PORT            PORTD
#define RED_LED_BIT             PD5

/* Servo */
#define SERVO_DDR               DDRB
#define SERVO_PORT              PORTB
#define SERVO_BIT               PB1

/* Ultrasonic sensors */
#define EXIT_TRIG_DDR           DDRC
#define EXIT_TRIG_PORT          PORTC
#define EXIT_TRIG_BIT           PC0
#define EXIT_ECHO_DDR           DDRC
#define EXIT_ECHO_PINREG        PINC
#define EXIT_ECHO_BIT           PC1

#define SAFETY_TRIG_DDR         DDRC
#define SAFETY_TRIG_PORT        PORTC
#define SAFETY_TRIG_BIT         PC2
#define SAFETY_ECHO_DDR         DDRC
#define SAFETY_ECHO_PINREG      PINC
#define SAFETY_ECHO_BIT         PC3

/* HC-SR04 interpretation and parking logic */
#define EXIT_DETECT_CM              5U
#define GATE_OBSTACLE_CM            10U
#define EXIT_BURST_READS            3U
#define EXIT_BURST_REQUIRED         2U
#define EXIT_CLEAR_READS_TO_REARM   3U

/* Timer2 CTC: 8 ms per tick at 16 MHz, prescaler 1024, OCR2A = 124 */
#define SYSTEM_TICK_MS              8U
#define TICKS_PER_SECOND            125U

/* Timing expressed in 8 ms system ticks */
#define GATE_OPEN_TIME_TICKS        625U  /* 5 seconds */
#define SAFETY_RECHECK_TICKS        125U  /* 1 second */
#define SERVO_SETTLE_TICKS          40U   /* 320 ms */
#define BUTTON_RELEASE_TICKS        3U    /* 24 ms */

/* Servo pulse widths; calibrate for your actual gate mechanism. */
#define SERVO_CLOSED_US             1000U
#define SERVO_OPEN_US               2000U

#endif
