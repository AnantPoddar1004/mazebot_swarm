# Project firmware only. Examples are built individually in software/examples.
.PHONY: all control-center robot-0 robot-1 robot-2 clean check-deps
all: control-center robot-0 robot-1 robot-2

check-deps:
	@test -f software/nrf52x-base/make/AppMakefile.mk || { \
		echo "Missing build dependency. Run: git submodule update --init --recursive"; exit 1; }

control-center: check-deps
	+$(MAKE) -C software/apps/control_center

robot-0 robot-1 robot-2: check-deps
	+$(MAKE) -C software/apps/cutebot_line_following_$(patsubst robot-%,%,$@)

clean: check-deps
	+$(MAKE) -C software/apps/control_center clean
	+$(MAKE) -C software/apps/cutebot_line_following_0 clean
	+$(MAKE) -C software/apps/cutebot_line_following_1 clean
	+$(MAKE) -C software/apps/cutebot_line_following_2 clean
