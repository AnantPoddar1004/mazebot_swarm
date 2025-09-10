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
#include "sonar.h"
#include "buttonPressed.h"

#include "microbit_v2.h"

// include the cutebot drivers 
#include "motor_driver.h"
#include "sensor_tracking.h"
#include "movement.h"
#include "radio_transmitting.h"
#include "nrf.h"
#include "nrf_802154.h"
#include "addresses.h"

int main(void) {
  printf("Board started!\n");
  motor_init(); 
  printf("motor initialized\n");
  gpio_init(); 
  printf("gpio initialized\n");
  adc_init();
  printf("adc initialized\n");
  sonar_init();
  printf("sonar initialized\n");
  buttons_init();
  printf("button initialized\n");

  // int id = 0; //TODO change the id
  uint8_t cutebot_id = 1;

  nrf_802154_init();
  nrf_802154_channel_set(12);
  nrf_802154_auto_ack_set(false);
  nrf_802154_promiscuous_set(false);
  uint8_t src_pan_id[] = {0xcd, 0xab};
  nrf_802154_pan_id_set(src_pan_id);
  printf("Radio configured!\n");

  uint8_t extended_addr[8];
  memcpy(extended_addr, getAddress(cutebot_id), 8); 
  nrf_802154_extended_address_set(extended_addr);
  printf("Radio initialized\n");

  while (true) {
    if (nrf_802154_receive()) {
        printf("Entered receive mode\n");
        break; 
    } 
  }
  
  volatile ir_values sensors = get_ir_values(); 
  volatile bool button = isButtonPressed();


  // loop forever
  while (1) {
    printf("Entered main loop\n");
    sensors = get_ir_values();
    button = isButtonPressed();


    // if (obstacle_detected()) {
    //   stop();
    //   nrf_delay_ms(500);
    //   continue;
    // }
    
    if (button) {
      stop(); 
      maze_complete();
      break;
    }
    else if (sensors.left == 0 || sensors.right == 0 || (sensors.left_middle == 1 && sensors.right_middle == 1)) {
      stop(); 
      intersection_handler();
    }
    else {
      go_straight(); 
    }
    printf("done with while loop iteration\n");
  }
}