# Default builds only; programming requires an explicit flash target.
PYTHON ?= python3
BAUD ?= 38400
ROLE ?= swarm-controller
PORT ?=
.DEFAULT_GOAL := all
.PHONY: all help check-deps swarm-controller control-center robot-0 robot-1 robot-2 mazebot-0 mazebot-1 mazebot-2 flash-controller flash-0 flash-1 flash-2 clean ports monitor logs
all: swarm-controller mazebot-0 mazebot-1 mazebot-2

help:
	@echo "Build: make [swarm-controller | mazebot-0 | mazebot-1 | mazebot-2]"
	@echo "Program: make flash-controller | flash-0 | flash-1 | flash-2"
	@echo "Connect only the intended board. Flashing resets it."
	@echo "Serial: make ports; make monitor PORT=/dev/..."
	@echo "Capture: make logs PORT=/dev/... ROLE=mazebot-0 (Ctrl-C to stop)"
	@echo "Cleanup: make clean (firmware build outputs only)"

check-deps:
	@test -f software/nrf52x-base/make/AppMakefile.mk || { \
		echo "Missing build dependency. Run: git submodule update --init --recursive"; exit 1; }

swarm-controller: check-deps
	+$(MAKE) -C software/apps/swarm_controller

mazebot-0 mazebot-1 mazebot-2: check-deps
	+$(MAKE) -C software/apps/mazebot_$(patsubst mazebot-%,%,$@)

control-center: swarm-controller
robot-0: mazebot-0
robot-1: mazebot-1
robot-2: mazebot-2

flash-controller: check-deps
	+$(MAKE) -C software/apps/swarm_controller flash

flash-0 flash-1 flash-2: check-deps
	+$(MAKE) -C software/apps/mazebot_$(patsubst flash-%,%,$@) flash

clean: check-deps
	+$(MAKE) -C software/apps/swarm_controller clean
	+$(MAKE) -C software/apps/mazebot_0 clean
	+$(MAKE) -C software/apps/mazebot_1 clean
	+$(MAKE) -C software/apps/mazebot_2 clean

ports:
	$(PYTHON) -m serial.tools.list_ports

monitor:
	@test -n "$(PORT)" || { echo "Specify PORT=/dev/... (use make ports)"; exit 1; }
	$(PYTHON) -m serial.tools.miniterm "$(PORT)" "$(BAUD)"

logs:
	@test -n "$(PORT)" || { echo "Specify PORT=/dev/... (use make ports)"; exit 1; }
	$(PYTHON) software/tools/serial_log.py --port "$(PORT)" --baud "$(BAUD)" --role "$(ROLE)"
