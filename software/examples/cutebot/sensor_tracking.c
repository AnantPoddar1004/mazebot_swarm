// Cutebot trial app
//
// Read from multiple IR sensors and control motors

// Digital Pins EDGE 13, 14 are IR sensors - Black = 0, Everything else = White
// Analog SAADC readings pins 1,2 are External IR sesnors - above threshold means black = 0

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>

#include "app_timer.h"
#include "nrf_delay.h"
#include "nrfx_saadc.h"

#include "microbit_v2.h"
#include "sensor_tracking.h"

void saadc_event_callback(nrfx_saadc_evt_t const* _unused) {
  // don't care about saadc events
  // ignore this function
}

void gpio_init(void) {
  // Initialize IR input pins
  nrf_gpio_pin_dir_set(MIDDLE_LEFT_IR, NRF_GPIO_PIN_DIR_INPUT);
  nrf_gpio_pin_dir_set(MIDDLE_RIGHT_IR, NRF_GPIO_PIN_DIR_INPUT);
}

void adc_init(void) {
  // Initialize the SAADC
  nrfx_saadc_config_t saadc_config = {
    .resolution = NRF_SAADC_RESOLUTION_12BIT,
    .oversample = NRF_SAADC_OVERSAMPLE_DISABLED,
    .interrupt_priority = 4,
    .low_power_mode = false,
  };
  ret_code_t error_code = nrfx_saadc_init(&saadc_config, saadc_event_callback);
  APP_ERROR_CHECK(error_code);

  // Initialize temperature sensor channel
  nrf_saadc_channel_config_t left_channel_config = NRFX_SAADC_DEFAULT_CHANNEL_CONFIG_SE(LEFT_IR);
  error_code = nrfx_saadc_channel_init(LEFT_IR_CHANNEL, &left_channel_config);
  APP_ERROR_CHECK(error_code);

  // Initialize light sensor channel
  nrf_saadc_channel_config_t right_channel_config = NRFX_SAADC_DEFAULT_CHANNEL_CONFIG_SE(RIGHT_IR);
  error_code = nrfx_saadc_channel_init(RIGHT_IR_CHANNEL, &right_channel_config);
  APP_ERROR_CHECK(error_code);
}

uint16_t adc_sample_blocking(uint8_t channel) {
  // read ADC counts (0-4095)
  // this function blocks until the sample is ready
  int16_t adc_counts = 0;
  ret_code_t error_code = nrfx_saadc_sample_convert(channel, &adc_counts);
  APP_ERROR_CHECK(error_code);

  // convert ADC counts to volts
  // 12-bit ADC with range from 0 to 3.6 Volts
  // TODO
  return adc_counts; 
}


void sample_timer_callback(void* _unused) {
  // Do things periodically here
  // TODO

  // getting input from digital pins 
  printf("Middle Right Value = %ld\n", nrf_gpio_pin_read(MIDDLE_RIGHT_IR));
  printf("Middle Left Value = %ld\n", nrf_gpio_pin_read(MIDDLE_LEFT_IR));

  // getting input from analog pins
  printf("Left IR sensor adc count %d\n", adc_sample_blocking(LEFT_IR_CHANNEL));
  printf("Right IR sensor adc count %d\n", adc_sample_blocking(RIGHT_IR_CHANNEL));
}


ir_values get_ir_values(void) {
    ir_values values;

    int left_reading = adc_sample_blocking(LEFT_IR_CHANNEL);
    int right_reading = adc_sample_blocking(RIGHT_IR_CHANNEL);

    if (left_reading > IR_THRESHOLD) {
        values.left = 0;
    }
    else {
        values.left = 1;
    }

    if (right_reading > IR_THRESHOLD) {
        values.right = 0;
    }
    else {
        values.right = 1;
    }

    values.left_middle = nrf_gpio_pin_read(MIDDLE_LEFT_IR);
    values.right_middle = nrf_gpio_pin_read(MIDDLE_RIGHT_IR);

    return values;
}





