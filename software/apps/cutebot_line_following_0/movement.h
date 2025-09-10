#pragma once 
#include "nrf.h"
#include "stdbool.h"
#include "microbit_v2.h"

// try to turn in specified direction. return true if success else false 
// direction : 0 -> left, 1 -> right 
bool turn(int direction);

void go_straight(); 

void intersection_handler(); 

void detect_start();

void maze_complete();
