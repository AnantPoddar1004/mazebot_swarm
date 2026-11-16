# MazeBot robot 1

Firmware for robot ID **1**. Build with `make` and program with `make flash`
from this directory. See the [setup guide](../../../docs/setup.md).

`main.c` initializes the hardware and follows the line. `movement.c` handles
intersections, radio requests, replies, and turns. `sensor_tracking.c` reads
four IR sensors; `motor_driver.c` drives the MazeBot motors over I²C.

Robot 1 explores with right-first decisions from the control center. Either board
button reports maze completion and stops its navigation loop.
