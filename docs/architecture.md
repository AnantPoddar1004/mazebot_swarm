# Architecture and implementation status

## Navigation flow

```mermaid
flowchart LR
    IR[Four IR sensors] --> Robot[Robot line-following loop]
    Robot -->|Intersection report| Control[Control center]
    Control -->|Direction reply| Robot
    Robot --> Motors[MazeBot motors]
    Button[Board button: robots 0 and 1] -->|Completion report| Control
```

Each robot handles motor control and line corrections locally. At an
intersection it stops, sends sensor values, waits for a matching sequence-number
reply, and executes the selected turn. Requests retry until a reply arrives.

The control center prefers left, straight, then right for robot 0, and right,
straight, then left for robot 1. Decisions are cached by robot and sequence
number so retransmissions receive the same command. Dead-end handling currently
selects a right turn, although the robot code also has a two-right-turn command.

## Source responsibilities

| File | Responsibility |
| --- | --- |
| Robot `main.c` | Hardware initialization, radio address, navigation loop |
| `movement.c` | Line following, turns, intersection reports, radio callback |
| `motor_driver.c` | MazeBot I²C motor commands |
| `sensor_tracking.c` | Digital and analog IR sampling |
| `buttonPressed.c` | Manual completion input on explorers |
| `addresses.c` | Extended addresses for robots and control center |
| Control-center `main.c` | Radio requests, exploration decisions, command cache |

Robot 2 uses different motor speeds and steering correction. Keep these
calibrations when comparing or consolidating the three variants.

## Radio protocol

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

## Current limitations

This checkout contains the exploration firmware and an unfinished replay
experiment. These are existing implementation gaps, not verified final features:

- Route stacks are never populated or advanced. Robot 2 receives the first four
  bytes of a selected stack rather than a recorded route; shortest-path replay
  and shared maze mapping are not implemented.
- Completion is a manual button signal on explorers. The control center records
  the completing ID, but does not compare route lengths or elapsed times.
- The command cache has 100 entries per robot while sequence numbers are 8-bit;
  requests with sequence numbers above 99 can index beyond the cache.
- Receive callbacks read fixed offsets without checking frame length. The
  control center also has early returns that do not release receive buffers.
- Transmit buffers are local arrays passed to the radio driver. Their lifetime
  and retry handling need review against the driver's asynchronous contract.
- Radio waits and sensor-based turns have no timeout. A missing control center
  or lost line can keep a robot in a blocking loop.

Before a hardware demonstration, validate these behaviors and calibrate each
robot. The repository cleanup preserves navigation behavior rather than changing
these algorithms without hardware verification.
