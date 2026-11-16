# MazeBot Swarm

Embedded C firmware for a maze exploration project using Micro:bit v2 boards
and MazeBot swarm robots. Robots follow a black line, report intersection sensor
readings over IEEE 802.15.4, and execute navigation commands from a separate
swarm controller board.

Two explorers use complementary left-first and right-first strategies. A third
robot variant is included for route replay experiments. **Route recording and
replay are unfinished in this checkout**; the source does not yet implement a
complete shared-map or shortest-path solver.

## Start here

- [Build, flash, and run](docs/setup.md)
- [Architecture, radio protocol, and current limitations](docs/architecture.md)
- [Original demo evidence and version history](docs/history.md)
- [Swarm controller firmware](software/apps/swarm_controller)
- [Robot 0](software/apps/mazebot_0), [robot 1](software/apps/mazebot_1), and [robot 2](software/apps/mazebot_2)

## Quick commands

```sh
make help
make mazebot-0          # Also mazebot-1, mazebot-2, swarm-controller
make flash-0            # Also flash-1, flash-2, flash-controller
make ports
make logs PORT=/dev/cu.usbmodemXXXX ROLE=mazebot-0
```

Connect only the intended board when flashing. Firmware starts after reset.
See the [programming and startup guide](docs/setup.md) for all four boards,
serial logging, and the experimental status of MazeBot 2.

## Repository layout

```text
software/
  apps/              Project firmware: swarm controller and three robot variants
  examples/          Preserved course exercises and development experiments
  boards/            Micro:bit v2 board support and radio configuration
  tools/             Build, clean, and OpenOCD programming helpers
  nrf52x-base/       External build system and Nordic SDKs (Git submodule)
docs/                Setup, architecture, protocol, and implementation status
```

The robot variants retain their individual calibration and behavior. Firmware
stays at the same directory depth so the existing board and SDK include paths
continue to work. Earlier exercises are preserved in
[software/examples](software/examples), outside the main firmware build.

## Hardware

- One Micro:bit v2 for the swarm controller
- Micro:bit v2 boards mounted on MazeBot robot chassis (original Cutebot hardware)
- Two onboard line sensors plus two external analog IR sensors per robot

Use [the setup guide](docs/setup.md) for tool requirements and programming steps.
Physical robot operation and calibration require the hardware; a successful build
alone does not verify navigation.

## Credits

Originally developed from the Northwestern CE346 Micro:bit v2 course starter
code. Board initialization and application builds use
[nrf52x-base](https://github.com/lab11/nrf52x-base). Third-party dependencies
retain their own licensing terms.
