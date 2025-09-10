#pragma once
#include "nrf.h"
#include "stdbool.h"
#include "microbit_v2.h"

#define SONAR_TRIGGER EDGE_P8
#define SONAR_ECHO EDGE_P12

#define TIMEOUT_THRESHOLD 38000
#define STOPPING_THRESHOLD 300

bool obstacle_detected(void);
void sonar_init(void);
