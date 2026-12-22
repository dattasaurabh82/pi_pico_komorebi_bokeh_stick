#!/bin/sh
# Build and run the host tests for main/portal_core (no hardware).
# The /state answers are read back by python3's json module.
set -e
cd "$(dirname "$0")"
clang++ -std=c++17 -Wall -Wextra -O1 -fsanitize=address,undefined -o /tmp/test_portal test_portal.cpp ../../main/portal_core.cpp ../../main/settings_core.cpp
/tmp/test_portal /tmp/test_portal_state.txt
python3 -I check_state.py /tmp/test_portal_state.txt
rm -f /tmp/test_portal_state.txt
