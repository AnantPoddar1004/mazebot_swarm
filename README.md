# MazeBot Swarm

Micro:bit-powered robots that follow a black-line maze and ask a shared swarm
controller which way to turn. Movement stays on each robot; navigation decisions
travel over radio.

**Demo:** two explorers, one controller. A third robot is included for unfinished
route-replay experiments.

[Architecture & how it works](docs/architecture.md) · [Firmware](software/apps) · [Experiments](software/examples)

## Hardware

- One Micro:bit v2 for the swarm controller.
- One Micro:bit v2 per MazeBot, mounted on a motorized chassis.
- Four IR sensors per robot: two onboard and two external analog sensors.
- Full setup: **four boards** for the controller and three robots.

## 1. Set up

Required: Git, Make, Python 3, pyserial, ARM GCC, and OpenOCD.

| System | Build and programming tools |
| --- | --- |
| macOS / Homebrew | `brew install gcc-arm-embedded open-ocd` |
| Ubuntu | `sudo apt install build-essential git python3 python3-serial gcc-arm-none-eabi openocd` |

On macOS, install pyserial in your Python environment. The target is Micro:bit
v2 / nRF52833 with Nordic SDK 16.

```sh
git clone --recurse-submodules https://github.com/AnantPoddar1004/mazebot_swarm.git
cd mazebot_swarm
```

Already cloned? Initialize the build-system dependency:

```sh
git submodule update --init --recursive
```

## 2. Build and program

Run commands from the repository root. Connect **only the board being programmed**
by USB and keep robot motor power off: flashing resets and starts the firmware.

| Board | Build | Program |
| --- | --- | --- |
| Swarm controller | `make swarm-controller` | `make flash-controller` |
| MazeBot 0 — left-first explorer | `make mazebot-0` | `make flash-0` |
| MazeBot 1 — right-first explorer | `make mazebot-1` | `make flash-1` |
| MazeBot 2 — experimental replay | `make mazebot-2` | `make flash-2` |

- **Build everything:** `make`
- **List shortcuts:** `make help`
- **Remove build outputs:** `make clean` — saved logs stay intact.
- **Program another board:** disconnect the previous one first.

Programming builds a `.hex`, uploads it through OpenOCD, verifies it, and resets
the board. Each app also supports `make` and `make flash` in its own folder.

## 3. Start a run

1. Power the **swarm controller** first.
2. Place **MazeBots 0 and 1** on their black-line starting positions.
3. Power/reset each explorer when ready. Navigation starts automatically;
   there is no start-button gate or host application to launch.
4. Keep the controller powered while the robots explore.
5. At the finish, press either board button on an explorer. It stops and reports
   completion; its navigation loop exits after a matching reply.

**Run again:** power off the robots, reset the controller to clear cached
commands, then reset/power the robots to restart their request numbers.

**MazeBot 2:** programmable, but learned-route replay and automatic handoff are
unfinished. Leave it off for the explorer demo. It also starts on reset and has
no completion-button check in its main loop.

## 4. Watch or save logs

Find the actual USB serial port first:

```sh
make ports
```

| Task | Command |
| --- | --- |
| Watch output | `make monitor PORT=/dev/cu.usbmodemXXXX` |
| Save controller output | `make logs PORT=/dev/cu.usbmodemXXXX ROLE=swarm-controller` |
| Save robot output | `make logs PORT=/dev/cu.usbmodemYYYY ROLE=mazebot-0` |

- **Baud:** 38400 by default; override with `BAUD=...`.
- **Saved files:** `logs/<role>-<timestamp>.log`, ignored by Git.
- **Stop:** Ctrl-C for capture; Ctrl-] for the monitor.
- **Multiple boards:** separate terminals and ports; one reader per port.
- **Python environment:** pass `PYTHON=/path/to/venv/bin/python` if needed.
- **Startup messages:** start capture before resetting the board.

The role is your label, not automatic board detection. Timestamps record host
receive time. Logging only reads output; it does not control the robot.

Example format, illustrated rather than captured from a new run:

```text
2026-11-15T12:00:00.000-05:00 [mazebot-0] Board started!
2026-11-15T12:00:03.000-05:00 [mazebot-0] Entered intersection handler
```

## Quick checks

| Symptom | Check |
| --- | --- |
| Missing build dependency | Run `git submodule update --init --recursive` |
| Flash target not found | One intended board, USB data cable, OpenOCD |
| No logs | Correct port, pyserial, 38400 baud; reset after opening capture |
| Repeated sends, no progress | Controller power, matching radio settings and IDs |
| Poor turns or missed intersections | Sensor placement, IR threshold, motor calibration |

Calibration lives in each robot's `motor_driver.h` and `sensor_tracking.h`.
All four IR sensors are active; sonar is excluded from the demo firmware.

## Project layout

| Path | Contents |
| --- | --- |
| `software/apps/swarm_controller` | Shared navigation controller |
| `software/apps/mazebot_0`, `_1`, `_2` | Robot firmware and individual tuning |
| `software/examples` | Preserved hardware and maze-model experiments |
| `software/boards`, `software/tools` | Board support, programming, logging |
| `software/nrf52x-base` | Build system and SDK submodule |

Board initialization and builds use [nrf52x-base](https://github.com/lab11/nrf52x-base).
Dependencies retain their own licensing terms. Existing firmware identifiers and
some debug strings retain the original hardware names.
