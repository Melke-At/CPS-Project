#include "config.h"

#include "interrupts.h"
#include "sleep.h"
#include "servo.h"
#include "ultrasonic.h"
#include "parking.h"
#include "lcd.h"

int main(void)
{
    /* Initialize hardware modules. */
    I2C_Init();
    LCD_Init();

    servo_init();
    ultrasonic_init();

    sleep_init();
    interrupts_init();

    parking_init();

    while (1)
    {
        interrupts_service_button();
        parking_service();

        /*
         * Idle mode keeps Timer1 and Timer2 running.
         * Timer2 wakes the MCU every 8 ms; the exit sensor is polled once/sec.
         */
        idle_sleep();
    }
}

		enter_sleep();
	}
}
