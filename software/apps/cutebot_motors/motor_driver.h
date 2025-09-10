#pragma once

#include <stdint.h>

#define I2C_ADDRESS 0x10

#define MOTOR_LEFT 1
#define MOTOR_RIGHT 2 

#define MOTOR_BACKWARD 1
#define MOTOR_FORWARD 2 

#define MAX_SPEED 100
#define MIN_SPEED -100
#define FULL_SPEED 30

void motor_init(); 

void set_motor_speed(uint8_t motor_position, int8_t speed);

void set_motor_speeds(int8_t left_speed, int8_t right_speed); 

void go_forward(); 

void go_backward(); 

void turn_left(); 

void turn_right(); 

void stop(); 