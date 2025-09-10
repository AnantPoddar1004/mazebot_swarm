// Cutebot trial app
//
// Read from multiple IR sensors and control motors

// Digital Pins EDGE 13, 14 are IR sensors - Black = 0, Everything else = White

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>

#include "app_timer.h"
#include "nrf_delay.h"
#include "nrfx_saadc.h"

#include "microbit_v2.h"
#include "sensor_tracking.h"

APP_TIMER_DEF(sample_timer);

int main(void) {
  printf("Board started!\n");
  
  // initialize GPIO
  gpio_init();

  // initialize ADC
  adc_init();

  // initialize app timers
  // app_timer_init();
  // app_timer_create(&sample_timer, APP_TIMER_MODE_REPEATED, sample_timer_callback);

  // start timer
  // change the rate to whatever you want
  // app_timer_start(sample_timer, 32768*2, NULL);

  // loop forever
  while (1) {
    // Don't put any code in here. Instead put periodic code in `sample_timer_callback()`
    nrf_delay_ms(1000);
    ir_values ir = get_ir_values();
    printf("IR Sensor Values:\n");
    printf("  Left:         %d\n", ir.left);
    printf("  Right:        %d\n", ir.right);
    printf("  Left Middle:  %d\n", ir.left_middle);
    printf("  Right Middle: %d\n", ir.right_middle);

    printf("Left sensor raw = %d\n", adc_sample_blocking(LEFT_IR_CHANNEL));
    printf("Right sensor raw = %d\n", adc_sample_blocking(RIGHT_IR_CHANNEL));
  }
}

