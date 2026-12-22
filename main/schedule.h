// schedule.h: the evening schedule (evening_schedule.md).
// Two states: Running (the piece, as before) and Resting (no video, WiFi
// off, 48 MHz, waiting for the start time). A change of state is a restart.
// The time from NTP is kept in the RP2350's always-on timer, which keeps
// running across a restart (sigh, watchdog); a boot without NTP gets it back
// from there. The times, the weekends and the time zone come from settings.h:
// saved on the unit with the settings page, or the values in config.h.
//
// State lives in the power manager's scratch registers 0-5 (never flash);
// the SDK uses 6 and 7 only for deep sleep, the core none of them.
// What can be thought through without the Pico is in schedule_core.h.
#pragma once
#include <time.h>

namespace schedule {
// ---- clock ----
// Call once in setup(), after the boot's NTP attempt (skyc.bootSync), before
// display.begin(). ntpOk: NTP set the time just now.
void clockAfterBoot(bool ntpOk);

// The clock is known (from NTP now, or kept from an earlier NTP).
bool haveClock();

// The always-on timer holds a time. May be asked before clockAfterBoot().
bool clockKept();

// The clock of the device that saved on the settings page (seconds since 1970,
// UTC). It goes into the always-on timer, so a lamp without WiFi knows the time
// after the restart. A lamp with WiFi sets it again from NTP at its next start.
// No flash, no WiFi: safe at any time. Without power the time is lost.
void clockFromDevice(uint32_t utc);

// One log line: "[sched] clock: 2026-11-29 16:31:05 CET, Sunday (<source>)".
void logClock(const char* source);

// ---- window ----
// Inside the start..off window, on a day that is not skipped.
bool insideWindow(time_t t);

// The next start time after t (weekends skipped if set). 0 if the schedule
// is off or has no window.
time_t nextStart(time_t t);

// Call about once a second while Running. True once, when the clock crosses
// from inside the window to outside it: the off time.
bool offDue();

// ---- states ----
// Nothing ran before this start: a power-on, or the first start after a
// flash. Ask before lightOrRest(). Only then a missing WiFi opens the
// hotspot by itself (wifi_portal.h).
bool freshStart();

// Call in setup() after a real power-on: the projector waits in standby, so
// the first start of the light sends Power. The mark survives restarts (the
// first setup on the hotspot needs two) and is gone once Power went out, or
// once the unit rests.
void owePower();

// Call first in setup(), right after settings::begin(). When the state is
// Resting and the clock is known, this rests until the start time and then
// restarts into Running: it does not return. Otherwise it returns at once:
//  - not Resting.
//  - Resting inside the window (the times changed), the schedule off, or no
//    clock: Running, with the start flag set, so the projector gets Power.
//  - the settings page or a place was asked for: this start goes on for the
//    hotspot or the lookup. The state stays Resting, no IR.
// While it rests it reads the serial keys and the "surprise me" button: held
// for SETTINGS_HOLD_MS it opens the settings page.
void restIfResting();

// Call in setup() right after clockAfterBoot(). Light or rest:
//  - schedule off, start equal to off, or no clock: the light (all the time).
//  - inside the window, or a run by hand: the light.
//  - outside the window: rest. A projector that is on (the unit was Running)
//    is switched off first. Then it restarts into Resting and does not return.
// Returns true when this start sends Power and the input keys: it comes out
// of Resting, or a power-on still owes it. startFlag: takeStartFlag() of this
// start (then Power went out already). coldBoot: a real power-on, for the log.
bool lightOrRest(bool startFlag, bool coldBoot);

// Restart into Resting (after the off time).
void restNow();

// True once after a restart from Resting to run: the projector gets Power
// then, before WiFi.
bool takeStartFlag();

// Before a restart into the hotspot while Running: a run by hand goes on
// after it.
void carryRunByHand();

// ---- serial keys ----
// With a computer on the USB port (115200). The keys are read while Resting
// (inside restIfResting()) and while Running (keysWhileRunning()):
//  r  while Resting: run now. A restart as at the start time, the projector
//     gets Power and the input keys. While Running: nothing.
//  x  ends a run started with r: the off sequence, as at the off time, then
//     Resting until the next start. During the window, or Resting: nothing.
//  s  the settings page, like holding "surprise me": a restart into the
//     unit's hotspot (settings_page.md). After it the clock decides again.
//  ?  the state, the clock, the window, the next start and the sky's place.
//     Changes nothing.
//  p  and a place, then Enter: which sky this unit shows (place.h), like
//     p Beijing. The Pico restarts to take it: while Running the light
//     breathes out and the projector stays on; while Resting it rests again
//     after the lookup, with no IR.
// A run by hand also ends by itself: the next restart (the sigh, a watchdog)
// lands outside the window, switches the projector off and rests. One that
// reaches the start time carries on as the evening and ends at the off time.
//
// Call every loop() while Running. EndRun once, when x ends a run by hand: the
// caller then does the off sequence. Restart once, when p set a place: the
// caller breathes out and restarts, as for a sigh. Settings once, for s: the
// caller breathes out, calls WifiPortal::requestSettings() and restarts.
enum class KeyAction : uint8_t { None, EndRun, Restart, Settings };
KeyAction keysWhileRunning();
}
