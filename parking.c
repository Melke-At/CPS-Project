#include "config.h"
#include "parking.h"

#include "interrupts.h"
#include "sleep.h"
#include "servo.h"
#include "ultrasonic.h"
#include "lcd.h"

#include <stdio.h>
#include <stdint.h>

typedef enum
{
    GATE_FOR_ENTRANCE = 0,
    GATE_FOR_EXIT = 1
} gate_direction_t;

static uint8_t parking_count = 0;
static uint8_t exit_sensor_armed = 1;
static uint8_t exit_clear_count = 0;
static uint8_t exit_request_pending = 0;

static void lcd_write_line(uint8_t row, const char *text)
{
    uint8_t i = 0;

    LCD_SetCursor(0, row);

    while (text[i] != '\0' && i < 16U)
    {
        LCD_Char(text[i]);
        i++;
    }

    while (i < 16U)
    {
        LCD_Char(' ');
        i++;
    }
}

static void parking_update_lcd(void)
{
    char line1[17];
    char line2[17];
    uint8_t free_spaces = (uint8_t)(PARKING_CAPACITY - parking_count);

    snprintf(line1, sizeof(line1), "Cars: %u/%u",
             (unsigned int)parking_count,
             (unsigned int)PARKING_CAPACITY);

    snprintf(line2, sizeof(line2), "Free spaces: %u",
             (unsigned int)free_spaces);

    lcd_write_line(0, line1);
    lcd_write_line(1, line2);
}

static void set_gate_indicators(gate_direction_t direction)
{
    GREEN_LED_PORT &= (uint8_t)~(1U << GREEN_LED_BIT);
    RED_LED_PORT &= (uint8_t)~(1U << RED_LED_BIT);

    if (direction == GATE_FOR_ENTRANCE)
    {
        GREEN_LED_PORT |= (1U << GREEN_LED_BIT);
    }
    else
    {
        RED_LED_PORT |= (1U << RED_LED_BIT);
    }
}

static void gate_transaction(gate_direction_t direction)
{
	uint8_t clear_count = 0;
    uint16_t safety_distance;

    set_gate_indicators(direction);
    servo_open();

    /* Keep gate open for approximately five seconds. */
    wait_ticks(GATE_OPEN_TIME_TICKS);

    //modified safety check code 
	//checks twice for a path to be clear before closing the gate

 while (clear_count < 2)
 {
	 safety_distance = ultrasonic_read_safety();

	char debug_line[17];
	snprintf(debug_line, sizeof(debug_line),
         "Safety: %u cm", (unsigned int)safety_distance);
	lcd_write_line(1, debug_line);

	 if (safety_distance == 0U)
	 {
		 // Invalid measurement: keep gate open
		 clear_count = 0;
		 wait_ticks(SAFETY_RECHECK_TICKS);
	 }
	 else if (safety_distance <= GATE_OBSTACLE_CM)
	 {
		 // Obstacle detected: keep gate open
		 clear_count = 0;
		 wait_ticks(SAFETY_RECHECK_TICKS);
	 }
	 else
	 {
		 // Valid clear reading
		 clear_count++;

		 if (clear_count < 2)
		 {
			 wait_ticks(25U); // 200 ms
		 }
	 }
 }
    servo_close();
    wait_ticks(SERVO_SETTLE_TICKS);

    GREEN_LED_PORT &= (uint8_t)~(1U << GREEN_LED_BIT);
    RED_LED_PORT &= (uint8_t)~(1U << RED_LED_BIT);

    parking_update_lcd();
}

static void poll_exit_sensor(void)
{
    uint8_t i;
    uint8_t detected_count = 0;
    uint16_t distance;

    if (exit_sensor_armed)
    {
        /* Verify a vehicle using several measurements, not one echo. */
        for (i = 0; i < EXIT_BURST_READS; i++)
        {
            distance = ultrasonic_read_exit();

            if (distance > 0U && distance <= EXIT_DETECT_CM)
            {
                detected_count++;
            }

            if (i + 1U < EXIT_BURST_READS)
            {
                /* HC-SR04 modules should not be retriggered too quickly. */
                wait_ticks(8U); /* 64 ms */
            }
        }

        if (detected_count >= EXIT_BURST_REQUIRED)
        {
            exit_sensor_armed = 0;
            exit_clear_count = 0;

            if (parking_count > 0U)
            {
                exit_request_pending = 1;
            }
        }
    }
    else
    {
        /* Re-arm only after several clear one-second polling cycles. */
        distance = ultrasonic_read_exit();

        if (distance == 0U || distance > EXIT_DETECT_CM)
        {
            if (exit_clear_count < EXIT_CLEAR_READS_TO_REARM)
            {
                exit_clear_count++;
            }

            if (exit_clear_count >= EXIT_CLEAR_READS_TO_REARM)
            {
                exit_sensor_armed = 1;
                exit_clear_count = 0;
            }
        }
        else
        {
            exit_clear_count = 0;
        }
    }
}

static void handle_entrance_request(void)
{
    if (parking_count >= PARKING_CAPACITY)
    {
        lcd_write_line(0, "PARKING FULL");
        lcd_write_line(1, "Please wait");
        wait_ticks(250U);
        parking_update_lcd();
        return;
    }

    /*
     * Count the entrance when the request is accepted. Without a separate
     * passage sensor, the system cannot prove that the vehicle fully entered.
     */
    parking_count++;
    parking_update_lcd();
    gate_transaction(GATE_FOR_ENTRANCE);
}

static void handle_exit_request(void)
{
    if (parking_count == 0U)
    {
        exit_request_pending = 0;
        return;
    }

    /*
     * Count the exit when the exit request is accepted. The exit sensor
     * detects an approaching vehicle; it does not independently prove
     * that the vehicle has completely passed through the gate.
     */
    parking_count--;
    parking_update_lcd();
    exit_request_pending = 0;
    gate_transaction(GATE_FOR_EXIT);
}

void parking_init(void)
{
    GREEN_LED_DDR |= (1U << GREEN_LED_BIT);
    RED_LED_DDR |= (1U << RED_LED_BIT);

    GREEN_LED_PORT &= (uint8_t)~(1U << GREEN_LED_BIT);
    RED_LED_PORT &= (uint8_t)~(1U << RED_LED_BIT);

    parking_count = 0;
    exit_sensor_armed = 1;
    exit_clear_count = 0;
    exit_request_pending = 0;

    parking_update_lcd();
}

void parking_service(void)
{
    /*
     * Check exit sensor events first. If an exit is confirmed, it is serviced
     * before a waiting entrance request.
     */
    if (interrupts_take_exit_poll_event())
    {
        poll_exit_sensor();
    }

    if (exit_request_pending)
    {
        handle_exit_request();
        return;
    }

    if (interrupts_take_entrance_event())
    {
        handle_entrance_request();
    }
}
