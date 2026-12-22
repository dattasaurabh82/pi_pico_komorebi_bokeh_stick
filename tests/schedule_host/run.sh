#!/bin/sh
# Build and run the host tests for main/schedule_core and the button in
# main/controls (no hardware). fake/Arduino.h stands in for the pins.
set -e
cd "$(dirname "$0")"
clang++ -std=c++17 -Wall -Wextra -O1 -fsanitize=address,undefined -Ifake -o /tmp/test_schedule \
  test_schedule.cpp ../../main/schedule_core.cpp ../../main/controls.cpp
/tmp/test_schedule /usr/share/zoneinfo/
