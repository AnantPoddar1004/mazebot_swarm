# Build and run

## Requirements

Install Git, Make, Python 3, pyserial, an `arm-none-eabi` GCC toolchain, and
OpenOCD. The target is the **Micro:bit v2 / nRF52833**, using Nordic SDK 16
and the IEEE 802.15.4 board configuration.

The original course setup uses these package commands:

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

## Build and flash

From the repository root:

```sh
make                       # Build all four project applications
make control-center        # Build just the control center
make robot-0               # Build just robot 0 (also robot-1 and robot-2)
```

Flash each application from its own directory with a board connected:

```sh
cd software/apps/control_center
make flash
```

Repeat for each robot using its corresponding `cutebot_line_following_N`
directory. The root build commands never flash a board. `make clean` removes
project build outputs. Examples can be built individually from their directories
under `software/examples` using `make`.

## Run

1. Flash the control center onto its own Micro:bit v2 and power it on.
2. Flash robots with their matching numbered firmware. IDs are currently set in
   both `main.c` and `movement.c`; keep them consistent when making changes.
3. Place explorers on the black-line maze and power them on. Their navigation
   loops start automatically. They stop at intersections to request commands.
4. Either board button on robot 0 or 1 reports completion and exits its loop.
   This is a manual finish signal, not automatic goal detection.

The radio uses channel **12**, PAN ID bytes **cd ab**, and addresses from
`addresses.c`. Robot 2 should be treated as experimental until route replay is
implemented; see [implementation status](architecture.md#current-limitations).

## Serial output and calibration

Serial output uses **38400 baud**. Replace the example port with the board's
actual device path:

```sh
python3 -m serial.tools.miniterm /dev/ttyACM0 38400
```

On macOS the port typically appears as `/dev/cu.usbmodem*`. Tune motor speeds in
`motor_driver.h` and the analog IR threshold in `sensor_tracking.h` for the
physical robots. The external sensors use SAADC inputs AIN2 (left) and AIN1
(right); the middle sensors use edge pins 13 and 14. Sensor value `0` means
black/path available, and `1` means white/no path.
