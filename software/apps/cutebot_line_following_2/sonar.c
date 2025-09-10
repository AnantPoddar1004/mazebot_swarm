#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>

#include "app_timer.h"
#include "nrf_delay.h"
#include "nrfx_saadc.h"
#include "nrf_timer.h"

#include "microbit_v2.h"
#include "sonar.h"

// REF : 
// https://www.handsontec.com/dataspecs/HC-SR04-Ultrasonic.pdf
// https://github.com/Krakenus/microbit-cutebot-micropython/blob/master/cutebot.py#L1
// https://docs.micropython.org/en/latest/library/machine.html

int time_pulse_us(int pin, int level, int timeout_us) {
    int duration = 0;
    int timeout_ticks = timeout_us;
    int count = 0;

    // Wait for any previous pulse to end
    while (nrf_gpio_pin_read(pin) == level) {
        if (count >= timeout_ticks) {
            return 0xFFFFFFFF; 
        }
        count += 1;
        nrf_delay_us(1);
    }

    // Wait for the pulse to start
    count = 0;
    while (nrf_gpio_pin_read(pin) != level) {
        if (count >= timeout_ticks) {
            return 0xFFFFFFFF; 
        }
        count += 1;
        nrf_delay_us(1);
    }

    // Measure the pulse duration
    while (nrf_gpio_pin_read(pin) == level) {
        if (duration >= timeout_ticks) {
            return 0xFFFFFFFF; 
        }
        duration += 1;
        nrf_delay_us(1);
    }

    return duration; 
}

void sonar_init(void) {
  // Initialize sonar input pins
  nrf_gpio_pin_dir_set(SONAR_TRIGGER, NRF_GPIO_PIN_DIR_OUTPUT);
  nrf_gpio_pin_dir_set(SONAR_ECHO, NRF_GPIO_PIN_DIR_INPUT);
  nrf_gpio_pin_clear(SONAR_TRIGGER);
}

bool obstacle_detected(void) {
    // send a 10 microsecond pulse 
    nrf_gpio_pin_clear(SONAR_TRIGGER);
    nrf_delay_us(5);
    nrf_gpio_pin_set(SONAR_TRIGGER);
    nrf_delay_us(10);
    nrf_gpio_pin_clear(SONAR_TRIGGER);

    int echo_time = time_pulse_us(SONAR_ECHO, 1, TIMEOUT_THRESHOLD);
    //printf("TIME = %d\n", echo_time);

    if (echo_time < STOPPING_THRESHOLD) {
        return true;
    }
    else {
        return false;
    }
}