# MazeBot robot 0

Firmware for robot ID **0**. Build with `make` and program with `make flash`
from this directory. See the [setup guide](../../../docs/setup.md).

`main.c` initializes the hardware and follows the line. `movement.c` handles
intersections, radio requests, replies, and turns. `sensor_tracking.c` reads
four IR sensors; `motor_driver.c` drives the Cutebot motors over I²C.

Robot 0 explores with left-first decisions from the control center. Either board
button reports maze completion and stops its navigation loop.
