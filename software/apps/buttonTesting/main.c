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

#include "buttonPressed.h"

APP_TIMER_DEF(sample_timer);

int main(void) {
  printf("Board started!\n");
  buttons_init(); 
  printf("buttons initialized\n");
  volatile bool pressed = isButtonPressed(); 
  // loop forever
  while (1) {
    // Don't put any code in here. Instead put periodic code in `sample_timer_callback()`
    pressed = isButtonPressed(); 
    printf("Button Pressed: %d\n", pressed);
    nrf_delay_ms(1000);
  }
}

