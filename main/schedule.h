// schedule.h: the evening schedule (evening_schedule.md).
// Two states: Running (the piece, as before) and Resting (no video, WiFi
// off, 48 MHz, waiting for the start time). A change of state is a restart.
// The time from NTP is kept in the RP2350's always-on timer, which keeps
// running across a restart (sigh, watchdog); a boot without NTP gets it back
// from there. Local time comes from SCHEDULE_TIMEZONE in config.h.
//
// State lives in the power manager's scratch registers 0-5 (never flash);
// the SDK uses 6 and 7 only for deep sleep, the core none of them.
#pragma once
#include <time.h>

namespace schedule {
// ---- clock ----
// Call once in setup(), after the boot's NTP attempt (skyc.bootSync), before
// display.begin(). ntpOk: NTP set the time just now.
void clockAfterBoot(bool ntpOk);

// The clock is known (from NTP now, or kept from an earlier NTP).
bool haveClock();

// Local time by SCHEDULE_TIMEZONE. False without a clock.
bool localTime(struct tm& out);

// One log line: "[sched] clock: 2026-11-29 16:31:05 CET, Sunday (<source>)".
void logClock(const char* source);

// ---- window ----
// Inside the start..off window, on a day that is not skipped.
bool insideWindow(time_t t);

// The next start time after t (local time, weekends skipped if set). 0 if
// the schedule is off or has no window.
time_t nextStart(time_t t);

// Call about once a second while Running. True once, when the clock crosses
// from inside the window to outside it: the off time.
bool offDue();

// ---- states ----
// Call first in setup(), right after Serial.begin(). When the state is
// Resting and the clock is known, this rests until the start time and then
// restarts into Running: it does not return. Otherwise it returns at once;
// resting inside the window (the times changed) returns as Running with
// the start flag set, so the projector gets Power.
void restIfResting();

// Call in setup() right after clockAfterBoot(), before projector::boot()
// for a switch-on. Decides whether this boot runs:
//  - schedule off, start equal to off, or no clock: runs (all the time).
//  - inside the window: runs.
//  - outside the window: rests. After a switch-on the projector is in
//    standby, so no IR; after a restart while Running (a sigh just past the
//    off time, or the first clock after a boot without one) the projector is
//    on, so it is switched off first. Then it restarts into Resting and does
//    not return.
// coldBoot: a real power-on.
void restIfOutsideWindow(bool coldBoot);

// Restart into Resting (after the off time).
void restNow();

// True once after a restart from Resting at the start time: the projector
// gets Power then, as after a power-on.
bool takeStartFlag();

// ---- serial keys: run now, by hand ----
// For a look at the piece outside the window, with a computer on the USB
// port (115200). The keys are read while Resting (inside restIfResting())
// and while Running (keysWhileRunning()):
//  r  while Resting: run now. A restart as at the start time, the projector
//     gets Power and the input keys. While Running: nothing.
//  x  ends a run started with r: the off sequence, as at the off time, then
//     Resting until the next start. During the window, or Resting: nothing.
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
// caller breathes out and restarts, as for a sigh.
enum class KeyAction : uint8_t { None, EndRun, Restart };
KeyAction keysWhileRunning();
}
