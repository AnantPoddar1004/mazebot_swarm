# How MazeBot Swarm works

Each robot handles movement locally. A separate swarm controller chooses the
next direction when a robot reaches an intersection.

```mermaid
flowchart LR
    Sensors[IR sensors] --> Robot[MazeBot]
    Robot -->|Path readings + request number| Controller[Swarm controller]
    Controller -->|Direction + same request number| Robot
    Robot --> Motors[Move or turn]
```

## Turning: leave the old line, find the new one

Two middle IR sensors follow the black line; two outer sensors help detect
branches. Black reads as `0`, white as `1`.

To turn, the robot drives its wheels in opposite directions. It first waits
until both middle sensors see white, then continues until both see black again.
That two-stage check prevents the robot from treating the line it started on as
the end of its turn. The turn ends on a sensor reading, rather than a fixed
rotation time. The U-turn command performs two right turns with a short pause.

See [`turn()` and `intersection_handler()`](../software/apps/mazebot_0/movement.c).

## Exploring and building a maze model

In the demo firmware, MazeBot 0 prefers **left → straight → right**; MazeBot 1
prefers **right → straight → left**. The controller chooses from reported paths.
This explores using complementary rules, without building a shared maze map.
Finish detection is a manual button press on an explorer.

The [maze-model experiment](../software/examples/solve_maze/maze_solver.py)
tracks a position and compass heading. It converts relative readings such as
“left is open” into compass directions, records available/traversed exits per
cell, and uses a stack to backtrack. For example, left while facing east means
north. This experiment is preserved separately; it is not connected to the
current demo's controller. Learned-route replay for MazeBot 2 is unfinished.

## Communication: ask, reply, retry

Robots and controller exchange IEEE 802.15.4 radio frames on **channel 12**.
At an intersection, the robot stops and sends its ID, request number, and
left/front/right path readings. The controller replies with the same number and
four direction flags: left, straight, right, U-turn. A `0` selects a direction.

The robot waits for a matching reply number and retries if needed. The controller
caches decisions by robot ID and request number, so a repeated request gets the
same answer. These are application-level replies; automatic radio ACKs are
disabled. Current waits have no overall timeout.

See the [controller](../software/apps/swarm_controller/main.c) for decisions and
the [architecture guide](architecture.md) for packet fields and known limits.
