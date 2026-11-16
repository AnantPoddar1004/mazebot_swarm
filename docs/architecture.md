# Architecture & how it works

MazeBot Swarm splits the work: each robot reads its sensors and drives its
motors, while a separate swarm controller chooses directions at intersections.

```mermaid
flowchart LR
    Sensors[Four IR sensors] --> Robot[Local movement loop]
    Robot -->|Numbered path report| Controller[Swarm controller]
    Controller -->|Numbered direction reply| Robot
    Robot --> Motors[Move or turn]
```

## Line following and turns

Two middle IR sensors track the black line; two outer sensors detect branches.
Black reads as `0`, white as `1`. External sensors use SAADC inputs AIN2 (left)
and AIN1 (right); middle sensors use edge pins 13 and 14.

For straight travel, both middle sensors on black means drive both wheels.
One sensor on black triggers a steering correction. At an intersection or a
lost-line condition, the main loop stops and asks the controller for a direction.

A turn has two sensor-controlled stages:

1. Drive the wheels in opposite directions until **both middle sensors see
   white**: the robot has left the old line.
2. Continue rotating until **both see black**: the robot has acquired a line
   again, so stop the wheels and return to navigation.

Waiting for white first prevents an immediate “turn complete” on the starting
line. Turn duration comes from sensor feedback, rather than a fixed rotation
time. The U-turn command calls the right-turn routine twice, with a 10 ms pause.
The current controller's dead-end branch selects a single right-turn command,
so support for a U-turn command does not mean every dead end requests one.

See [`turn()` and `intersection_handler()`](../software/apps/mazebot_0/movement.c).

## Communication protocol: numbered requests and cached decisions

The link uses raw **IEEE 802.15.4 on channel 12**, with PAN bytes `cd ab` and
individual extended addresses. Automatic radio ACKs are disabled. The controller's
application reply supplies both a navigation decision and a matching number.

```mermaid
sequenceDiagram
    participant R as MazeBot
    participant C as Swarm controller
    R->>C: Request n: ID + left/front/right readings
    C->>C: Choose and cache command for (ID, n)
    C--xR: Reply n lost
    R->>C: Retry request n
    C->>C: Look up cached command
    C->>R: Reply n: same direction
    R->>R: Advance request number and execute direction
```

### Request, wait, retry

1. The robot stops at an intersection and calls `send_packets()`.
2. It submits a report, switches to receive mode, and waits 2000 ms before
   comparing the received reply number with its current request number.
3. The receive callback writes the received number and decoded command into
   shared variables. If the numbers match, the send loop ends and increments
   the request number. Otherwise it retries with the same number.
4. The controller checks its cache by **robot ID and request number**. For a new
   request it chooses and stores a direction; for a repeat it reconstructs the
   reply from that stored command.

The cache stores the decision, not the complete packet or a maze map. Repeated
requests avoid recomputing that decision, but the reply frame is still assembled
and transmitted again. Lost requests can be resent; lost replies can be answered
again with the same decision. Retries add delay, including the two-second wait.

### Blocking loops, callbacks, and returning to movement

`main()` → `intersection_handler()` → `send_packets()` is a synchronous call
chain: normal line following pauses until the send loop finishes. Radio reception
runs through a driver callback while that chain is waiting. Returning from the
callback resumes the interrupted work; it does **not** itself end the send loop.
The number comparison and `break` do that. Once `send_packets()` returns, the
intersection handler executes the command and eventually returns to `main()`.

Turns also block, but poll sensors instead of waiting for a radio reply. The
controller's main loop is idle after radio setup; its receive callback chooses
and sends commands. This is local movement plus callback-driven communication,
not separate robot-navigation threads.

### What reliability this actually provides

The intended mechanism handles missing requests/replies and repeated requests.
It is not a general guarantee for arbitrary lossy or reordered networks:

- The robot callback updates the command **before** the waiting code checks the
  reply number. Stale or reordered replies are not rejected at callback entry
  and can overwrite the pending command. Matching numbers alone do not fully
  protect execution from delayed traffic.
- Sequence numbers are 8-bit, but each robot has only 100 cache slots. Values
  above 99 can access beyond the cache; wrapping/restarting also reuses numbers.
- There is no run/session identifier or cache expiry. Resetting only a robot
  can make the controller return an old cached command for a new run.
- Radio waits have no overall deadline, and the shared callback variables are
  plain globals without an explicit synchronization mechanism.

These are limits of the current implementation, not features corrected by the
documentation. Stronger handling would validate a reply against the outstanding
request before publishing it, define sequence/session reuse, and bound waits.

### Frame layout

The applications construct raw IEEE 802.15.4 frames. Offsets below include the
leading length byte used by the Nordic driver. Channel is 12; automatic ACKs are
disabled, and application replies echo the request sequence number.

| Byte offset | Field |
| --- | --- |
| 0 | Frame length including the two-byte FCS |
| 1–2 | Frame control (`01 cc`) |
| 3 | Request/reply sequence number |
| 4–5 | Destination PAN (`ff ff`) |
| 6–13 | Destination extended address |
| 14–15 | Source PAN (`cd ab`) |
| 16–23 | Source extended address |

Robot requests use length 31: byte 24 is the completion flag, byte 25 is the
robot ID, and bytes 26–28 are left, front, and right path readings. Front is the
bitwise AND of the two middle IR readings.

Control-center replies use length 30: bytes 24–27 represent left, straight,
right, and U-turn respectively. A **zero** selects a direction; all ones are
used for the completion response to explorers.

## Exploration and maze-building experiments

The demo controller uses complementary local rules:

| Robot | Preference |
| --- | --- |
| MazeBot 0 | Left → straight → right |
| MazeBot 1 | Right → straight → left |
| MazeBot 2 | Unfinished route replay |

The demo does not construct a shared maze map. Finish detection on explorers is
a manual board-button signal; the controller records the completing ID.

The separate [maze-model experiment](../software/examples/solve_maze/maze_solver.py)
tracks position and compass heading, translates relative sensor readings into
absolute exits, marks their traversal state, and uses a stack for backtracking.
For example, “left” while facing east means north. It remains an experiment
outside the demo controller; shortest-path replay is not completed.

## Source map

| File | Responsibility |
| --- | --- |
| Robot `main.c` | Initialize hardware and run the movement loop |
| `movement.c` | Steering, turns, requests, receive callback, completion report |
| `motor_driver.c` | I²C motor commands |
| `sensor_tracking.c` | Four IR sensor readings |
| `buttonPressed.c` | Explorer completion input |
| `addresses.c` | Robot/controller radio addresses |
| Controller `main.c` | Decision rules, command cache, radio callbacks |

MazeBot 2 retains different motor speeds and steering correction.

## Current limitations

Alongside the protocol limits above:

- Route stacks are never populated or advanced. MazeBot 2 receives the first
  four bytes of a selected stack, not a recorded route.
- Completion records an explorer ID; it does not compare route lengths or times.
- Receive callbacks read fixed offsets without checking frame length. The
  controller has early-return paths that do not release receive buffers.
- Local transmit arrays are passed to the radio driver; their lifetime needs
  review against its asynchronous transmit contract.
- Turns have no timeout. Missing the expected sensor transition can leave the
  robot rotating inside a blocking loop.

Firmware behavior is unchanged. Hardware runs are needed to validate steering,
calibration, and communication behavior together.
