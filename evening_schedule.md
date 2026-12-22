# Evening schedule: spec

The piece runs by itself in the office or the living room, by the clock. At the start time the light and the projector come on; at the off time both go off and the Pico rests until the next day's start time. Nobody touches it.

> [!Important]
> **Since `2026-12-22` the times, the weekends and the time zone are set on the lamp's [settings page](settings_page.md#the-lamp-page).** What is saved on a unit counts. The values in `config.h` below are what a unit starts with.

Spec written `2026-11-29`. No code yet. It replaces the first proposal, which started the piece when the room got dark: that plan and its light readings are kept under [Background](#background).

## Contents

- [How it behaves](#how-it-behaves)
- [Decided](#decided)
- [Two states](#two-states)
- [Switch-on](#switch-on)
- [Running](#running)
- [Resting](#resting)
- [Run now, by hand](#run-now-by-hand)
- [The clock](#the-clock)
- [The projector](#the-projector)
- [Settings in config.h](#settings-in-configh)
- [Log lines](#log-lines)
- [What changes in main/](#what-changes-in-main)
- [Build steps](#build-steps)
- [Bench tests](#bench-tests)
- [Step 2 test](#step-2-test)
- [Step 3 test](#step-3-test)
- [Step 4 test](#step-4-test)
- [Step 5 test](#step-5-test)
- [Later, not now](#later-not-now)
- [Background](#background)
  - [The first plan, by the light sensor](#the-first-plan-by-the-light-sensor)
  - [Light levels](#light-levels)
  - [Sleep spike results](#sleep-spike-results)
  - [Current draw](#current-draw)

---

## How it behaves

1. **At the start time**, 16:00 by default: the light starts and the projector comes on (Power, then the input keys if the profile has them).
2. **At the off time**, 21:00 by default: the light breathes out, the projector switches off (Power once, or twice for a projector that asks to confirm), and the Pico rests.
3. **Resting** until the next start time: no video, WiFi off, slow clock.
4. **Every day the same.** With weekends skipped (a setting, for the office), Saturday and Sunday stay resting.

---

## Decided

Decided on `2026-11-29`:

1. **By the clock only.** The BH1750 light sensor is not used; it stays wired for later.
2. **Start and off time are fixed clock times in `config.h`**, 16:00 and 21:00 by default. A window past midnight (18:00 to 01:00) works too.
3. **Weekends**: a true/false in `config.h`, off by default (home); true for the office.
4. **Resting is light rest**: no video, WiFi off, 48 MHz. No deep sleep (see [Current draw](#current-draw)).
5. **The projector by IR only.** Power to switch on, Power once or twice to switch off, from the profile. No 12 V switch for now.
6. **Not now**: power cuts, a manual start or stop with the button, the 12 V switch, fan control. Listed under [Later, not now](#later-not-now).

---

## Two states

```mermaid
stateDiagram-v2
  [*] --> Running: switched on inside the window,<br/>or no clock
  [*] --> Resting: switched on outside the window,<br/>no IR
  Running --> Running: sigh every 3 h, no IR
  Running --> Resting: off time, fade out,<br/>projector off, restart
  Running --> Resting: restart outside the window,<br/>projector off first
  Resting --> Running: start time, restart, Power
  Resting --> Running: inside the window after<br/>the times changed, Power
  Resting --> Running: r on serial, restart, Power
  Running --> Resting: x on serial after r,<br/>projector off, restart
  Resting --> Resting: weekend skipped
```

1. **Running**: today's piece, unchanged: WiFi, sky, video, encoder, button, the sigh every 3 h.
2. **Resting**: no video, WiFi off, the clock turned down. It only watches the clock.

**Every change of state is a restart**, the way the sigh already works. That keeps the rule that all WiFi happens before the video starts (main README, "Two hard-won facts").

**The state lives in the power manager's scratch registers** (`powman_hw->scratch[0..5]`), never in flash. They survive a restart, the [sleep spike](#sleep-spike-results) showed it. Today's code uses the watchdog's scratch registers (portal flag, sigh, stage recorder); the power manager's are a separate set, so nothing collides.

---

## Switch-on

A switch-on (power-on, empty scratch registers) decides the state:

1. **WiFi and the clock**: `wifi.boot()` as today (portal included, when no network is saved), then NTP.
2. **Inside the window**, and not a skipped weekend day: Running. Power goes out once the clock is known, after NTP (about 15 s after switch-on instead of 3 s), then the input keys.
3. **Outside the window**: Resting. No IR: the projector stays in standby.
4. **No clock** (no WiFi, no NTP, none from a [device that saved](#the-clock)): Running, all the time, like today's piece. The log says why. Power goes out after the portal gives up (3 minutes when the network cannot be joined).
5. **A restart while Running that lands outside the window** (a sigh a few seconds before the off time, the first boot with a clock after a run without one, or the end of a [run by hand](#run-now-by-hand)): the projector is on, so it gets its off presses first, then the Pico rests.
6. **A restart that was not Running before** (the first start after a flash, the scratch registers empty) and lands outside the window: Resting, no IR, like a switch-on. Every boot that runs leaves a mark in the scratch register; without it the projector's state is not ours to change (`2026-12-17`).

> [!Note]
> **After a switch-on the projector is taken to be in standby.** That holds when the Pico and the projector are switched on together. The Pico never sees the projector; IR is one way.

---

## Running

Today's piece, with these changes:

1. **Power and the input keys go out at the start of Running**, after a switch-on inside the window and after a restart from Resting at the start time. A sigh or watchdog restart while Running sends nothing, as today.
2. **The off time**: the light breathes out the way the sigh does. Then `projector::switchOff()` sends Power once or twice (`PROJECTOR_OFF_PRESSES`, `PROJECTOR_OFF_GAP_MS` apart), the loop keeps running until the last press is out, the state becomes Resting, and the Pico restarts.
3. **The off time comes first**: a surprise or sigh fade that is running finishes, then the off fade starts. A sigh due after the off time does not start.
4. **The clock is checked once a second** in the loop; nothing else changes in the frame loop.

---

## Resting

1. **No video**: `display.begin()` is never called.
2. **WiFi off**: the radio is not started.
3. **48 MHz**: the clock turned down, as tested in the sleep spike (USB stays alive).
4. **Twenty times a second**: read the clock and the serial keys, feed the watchdog (8 s, as in Running).
5. **Once a minute**: a log line with the local time and when the next start is.
6. **At the start time**, on a day that is not skipped: the state becomes Running, and the Pico restarts.
7. **The encoder and the button do nothing** while resting.
8. **The serial keys are read**: `r` runs the piece now, `?` prints the state. See [Run now, by hand](#run-now-by-hand).

A watchdog restart while resting comes back resting, with no IR. Resting **inside** the window happens only after the times were changed and the Pico restarted: it then starts at once, as at the start time, with Power.

---

## Run now, by hand

For a look at the piece outside the window: after a flash at night, at a new place, before the first evening. Three keys over the USB serial port, 115200. No setting to change and none to put back. A fourth key, `s`, opens the [settings page](settings_page.md) like the held button; a run by hand goes on after it.

1. **`r` while resting**: the piece runs now. The Pico restarts as at the start time: Power, the input keys, WiFi, the light.
2. **`x`** ends that run: the light breathes out, the projector gets its off presses, the Pico rests until the next start time.
3. **`?`** prints the state, the clock, the window, the next start and the sky's place. It changes nothing.
4. **`p` and a place** sets which sky the unit shows, like `p Beijing`. That is its own topic: [sky_place.md](sky_place.md).

```text
[sched] state: resting
[sched] clock: 2026-12-17 03:53:49 CET, Thursday (now)
[sched] window: 16:00 to 21:00, weekends on
[sched] next start: Thursday 16:00 (in 12 h 07 min)
[sched] keys: r run now (while resting), x end a run by hand, ? this
```

What each key does in each state:

| Key | Resting | Running by the clock | Running by hand |
|---|---|---|---|
| `r` | runs now | nothing | nothing |
| `x` | nothing | nothing | off sequence, then resting |
| `?` | the state | the state | the state |

1. **A run by hand ends by itself.** The mark holds for one boot. The next restart, the sigh after 3 h at the latest or a watchdog, lands outside the window: the projector is switched off and the Pico rests.
2. **A run by hand that reaches the start time** carries on as the evening and ends at the off time.
3. **`x` does not stop the evening.** Inside the window a resting Pico starts again at once, so the key does nothing there.
4. **`r` takes the projector to be in standby**, as every start does. One that was switched on with the remote is switched off by it.
5. **The keys are read from the first frame.** During the boot (WiFi, the portal, NTP) they wait.
6. **No flash write, no WiFi**: the mark sits in the same scratch register as the state.
7. **The start is in the log, if the monitor is back in time.** A restart drops the USB port. The Pico waits 2 s for the monitor to come back, then goes on; a monitor that reconnects later misses the first lines (Power, WiFi). The Arduino IDE's serial monitor reconnects by itself and shows the whole start. One that does not (Serial Monster on the Mac) shows nothing of it (`2026-12-17`).

> [!Note]
> **Resting is not sleep.** It is a loop at 48 MHz with USB alive, so the serial port answers while the Pico rests.

---

## The clock

1. **NTP at every switch-on and every start of Running.** It is already part of the boot (`skyc.bootSync()`).
2. **The always-on timer keeps the time across restarts.** After each NTP the time is written to it (`aon_timer_set_time()`); after a restart the boot reads it back. The [sleep spike](#sleep-spike-results) showed it keeps running across a watchdog restart, on the crystal while the Pico is awake.
3. **Resting needs no WiFi for the time.** The crystal keeps the always-on timer exact, a few seconds a day at most; the next start of Running re-syncs it.
   - **A lamp without WiFi gets its clock from the device that saves** on the settings page, a phone or a computer (`2026-12-22`), see [The clock from the device](settings_page.md#the-clock-from-the-device). It is gone after a power cut, until the next "save".
   - **Without any clock** the lamp runs all the time.
   - **After a flash over USB** the timer runs about 9 to 10 seconds ahead, until the next NTP or the next "save" from a device. Known since the [Step 2 test](#step-2-test), point 4, and seen again on `2026-12-22`.
4. **Local time comes from a time zone rule in `config.h`** (POSIX TZ string, Berlin by default). It knows summer time, so the clock change Sundays need no network. Tested in the sleep spike (`CET`, weekday right). The sky keeps using the offset from Open-Meteo for the sun, as today.
5. **A valid clock**: a scratch register marks that the always-on timer was set, from NTP or from the device that saved. Without that mark there is no clock.
6. **NTP fails at a start of Running** (WiFi down at 16:00): the always-on timer still has the time, so the off time still works.

---

## The projector

1. **On**: Power, then the input keys, from the profile in the `config.h` block, exactly as today after a power-on.
2. **Off**: Power once (AliExpress YG300) or twice, 1.5 s apart (Kleinanzeigen YG300, it asks to confirm). From the profile: `PROJECTOR_OFF_PRESSES`, `PROJECTOR_OFF_GAP_MS`.
3. **Power is a toggle** on both, so the Pico sends it only at the start and the off time, never after a restart inside a state.

> [!Warning]
> **If someone uses the remote, the Pico's idea of the projector is wrong until the next switch-on.** A projector switched off by hand at 19:00 gets switched on by the 21:00 off press. The 12 V switch under [Later, not now](#later-not-now) would end this.

---

## Settings in config.h

A new block next to "Projector", names a first proposal:

```cpp
// ---------- Schedule: light and projector by the clock ----------
constexpr bool    SCHEDULE_ENABLED       = true;      // false: run all the time, as before
constexpr uint8_t SCHEDULE_START[2]      = {16, 0};   // hour, minute: light and projector on
constexpr uint8_t SCHEDULE_OFF[2]        = {21, 0};   // hour, minute: both off, the Pico rests
constexpr bool    SCHEDULE_SKIP_WEEKENDS = false;     // true for the office: no Saturday, Sunday
#define SCHEDULE_TIMEZONE "CET-1CEST,M3.5.0,M10.5.0/3"  // POSIX TZ rule, Berlin
```

1. **Start equal to off** counts as "all the time", like `SCHEDULE_ENABLED = false`. The log says so.
2. **Off earlier than start** is a window past midnight: 18:00 to 01:00 runs over midnight. A weekend skip then goes by the day the window starts.

---

## Log lines

New lines start with `[sched]`. Planned:

```text
[sched] clock: 2026-11-30 15:59:58 CET, Monday (from NTP)
[sched] switch-on at 12:31 CET: outside 16:00 to 21:00, resting
[sched] resting, next start Monday 16:00 (in 3 h 29 min)
[sched] start time: Running, restart
[sched] off time 21:00: breathing out, projector off (Power x2)
[sched] no clock (no WiFi): running all the time
[sched] schedule off (SCHEDULE_ENABLED false): running all the time
```

With the serial keys (`2026-12-17`):

```text
[sched] restart (Thursday 03:53), not running before, outside 16:00 to 21:00: resting. No IR
[sched] r: run now, by hand (Thursday 03:55): restart, the projector gets Power
[sched] run by hand (Thursday 03:55), outside 16:00 to 21:00: running until x, or the next sigh
[sched] x: ending the run by hand
[sched] by hand: breathing out, then the projector off (Power x1)
```

---

## What changes in main/

1. **`config.h`**: the schedule block above.
2. **New `schedule.h` / `schedule.cpp`**: the state in the scratch registers, the clock (always-on timer, TZ rule), the window and weekend check, the resting loop.
3. **`main.ino`**:
   - `setup()` asks the schedule first: rest, or run (and whether to send Power).
   - `projector::boot(coldBoot)` gets "send Power now" from the schedule instead of the reset reason alone.
   - `loop()` checks the off time once a second, starts the off fade, calls `projector::switchOff()`, restarts into Resting when the presses are out.
4. **`sky.cpp`**: unchanged. `main.ino` passes the result of `skyc.bootSync()` (NTP set or not) to `schedule::clockAfterBoot()`.
5. **Unchanged**: the engine, the sigh, WiFi rules, the portal, the projector key sending.

---

## Build steps

- [x] **1. Spec**: this document (`2026-11-29`).
- [x] **2. Clock** (`2026-11-29`): `main/schedule.h` / `schedule.cpp`, `schedule::clockAfterBoot()` after the boot's NTP in `main.ino`, `SCHEDULE_TIMEZONE` in `config.h`, the clock in the log at boot and every 10 min. Tested on the Kleinanzeigen Pico, see [Step 2 test](#step-2-test).
- [x] **3. Resting** (`2026-11-29`): the state in the scratch registers, `schedule::restIfResting()` first in `setup()`, `schedule::restNow()`, the slow loop with a log line a minute, the restart into Running at the start time with Power (`schedule::takeStartFlag()`), `schedule::insideWindow()` and `schedule::nextStart()` (weekends, summer time, a window past midnight). `SCHEDULE_ENABLED`, `SCHEDULE_START`, `SCHEDULE_OFF`, `SCHEDULE_SKIP_WEEKENDS` in `config.h`. Nothing goes into Resting by itself yet: that is steps 4 and 5. See [Step 3 test](#step-3-test).
- [x] **4. Off time** (`2026-11-29`): `schedule::offDue()` once a second while Running (true when the clock leaves the window), the sigh fade as the off fade, `projector::switchOff()` and `projector::offBusy()`, then `schedule::restNow()`. A sigh does not start or restart while the off is pending. Resting inside the window (the times changed) starts at once. See [Step 4 test](#step-4-test).
- [x] **5. Switch-on** (`2026-11-29`): `schedule::restIfOutsideWindow(coldBoot)` right after the clock; Power for a switch-on moved after NTP; a restart while Running outside the window switches the projector off first; "no clock", "schedule off" and "start equals off" run all the time. See [Step 5 test](#step-5-test).
- [ ] **6. Bench tests**: done on the Kleinanzeigen projector, `2026-11-29` (see [Bench tests](#bench-tests)). Open: the AliExpress projector on the wall (Monday `2026-11-30`, he flashes it), weekend skip, a window past midnight.
- [x] **7. Docs** (`2026-11-29`): a section in the main [README](README.md#evening-schedule-on-at-1600-off-at-2100) with the settings and the state diagram, the projector section and code layout updated, [projector_ir/README.md](projector_ir/README.md) on when komorebi sends the keys, `config.h` comments. To revisit after the AliExpress test on Monday.

- [x] **8. Run now, by hand** (`2026-12-17`): the serial keys `r`, `x`, `?` in `schedule.cpp` (resting loop and `schedule::keysWhileRunning()` in `loop()`), the mark for a boot that runs, no IR after a flash that was not running. See [Run now, by hand](#run-now-by-hand). Flashed on an AliExpress Pico at 03:53: "not running before ... resting. No IR". Tested on its YG300 at 04:02: `r` (Power at 5.1 s, WiFi joined at 15.8 s, Source, Up, OK from 16.0 s), `?` (running by hand), `x` (fade, Power, resting 2 s later), `?` (resting). The projector came on, showed the piece and went off.

Each step compiles and is flashed and tested on the bench before the next.

---

## Bench tests

With a short window in `config.h` (temp copies, the repo unchanged), serial log open. Kleinanzeigen YG300 on the wall, `2026-11-29`, 18:06 to 18:27:

- [x] **1. Switch-on outside the window**: resting, no IR, the projector stayed in standby (he saw it). `switch-on (Sunday 18:16): outside 18:09 to 18:14, resting. No IR: the projector stays in standby`.
- [x] **2. Start time**: restart, Power at 18:09:03, the projector came on and found HDMI by itself, the light on the wall.
- [x] **3. Off time, Kleinanzeigen profile**: at 18:14 fade out, Power twice 1.6 s apart, the confirm prompt, the projector off, resting until the next day.
- [ ] **4. Off time, AliExpress profile**: Power once, the projector off. Tested in the log only (step 4); the AliExpress projector on the wall comes another day, with its input keys at the start time.
- [x] **5. Switch-on inside the window**: Running, Power about 12 to 15 s after the switch-on (after NTP), the projector on. The first try (18:19) did not switch it on although Power went out; after he flashed the Kleinanzeigen build from projector_ir and switched on again (18:27), it worked. Not chased: most likely the IR LED's aim or a press too soon after the 12 V went in.
- [x] **6. Restart while resting**: comes back resting, no IR (step 3, a reflash while resting).
- [x] **7. Sigh while running** (sigh every 2 minutes for the test): 18:11 and 18:13, the light dark for a moment, "not a power-on: no IR", the projector stayed on.
- [x] **8. No WiFi**: running all the time, the log says why (step 5).
- [ ] **9. Weekend skip**: not run yet.
- [ ] **10. Window past midnight**: not run yet.

WiFi joined on every power-on with the normal setup (18:16, 18:19, 18:27).
---

## Step 2 test

On the Kleinanzeigen Pico, projector unplugged, `2026-11-29`. Temp copies of `main/` with the sigh set to 2 minutes (test only, not in the repo):

```text
16:27:06 [sched] clock: 2026-11-29 16:27:06 CET, Sunday (from NTP; the always-on timer set)
16:28:55 [sigh] 2 min up: breathing out, will reboot to refresh the sky
16:29:11 [sched] clock: 2026-11-29 16:29:11 CET, Sunday (from NTP; the always-on timer was +9 ms off)
...
16:36:42 [test] sigh reboot: WiFi skipped on purpose
16:36:42 [sched] clock: 2026-11-29 16:36:42 CET, Sunday (from the always-on timer, no NTP)
```

1. **First boot**: NTP sets the clock and the always-on timer. Local time, CET and the weekday are right (the Mac's clock in the log prefix agrees).
2. **Across a sigh restart the timer kept the time**: 9 ms off NTP afterwards.
3. **A restart without WiFi gets the time back from the timer** alone, right to the second.
4. **Found on the way**: the timer even survives a reflash, but it runs about 9 s **ahead** after each flash (`+8911 ms off`, positive means the timer was ahead of NTP). The next NTP corrects it; without WiFi the clock would be that many seconds early until then. Harmless for start and off times. Corrected `2026-11-29` after step 3 showed it: the first write-up said behind.
5. **Boot lines right after a restart can be lost on the Mac**: the Pico prints before the Mac has the port back. For the test a 4 s wait at boot was added to the temp copy; `main/` is unchanged.

---

## Step 3 test

Same bench, `2026-11-29`. A temp copy of `main/` with the start set a few minutes ahead and a test-only hook that rests right after the first boot (not in the repo):

```text
16:42:03 [sky] ntp set
16:42:08 [sched] clock: 2026-11-29 16:42:08 CET, Sunday (from the always-on timer, no NTP)
16:42:08 [sched] resting until Sunday 16:45: no video, WiFi off, 48 MHz
16:43:08 [sched] resting (Sunday 16:43), next start Sunday 16:45 (in 0 h 02 min)
16:45:05 [boot] start time: the projector gets Power
16:45:05 [proj] 4897 ms: sent Power (NEC 0x00 0xA8)
16:45:14 [sched] clock: 2026-11-29 16:45:14 CET, Sunday (from NTP; the always-on timer was +23 ms off)
16:45:17 [proj] done: input keys sent, the projector should be on HDMI
...
16:47:27 [sched] clock: 2026-11-29 16:47:36 CET, Sunday (from the always-on timer, no NTP)
16:47:27 [sched] resting until Sunday 16:51: no video, WiFi off, 48 MHz
16:51:03 [boot] restart from Resting at the start time
```

1. **Into Resting**: restart, the time from the always-on timer, no WiFi, no video, 48 MHz, a line a minute.
2. **At the start time**: restart into Running, Power at once (the projector was unplugged for this test), NTP (23 ms off after 3 minutes of rest), the input keys, the light.
3. **A restart while resting comes back resting**: a reflash during Resting booted straight back into Resting, no IR, no WiFi.
4. **Fixed on the way**: the boot after the start-time restart said "WATCHDOG REBOOT: the loop stalled", because the restart goes through the watchdog. It now says "restart from Resting at the start time".

---

## Step 4 test

Same bench, Kleinanzeigen Pico, projector unplugged (the IR only shows in the log), `2026-11-29`. Temp copies of `main/` with the window around the current time:

```text
16:57:01 [sched] off time 16:57: breathing out, then the projector off (Power x1)
16:57:01 [proj] 96465 ms: sent Power (NEC 0x00 0xA8)
16:57:01 [sched] restart into Resting
16:57:06 [sched] resting until Monday 16:44: no video, WiFi off, 48 MHz
...
17:02:01 [proj] switching off: Power x2, 1500 ms apart
17:02:01 [proj] 189294 ms: sent Power (NEC 0x00 0xA8)
17:02:02 [proj] 190877 ms: sent Power (NEC 0x00 0xA8)
17:02:02 [sched] restart into Resting
17:02:07 [sched] resting until Monday 16:59: no video, WiFi off, 48 MHz
```

1. **One press** (AliExpress block, logic only): fade, Power once, Resting until the next day's start.
2. **Two presses** (Kleinanzeigen block): after a rest and a start at 16:59, at 17:02 Power twice, 1.6 s apart, then Resting.
3. **The fade is the sigh's**: under a second from "breathing out" to the first press. Longer if wanted, later.
4. **Fixed on the way, resting inside the window**: the normal build flashed onto a resting Pico at 17:02 (inside 16:00 to 21:00) would have waited until the next day. It now starts at once, with Power.
5. **Fixed on the way, NTP after that start**: the time from the always-on timer was put on the system clock before NTP could answer, so NTP was skipped and the log said "+0 ms off" while the clock was 9 s ahead. Now the system clock stays unset there, and NTP ran: "+9063 ms off", corrected.
6. **The real projectors**, both, come in [step 6](#bench-tests).

---

## Step 5 test

Same bench, Kleinanzeigen Pico, projector unplugged, `2026-11-29`. He unplugged and replugged the USB cable for each switch-on:

```text
17:16:51 [sched] switch-on (Sunday 17:16): inside 16:00 to 21:00, running
17:16:51 [proj] 15512 ms: sent Power (NEC 0x00 0xA8)
...
17:17:53 [sched] restart (Sunday 17:17) while running, outside 18:00 to 21:00: projector off, then resting
17:17:58 [sched] resting until Sunday 18:00: no video, WiFi off, 48 MHz
...
17:21:53 [wifi] portal timed out, starting offline
17:21:53 [sched] no clock (no NTP): running all the time, no off time until a boot gets the clock
17:21:53 [proj] 201441 ms: sent Power (NEC 0x00 0xA8)
...
17:25:45 [boot] power-on / normal reset
17:26:51 [sched] resting (Sunday 17:26), next start Sunday 18:00 (in 0 h 34 min)
```

1. **Switch-on inside the window** (normal build): running, Power 15.5 s after switch-on, after NTP. A power-on clears the always-on timer ("set", not "off").
2. **Restart while running, outside the window** (a reflash with the window moved to 18:00): projector off (one press), then resting until 18:00.
3. **No clock**: the network could not be joined (see below), the portal waited 3 minutes, then running all the time, with Power.
4. **Switch-on outside the window**: resting, no IR. The "switch-on" line itself was cut off by the restart; the restart into Resting now waits 0.5 s so a connected computer gets the last lines.
5. **A reflash of the normal build onto the resting Pico at 17:27**: inside the window, so it started at once with Power.

> [!Note]
> **WiFi failed to join twice after a power-on (status 4), both times with a test copy that had an extra 4 s wait at boot** (added only to catch log lines). Without that wait the same copy joined at once, and the normal build, which never had the wait, joined every time. Settled: the wait was the cause; not chased further.

---

## Later, not now

- **Next: switch the projector's 12 V** with a logic-level MOSFET on GP20, so the Pico always knows whether the projector is on, and nothing draws standby power.
- **The blower fan follows the projector**, on the same switch.
- **Power cuts.** After a cut the Pico starts as a switch-on: inside the window it sends Power, which is right, since the projector lost power too.
- **Deep sleep**: works, but saves nothing visible on mains power. Only worth it on a battery.

---

## Background

### The first plan, by the light sensor

The first proposal (`2026-11-29`, morning) started the piece when the BH1750 saw the room get dark, with a "done for today" state until daylight came back, light thresholds, a sunset fallback and an earliest start time. It was dropped the same afternoon for the clock: simpler, and the light readings showed that the morning reset depends on how the cage is mounted. Its findings stay below.

### Light levels

BH1750 on the bench in the living room, `2026-11-29`:

```text
Dark room (night)                          1.7 lx
Lamps on (night, orientation not noted)   50 to 97 lx
Midday daylight, facing down              37.5 lx   (12:30, steady)
Midday daylight, facing up               231 lx     (12:32, sliding 235 to 230)
Afternoon, 16:08                           2.5 lx   (already near dark)
```

1. **Dark is easy to see**: 1.7 lx is far below everything else.
2. **Facing down, daylight reads below lamp level**, so a hanging cage cannot tell morning from a lamp.
3. **The projector's light does not reach the sensor**, even in the dark: these LCD projectors are dim and the picture lands far from the cage.

### Sleep spike results

[tests/sleep_spike](tests/sleep_spike/sleep_spike.ino) on the Kleinanzeigen Pico, `2026-11-29`:

```text
ok   NTP at the start
ok   USB alive during light rest (48 MHz, WiFi off)
info LPOSC as is: -146034 ppm = -525.7 s per hour; measured 27983 Hz
info LPOSC corrected: -449 ppm = -1.6 s per hour
ok   scratch registers survive a watchdog restart
ok   AON timer keeps running across a watchdog restart
ok   deep sleep 1 woke by itself (AON says 21.0 s incl. boot)
ok   deep sleep 2 woke by itself (AON says 21.0 s incl. boot)
ok   deep sleep 3 woke by itself (AON says 21.1 s incl. boot)
ok   NTP at the end
info AON timer vs NTP after restart + 3 sleeps: +1509 ms
```

1. **The power manager's scratch registers 0 to 5 are ours**: the Arduino core uses none, the SDK takes 6 and 7 only for deep sleep. They survive a watchdog restart.
2. **The always-on timer keeps running across a watchdog restart.** Awake, it ticks from the crystal.
3. **Light rest works**: 48 MHz, WiFi off, USB alive.
4. **WiFi plus NTP takes 13 to 15 s** (join about 10 s).
5. **Local time and weekday** come out right from the TZ rule: `05:31 CET, Sunday (weekend)`.
6. **Deep sleep works but keeps poor time**: its low-power oscillator runs at 27983 Hz instead of 32768. Not used.

### Current draw

USB meter in 10 mA steps between the Mac and the Kleinanzeigen Pico, HDMI cable plugged in, 4.56 V, `2026-11-29`. Running with the main sketch, the rest with [tests/power_spike](tests/power_spike/power_spike.ino):

```text
Running (main: video, WiFi)       0.06 A   about 0.27 W
Awake, 150 MHz, WiFi off          0.01 A
Light rest, 48 MHz, WiFi off      0.00 A   under 10 mA
WiFi joined, idle                 0.04 A
Deep sleep (Pstate)               0.01 A   at the edge of the meter's step
```

1. **The Pico is cheap to run**: all day is about 6.5 Wh, roughly 2.4 kWh a year.
2. **Light rest and deep sleep look the same** on this meter, so deep sleep is not worth its poor clock.
3. **WiFi is the biggest load after the video**: off while resting.
4. **What matters is the projector**, which resting switches off.
