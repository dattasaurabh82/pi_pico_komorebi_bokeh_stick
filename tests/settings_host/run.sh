#!/bin/sh
# Build and run the host tests for main/settings_core (no hardware).
set -e
cd "$(dirname "$0")"
clang++ -std=c++17 -Wall -Wextra -O1 -fsanitize=address,undefined -o /tmp/test_settings test_settings.cpp ../../main/settings_core.cpp
/tmp/test_settings /usr/share/zoneinfo/
