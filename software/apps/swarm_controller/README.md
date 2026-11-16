# MazeBot swarm controller

Flash this application onto a separate Micro:bit v2. It receives intersection
reports from robots on IEEE 802.15.4 channel 12 and replies with a turn command.
Robot 0 uses left-first exploration; robot 1 uses right-first exploration.

Build with `make`; program with `make flash`. See [setup](../../../docs/setup.md)
and the [protocol and limitations](../../../docs/architecture.md).

`main.c` contains radio callbacks, decision logic, and the command cache.
`addresses.c` maps robot IDs 0–2 and control-center ID 3 to radio addresses.
