# MazeBot robot 2

Firmware for robot ID **2**. Build with `make` and program with `make flash`
from this directory. See the [setup guide](../../../docs/setup.md).

`main.c` initializes the hardware and follows the line. `movement.c` handles
intersections, radio requests, replies, and turns. `sensor_tracking.c` reads
four IR sensors; `motor_driver.c` drives the MazeBot motors over I²C.

Robot 2 has separate speed tuning and gentler steering corrections. Its route
replay support in the control center is incomplete; see [status](../../../docs/architecture.md#current-limitations).
