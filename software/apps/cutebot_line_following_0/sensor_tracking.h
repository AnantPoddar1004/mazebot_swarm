#pragma once
#include "nrf.h"
#include "stdbool.h"
#include "microbit_v2.h"

#define MIDDLE_RIGHT_IR EDGE_P14
#define MIDDLE_LEFT_IR EDGE_P13

#define LEFT_IR  NRF_SAADC_INPUT_AIN2
#define RIGHT_IR NRF_SAADC_INPUT_AIN1

#define LEFT_IR_CHANNEL 0
#define RIGHT_IR_CHANNEL 1

#define IR_THRESHOLD 3000

// black 0 ; everything else 1 
typedef struct {
    int left;
    int right;
    int left_middle;
    int right_middle;
} ir_values;

// Function prototypes
void gpio_init(void);
void adc_init(void);
uint16_t adc_sample_blocking(uint8_t channel);
void sample_timer_callback(void* _unused);
ir_values get_ir_values(void);