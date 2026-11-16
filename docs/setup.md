# Build and run

## Requirements

Install Git, Make, Python 3, pyserial, an `arm-none-eabi` GCC toolchain, and
OpenOCD. The target is the **Micro:bit v2 / nRF52833**, using Nordic SDK 16
and the IEEE 802.15.4 board configuration.

Install the build and programming tools with these package commands:

```sh
# macOS (Homebrew)
brew install gcc-arm-embedded open-ocd

# Ubuntu
sudo apt install build-essential git python3 python3-serial gcc-arm-none-eabi openocd
```

On macOS, install pyserial in a Python environment if it is not already available.

## Initialize dependencies

```sh
git clone --recurse-submodules https://github.com/AnantPoddar1004/mazebot_swarm.git
cd mazebot_swarm
# For an existing clone:
git submodule update --init --recursive
```

The submodule includes the build system and SDK dependencies and may take time
to initialize. An empty `software/nrf52x-base` directory cannot build firmware.

## Build shortcuts

Run from the repository root. `make help` lists the shortcuts.

```sh
make                    # Build the controller and all three MazeBots
make swarm-controller
make mazebot-0
make mazebot-1
make mazebot-2
make clean              # Remove firmware build outputs; keep captured logs
```

The earlier `make control-center` and `make robot-0/1/2` shortcuts remain aliases.
Examples under `software/examples` are preserved and can be built individually.

## Program the swarm

There are **four boards** for the full setup: a separate swarm controller and
three robot boards. Label them controller, MazeBot 0, MazeBot 1, and MazeBot 2.
Connect **only the intended board** by USB for each command; the OpenOCD setup
does not select between multiple attached probes. Keep robot motor power off
while programming, since flashing resets the board and starts its firmware.

| Connected board | Command from repo root | Firmware folder |
| --- | --- | --- |
| Swarm controller | `make flash-controller` | `software/apps/swarm_controller` |
| MazeBot 0 (left-first explorer) | `make flash-0` | `software/apps/mazebot_0` |
| MazeBot 1 (right-first explorer) | `make flash-1` | `software/apps/mazebot_1` |
| MazeBot 2 (experimental replay robot) | `make flash-2` | `software/apps/mazebot_2` |

Each flash target builds, programs the generated `.hex` using OpenOCD through
CMSIS-DAP/SWD, verifies it, and resets the board. Disconnect the programmed board
before connecting the next one. You can also run `make` and `make flash` inside
any firmware folder, as in the original demo workflow.

Renamed folders produce renamed `.hex`, `.elf`, and `.bin` files under their own
`_build` directories; project names come from the folder names. No old binary
names are required by the programming rules.

## Start and stop

1. Program the boards as above. Power the swarm controller first. With serial
   connected, expect `Radio initialized` and `Entered receive mode`.
2. Put MazeBots 0 and 1 on their black-line starting positions. Power/reset each
   when ready: navigation starts automatically after initialization. There is
   **no start-button gate** and no host application to launch.
3. Explorers stop at intersections, report IR readings, wait for the controller's
   response, and execute the direction. Keep the controller powered throughout.
4. At the finish, either board button on MazeBot 0 or 1 stops its motors, reports
   completion, and exits its navigation loop once the response is received.
5. Power off to end a run. For another run, reset the controller to clear its
   command cache, then reset the robots to restart their sequence numbers and
   clear their button state.

MazeBot 2 can be programmed with `make flash-2`, but it starts navigating on
power/reset too. Keep it powered off during the explorer demonstration: its
controller route stacks are not populated, and there is no implemented handoff
that reliably starts a learned route after the explorers finish. It has no
completion-button check in its main loop. See [implementation status](architecture.md#current-limitations).

All boards use channel **12**, PAN ID bytes **cd ab**, and addresses from
`addresses.c`. IDs are set in both robot `main.c` and `movement.c`; this cleanup
does not change those values or navigation logic.

## Monitor and save logs

Install pyserial in your Python environment. Commands default to `python3`;
use `PYTHON=/path/to/venv/bin/python` to select another interpreter.

```sh
make ports
make monitor PORT=/dev/cu.usbmodemXXXX
make logs PORT=/dev/cu.usbmodemXXXX ROLE=swarm-controller
# In a separate terminal, for a robot on a different serial port:
make logs PORT=/dev/cu.usbmodemYYYY ROLE=mazebot-0
```

Use the actual port reported by `make ports`. On Linux it may be `/dev/ttyACM0`.
Serial uses **38400 baud**; `BAUD=38400` can be passed explicitly. `monitor` opens
miniterm (Ctrl-] to exit); `logs` prints incoming lines and saves them under
`logs/<role>-<timestamp>.log` (Ctrl-C to stop). Logs include host receive
timestamps with timezone, role, port, and baud rate. They are ignored by Git.
The role is a label you supply, not automatic board identification.

One capture process reads one USB serial port. Open separate terminals for
multiple boards and avoid opening monitor and capture on the same port at once.
The logger receives output only; it sends no navigation commands. Start capture
before resetting a board to see initialization messages. Messages without a
newline may appear on a read timeout or joined with a later message.

Illustrative output, based on existing firmware messages (not a new hardware run):

```text
2026-11-15T12:00:00.000-05:00 [mazebot-0] Board started!
2026-11-15T12:00:00.100-05:00 [mazebot-0] Entered receive mode
2026-11-15T12:00:03.000-05:00 [mazebot-0] Entered intersection handler
2026-11-15T12:00:03.100-05:00 [mazebot-0] Packet transmitted! My packet sequence number = 0
```

| Observation | What to check |
| --- | --- |
| No serial output | Port, USB cable, baud rate, and whether the board has been reset since capture began |
| Repeated transmissions without a reply | Controller power, matching firmware IDs, radio channel, and controller serial output |
| Repeated intersection handling or poor steering | IR readings, line placement, and per-robot calibration |
| Flash cannot find a target | One intended board connected, data-capable USB cable, OpenOCD installation |

Existing debug strings and internal identifiers may still say `Cutebot`; they
are retained with the logic source. The project folders, shortcuts, and guide
use MazeBot/swarm terminology.

## Calibration

Tune motor speeds in `motor_driver.h` and the analog IR threshold in
`sensor_tracking.h` for the physical robots. External IR sensors use SAADC
inputs AIN2 (left) and AIN1 (right); middle sensors use edge pins 13 and 14.
Sensor value `0` means black/path available; `1` means white/no path. All four
IR sensors remain active. Sonar has been removed from the project firmware.
