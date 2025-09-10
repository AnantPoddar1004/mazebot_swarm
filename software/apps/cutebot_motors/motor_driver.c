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

NRF_TWI_MNGR_DEF(twi_mngr_instance, 1, 0);

// Pointer to an initialized I2C instance to use for transactions
static const nrf_twi_mngr_t* i2c_manager = NULL;
nrf_drv_twi_config_t i2c_config; 

void motor_init() {
    nrf_drv_twi_config_t i2c_config = NRF_DRV_TWI_DEFAULT_CONFIG;
    // WARNING!!
    // These are NOT the correct pins for external I2C communication.
    // If you are using QWIIC or other external I2C devices, the are
    // connected to EDGE_P19 (a.k.a. I2C_QWIIC_SCL) and EDGE_P20 (a.k.a. I2C_QWIIC_SDA)
    i2c_config.scl = I2C_QWIIC_SCL;
    i2c_config.sda = I2C_QWIIC_SDA;
    i2c_config.frequency = (nrf_drv_twi_frequency_t)NRF_TWIM_FREQ_100K;
    i2c_config.interrupt_priority = 0;
    nrf_twi_mngr_init(&twi_mngr_instance, &i2c_config);
}


static void i2c_reg_write(uint8_t i2c_addr, uint8_t* data) {
  //TODO: implement me
  //Note: there should only be a single two-byte transfer to be performed
  // uint8_t tx_buf[4] = {reg_addr, data};
  //printf()
  i2c_manager = &twi_mngr_instance;
  nrf_twi_mngr_transfer_t const write_transfer[] = {
    NRF_TWI_MNGR_WRITE(i2c_addr, data, 4, 0)
  };
  ret_code_t result = nrf_twi_mngr_perform(i2c_manager, NULL, write_transfer, 1, NULL);
  if (result != NRF_SUCCESS) {
    printf("I2C transaction failed! Error: %lX\n", result);
  }
}


void set_motor_speed(uint8_t motor_position, int8_t speed)
{
  uint8_t buf[4]; 

  buf[0] = motor_position; 

  if (speed > MAX_SPEED) {
    speed = MAX_SPEED; 
  } else if (speed < MIN_SPEED) {
    speed = MIN_SPEED;
  }

  if (speed > 0) {
    buf[1] = MOTOR_FORWARD; 
  } else {
    speed *= -1; 
    buf[1] = MOTOR_BACKWARD;
  }

  buf[2] = speed; 
  buf[3] = 0; 

  // TODO: write buffer to address using I2C 
  i2c_reg_write(I2C_ADDRESS, buf);
}

void set_motor_speeds(int8_t left_speed, int8_t right_speed) {
  set_motor_speed(MOTOR_LEFT, left_speed); 
  set_motor_speed(MOTOR_RIGHT, right_speed); 
}

void go_forward() {
  set_motor_speeds(TURN_SPEED, TURN_SPEED);
}

void go_backward() {
  set_motor_speeds(-TURN_SPEED, -TURN_SPEED); 
}

void turn_left() {
  set_motor_speeds(-TURN_SPEED, TURN_SPEED); 
}

void turn_right() {
  set_motor_speeds(TURN_SPEED, -TURN_SPEED); 
}

void stop() {
  set_motor_speeds(0, 0); 
}

