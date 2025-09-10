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
#include "nrf_twi_mngr.h"
#include "motor_driver.h"

#include "microbit_v2.h"



int main(void) {
  printf("Board started!\n");
  motor_init(); 
  // go_forward();
  // set_motor_speeds(100,20);
  turn_left();

  // loop forever
  while (1) {
    // Don't put any code in here. Instead put periodic code in `sample_timer_callback()`
    nrf_delay_ms(1000);
  }
  return 0;
}

