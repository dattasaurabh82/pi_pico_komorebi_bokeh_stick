# Evening schedule: proposal

The piece should run by itself in the office or the living room. Nobody touches it. It starts when the room gets dark in the evening, switches the projector and the light off at a set time, and does the same the next day.

This is a design proposal, written `2026-11-29`. There is no code yet. The open checks at the end decide the details before we write a spec.

## Contents

- [What we want](#what-we-want)
- [Decided](#decided)
- [Findings](#findings)
  - [Can the Pico 2 W sleep?](#can-the-pico-2-w-sleep)
  - [Is deep sleep worth it?](#is-deep-sleep-worth-it)
  - [Holes in the first plan](#holes-in-the-first-plan)
- [Proposal](#proposal)
  - [Three states](#three-states)
  - [Every state change is a restart](#every-state-change-is-a-restart)
  - [Waiting for evening](#waiting-for-evening)
  - [Running](#running)
  - [Done for today](#done-for-today)
  - [The clock](#the-clock)
  - [The projector's power state](#the-projectors-power-state)
  - [Resting: two phases](#resting-two-phases)
  - [Settings in config.h](#settings-in-configh)
- [Open decisions](#open-decisions)
- [To check before the spec](#to-check-before-the-spec)
- [Later, not now](#later-not-now)

---

## What we want

1. **Daytime**: the Pico rests. Every few minutes it reads the room's light.
2. **The room gets dark** in the evening: the projector comes on, the light starts.
3. **Off time**, say 21:00: the projector and the light go off, the Pico rests again.
4. **Next day**: the same again.

---

## Decided

Decided on `2026-11-29`:

1. **The sensor sits on the cage.** The BH1750 module mounts on the top plate (facing up) or the bottom plate (facing down), depending on how the cage hangs. It sees the room either way. We test the readings later, not now.
2. **One Pico does it all.** DVI, IR and the BH1750 on the same Pico 2 W.
3. **Off time**: a fixed clock time, in `config.h`.
4. **Earliest start**: an optional clock time in `config.h`. Before it, a dark rainy afternoon does not start the piece.
5. **Weekends**: a true/false in `config.h`. Office: skip Saturday and Sunday. Home: run every day.
6. **Not now**: power cuts (rare here, noted under [Later, not now](#later-not-now)) and the surprise button as a manual start or stop.

---

## Findings

### Can the Pico 2 W sleep?

**Yes.** The RP2350 has an always-on timer (the **AON timer**) in its power manager that can wake the chip from its lowest power state. The RP2040 could not do this without an external clock.

**Our core already has it.** The rp2040 core `6.4.0` on the Mac ships the Pico SDK's `pico_low_power`, `pico_aon_timer` and `hardware_powman`, and `libpico.a` contains the functions:

```text
low_power_sleep_until_aon_timer
low_power_dormant_until_aon_timer
low_power_pstate_until_aon_timer
low_power_pstate_until_gpio_pin_state
aon_timer_set_time, aon_timer_get_time, aon_timer_enable_alarm
powman_timer_set_1khz_tick_source_lposc_with_hz
```

**There is no Arduino wrapper.** The arduino-pico feature request for RP2350 deep sleep (issue 2528) is still open. We would call the SDK functions directly, as we already do for the watchdog.

**Rough currents**, from the SDK header `pico/low_power.h` in that core, measured on a Pico 2 (not the W) from VSYS at 5.2 V:

```text
Sleep                  5.9 mA
Dormant                3.3 mA
Pstate (SRAM0 on)      0.25 mA
Pstate (all SRAM off)  0.18 mA
```

> [!Important]
> **Three catches.**
>
> **Pstate wakes up as a restart.** The program runs from the top again; only the power manager's scratch registers and persistent data survive. The SDK uses the last two of those scratch registers itself.
>
> **The wake timer runs from the low-power oscillator, which is not precise.** On another RP2350 board a 60 s sleep woke after about 75 s (Pimoroni forum). Fine for "check again in 10 minutes". **Not a clock for "off at 21:00".**
>
> **USB serial is gone while it sleeps, and the W's WiFi chip was not part of those measurements.**

### Is deep sleep worth it?

**Not at first.** The Pico runs from the wall, so a few milliamps saved do not matter. What matters is that the projector is really off and dark during the day and the night.

We have never measured what the Pico draws while it runs the light. One reading with a USB meter in each state would settle how much resting saves.

### Holes in the first plan

1. **After the off time the room is still dark.** "Dark means start" would switch it straight back on at 21:01. It needs a **done for today** state that only ends the next morning.
2. **The projector lights up the room.** Once it runs, the sensor reads brighter. We read the light only while the projector is off, and once it runs it stays on until the off time.
3. **Power is one toggle code, and the Pico cannot see the projector.** If someone uses the remote, or a key is missed, the off-time Power would switch the projector on. See [The projector's power state](#the-projectors-power-state).
4. **The off time, earliest start and weekends need the real time**, and the wake timer is no clock. See [The clock](#the-clock).
5. **A cloud or a person's shadow** can dip the reading for a moment. One dark reading must not start the piece: a few in a row, and two thresholds (dark below one value, bright above a higher one).
6. **A lamp switched on before dusk** can keep the room from ever reading dark. A fallback could start it at sunset plus some minutes anyway; we already fetch today's sunset. Open decision.
7. **In summer it may never run.** In Berlin the sun sets after 21:00 in June, so with a fixed 21:00 off time the room is never dark before the off time. That is the correct behaviour, but it should be a known one.
8. **The video cannot simply pause.** PicoDVI starts once in `setup()`, and all WiFi must happen before it starts (the flash and WiFi rules in the main README). Going from light to no light and back is easiest as a restart.

---

## Proposal

### Three states

```mermaid
stateDiagram-v2
  [*] --> Waiting: "first switch-on"
  Waiting --> Waiting: "bright, or before<br/>earliest start"
  Waiting --> Running: "dark N times in a row,<br/>clock says go"
  Waiting --> Done: "dark, but weekend skipped<br/>or past the off time"
  Running --> Running: "sigh every 3 h"
  Running --> Done: "off time"
  Done --> Waiting: "daylight N times,<br/>or the morning time"
```

1. **Waiting for evening**: projector off, no video, the Pico rests and reads the light every few minutes.
2. **Running**: projector on, the light runs as it does today, sigh included.
3. **Done for today**: projector off, no video, the Pico rests until the next morning.

### Every state change is a restart

**The state lives in the power manager's scratch registers**, never in flash (the flash rule). Every change of state writes the new state and restarts the Pico, the way the sigh already does.

- **Waiting to Running**: restart, then the normal boot: WiFi and sky first, then Power and the input keys, then the video.
- **Running to Done**: the light fades out like a sigh, Power goes out by IR, restart into Done. No video starts.
- **Done to Waiting**: no restart needed, both rest the same way.

**The first switch-on has no state in the registers and starts in Waiting**, with the projector assumed in standby. This replaces today's rule "a real power-on sends Power".

### Waiting for evening

Every few minutes (setting):

1. **Read the light.** Wake the BH1750, one high-resolution reading (about 120 ms), sleep it again.
2. **Bright**: reset the dark count, rest again.
3. **Dark**: count it. Below N in a row, rest again.
4. **Dark N times in a row**: join WiFi, set the clock by NTP, check the clock rules:
   - **Weekend and weekends skipped**: go to Done.
   - **Before the earliest start**: rest, check again next time.
   - **At or after the off time**: go to Done.
   - **Otherwise**: go to Running.

### Running

As today, with two changes:

- **Power and the input keys go out at the start of Running**, not only after a power-on. A sigh or watchdog restart while Running sends nothing, as today.
- **At the off time**: fade out, switch the projector off with `projector::switchOff()` (Power once, or twice for a projector that asks to confirm, from the profile), and restart into Done.

The light sensor is not used for decisions while Running. It can still be logged.

> [!Note]
> **If there is no clock** (no WiFi that evening), the off time cannot be checked. A maximum run time (setting) stops the evening anyway.

### Done for today

Every few minutes:

1. **Read the light.** Bright N times in a row means a new day: go to Waiting.
2. **Or the morning time** (setting, for a room that never gets bright, like an office without windows): go to Waiting.

Daylight is the main signal, so a drifting clock in Done does little harm.

### The clock

**NTP sets the clock at every start of Running**, as the sky already does. The crystal keeps it exact while Running.

**While resting, two cases:**

- **Phase 1 (light rest, no Pstate)**: the crystal keeps running, so the clock stays exact. The clock from the last NTP carries through Waiting and Done.
- **Phase 2 (Pstate)**: only the AON timer runs, on the imprecise oscillator. Either we measure the oscillator against the crystal before going to sleep and tell the timer its real speed (`powman_timer_set_1khz_tick_source_lposc_with_hz`), or we join WiFi for NTP before each clock decision. Not needed now: phase 2 is dropped.

**The clock is needed only at decision points**: dark detected in Waiting (earliest start, weekend, off time), the off time in Running, and the morning time in Done. All in local time, with the offset Open-Meteo already gives us.

### The projector's power state

**The problem**: Power is one toggle code, and the Pico has no way to see whether the projector is on.

**Option A, recommended: switch the projector's 12 V.** The projector already runs from the 12 V brick through the terminal block. A logic-level MOSFET (or a relay module) on that line, on one free GPIO:

- **On**: 12 V on, the projector comes up in standby, then the existing Power sequence, the same one that already works after power is applied.
- **Off**: Power by IR, a short wait for the fan, then 12 V off.
- **Gain**: the state is always known, no standby draw, and the blower fan could follow the projector too.

**Option B: IR only, checked with the light sensor.** After Power, check whether the reading jumps. The sensor sits on the cage, so it may see the projector's light. Fragile; depends on how the cage hangs.

**Option C: IR only, trusted.** Works as long as nobody touches the remote.

### Resting: two phases

1. **Phase 1, light rest**: no video, WiFi off, the clock turned down, a read every few minutes, everything else idle. USB serial keeps working for debugging, the clock stays exact. Build and test the logic this way first.
2. **Phase 2, Pstate**: deep sleep between reads, wake by the AON timer, every wake a restart into Waiting or Done. **Dropped** `2026-11-29`: it works, but saves nothing that matters on mains power (see [Current draw](#current-draw)).

### Settings in config.h

Names and values are a first proposal; the values come from the light tests.

```cpp
// --- Evening schedule ---
constexpr bool     SCHEDULE_ENABLED        = true;   // false: run all the time, as today
constexpr uint16_t SCHEDULE_DARK_LUX       = 15;     // below this the room counts as dark (to measure)
constexpr uint16_t SCHEDULE_BRIGHT_LUX     = 80;     // above this the room counts as bright (to measure)
constexpr uint8_t  SCHEDULE_READS_IN_A_ROW = 3;      // readings in a row before dark or bright counts
constexpr uint8_t  SCHEDULE_CHECK_MINUTES  = 5;      // how often to read the light while resting

constexpr uint8_t  SCHEDULE_EARLIEST_START[2] = {16, 0};  // never start before 16:00; {0, 0} = no limit
constexpr uint8_t  SCHEDULE_OFF_TIME[2]       = {21, 0};  // projector and light off at 21:00
constexpr uint8_t  SCHEDULE_MORNING_TIME[2]   = {6, 0};   // Done ends at 06:00 even without daylight
constexpr bool     SCHEDULE_SKIP_WEEKENDS     = false;    // true for the office: no Saturday, Sunday
constexpr uint8_t  SCHEDULE_MAX_RUN_HOURS     = 6;        // stop anyway when there is no clock

constexpr uint8_t  PIN_PROJECTOR_12V = 20;   // Option A only: MOSFET gate (free pin, to check)
```

---

## Open decisions

Decided on `2026-11-29`:

- [x] **Projector power**: Option C for now, IR only. Option A, the 12 V switch, goes to [Later, not now](#later-not-now).
- [x] **Sunset fallback**: yes. It starts at sunset plus N minutes even if the room never reads dark (a lamp switched on early).
- [x] **The fan**: keeps running with the Pico for now. Switching it with the projector goes to [Later, not now](#later-not-now).

---

## To check before the spec

The quick ones ran in one go in [tests/sleep_spike](../tests/sleep_spike/sleep_spike.ino) on `2026-11-29`, on the Kleinanzeigen Pico with the BH1750, in about 3 minutes. Results under [Sleep spike results](#sleep-spike-results).

Open:

- [ ] **Light levels, the rest**: dusk (when the room starts to count as dark), and your lamps measured facing up and facing down. So far in [Light levels](#light-levels).
- [ ] **Reset reason string after a Pstate wake**: what `rp2040.getResetReason()` says was not captured (the wake reports were printed before USB came back). We do not need it: the power manager's `chip_reset` register marks the wake (see below).
- [ ] **A restart from light rest into Running** brings DVI up at 252 MHz as today.
- [ ] **Summer**: with a 21:00 off time, how many weeks the room is never dark early enough. Fine, but write it in the README.

Done:

- [x] **Projector light on the sensor**: none, even in the dark. These LCD projectors are dim and the picture lands far from the cage (`2026-11-29`). The sensor may be read while the projector runs.
- [x] **Current draw** (`2026-11-29`, USB meter with 10 mA steps between the Mac and the Kleinanzeigen Pico, HDMI cable plugged in, 4.56 V): see [Current draw](#current-draw). Deep sleep saves nothing this meter can see, so **phase 2 is dropped**: we build light rest only.
- [x] **Off by IR, per projector**: the Kleinanzeigen YG300 needs Power twice (the first press asks to confirm), the AliExpress one switches off with one press (`2026-11-29`). The profile keeps it (`power_off`), the tool sets it with 'f' on Edit and tries it with 'f' on Replay, and `main/` has `PROJECTOR_OFF_PRESSES` and `projector::switchOff()`.
- [x] **Scratch registers survive a watchdog restart and a Pstate wake.** The core uses none of the power manager's 8 scratch registers; the SDK takes 6 and 7 for Pstate, so 0 to 5 are ours.
- [x] **The AON timer keeps running across a watchdog restart**, so Done keeps its clock without NTP.
- [x] **A Pstate wake is recognisable**: the `HAD_SWCORE_PD` bit in `chip_reset`, plus our own state in the scratch registers. A first switch-on shows `HAD_POR` and empty scratch registers.
- [x] **Light rest works**: clock at 48 MHz, WiFi off, USB alive, light read every 10 s.
- [x] **WiFi plus NTP takes 13 to 15 s** (join about 10 s).

### Light levels

BH1750 on the bench in the living room, `2026-11-29`:

```text
Dark room (night)                1.7 lx
Lamps on (night, orientation not noted)   50 to 97 lx
Midday daylight, facing down     37.5 lx   (12:30, steady)
Midday daylight, facing up      231 lx     (12:32, sliding 235 to 230)
```

1. **Dark is easy.** 1.7 lx sits far below everything else, facing up or down: the dark threshold can be low (a few lx) and safe.
2. **Facing up, daylight reads more than twice the brightest lamp reading so far.** A morning threshold around 150 lx could tell daylight from lamps. Not trusted until the lamps are measured facing up too.
3. **Facing down, daylight reads below lamp level.** A hanging cage (sensor facing down) cannot tell morning from a lamp: there, Done ends by the morning time setting, not by the sensor.
4. **So the morning rule depends on how the cage is mounted.** Either a setting for the mounting, or the morning time as the main rule with daylight only as an early exit when it is clearly brighter than any lamp.

Next: a dusk log from the afternoon into the evening (he says when), lamps switched on and off once, facing up and facing down.

### Current draw

Measured with the main sketch (Running) and [tests/power_spike](../tests/power_spike/power_spike.ino) (the rest, 40 s each):

```text
Running (main: video, WiFi)       0.06 A   about 0.27 W
Awake, 150 MHz, WiFi off          0.01 A
Light rest, 48 MHz, WiFi off      0.00 A   under 10 mA
WiFi joined, idle                 0.04 A
Deep sleep (Pstate)               0.01 A   at the edge of the meter's step
```

1. **The whole Pico is cheap to run.** Running all day is about 6.5 Wh, roughly 2.4 kWh a year.
2. **Light rest and deep sleep look the same** on this meter: both at or under about 10 mA. What still draws in deep sleep (the board's regulator, the DVI Sock, the sensor) is not visible at this resolution.
3. **WiFi is the biggest load after the video**: keep it off while resting, as planned.
4. **What matters is the projector**, which light rest already switches off.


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

1. **Deep sleep works from the Arduino core.** Three 20 s Pstate sleeps, each woken by the AON timer by itself. The BH1750 reads fine right after each wake: 181 ms from power-up to a value.
2. **The low-power oscillator is far off.** It runs at 27983 Hz, not 32768: uncorrected, the AON timer would lose about 9 minutes per hour while asleep.
3. **Correcting it works while awake**: measured against the crystal and fed back, the error drops to -449 ppm (1.6 s per hour). Pstate uses that value too, through the SDK's `powman_timer_get_lposc_calib_freq()`, which the spike overrides.
4. **Across sleeps it held less well**: after a watchdog restart and three 20 s sleeps, the AON timer was 1.5 s ahead of NTP. This run cannot say which step added it; most likely the oscillator runs at another speed while the chip sleeps.
5. **Local time and weekday** come out right with a time zone rule (CET/CEST): `05:31 CET, Sunday (weekend)`. The main sketch uses the offset from Open-Meteo instead; both work.
6. **Serial output right after a wake is lost**: the Pico prints before the Mac has the port back. Results that matter must be kept in the scratch registers and reported later, as the spike does.

> [!Important]
> **What this means for the design.**
>
> **Phase 1, light rest, is confirmed.** The crystal keeps running, so the clock stays exact through Waiting and Done.
>
> **Phase 2, deep sleep, works, but its clock is only good for "check again in a few minutes".** Before a clock decision (earliest start, weekend, off time, morning time), it needs NTP again, about 15 s of WiFi.
>
> **We build phase 1 only.** The current draw shows deep sleep would save nothing that matters (see [Current draw](#current-draw)).

---

## Later, not now

- **Power cuts**: rare here. After a cut, the scratch registers are empty and the Pico starts in Waiting, while the projector is in standby. With Option A this is safe. Without it, check again later.
- **Manual start and stop** with the surprise button while resting or running.
- **Deep sleep (phase 2)**: works ([sleep spike](#sleep-spike-results)), but saves nothing visible on a USB meter. Only worth it on a battery.
- **Switch the projector's 12 V** with a logic-level MOSFET on GP20 (Option A), so the Pico always knows whether the projector is on, and nothing draws standby power.
- **The blower fan follows the projector**, on the same switch.
