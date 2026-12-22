# Komorebi (木漏れ日) Bokeh (暈け / ボケ) Stick

An ambient light installation: a Raspberry Pi Pico 2 W with a Pico DVI Sock
feeds a small pico projector, casting slowly breathing komorebi-like light
dapples (sunlight through foliage) onto a wall. Everything is generated
procedurally on the microcontroller: no video files, no computer. With
WiFi it quietly learns what the sky outside is doing and, by default,
gives back what the day withholds (see "A lamp that answers the sky").
By the clock it switches itself and the projector on in the evening and
off at night (see "Evening schedule"). WiFi, hours, time zone and sky are
set from a phone, on the lamp's own page (see "Settings").

Best viewed with the projector slightly defocused: the optical blur turns the
rendered falloffs into true soft penumbra.

> [!IMPORTANT]
> **Updating a clone on another machine,** for example the Orange Pi: do not `git pull`. Always take the repo as it is on GitHub:
>
> ```bash
> git fetch
> git reset --hard origin/main
> ```
>
> Changes made on that machine and not pushed are lost, so save them first.

## Hardware

- Raspberry Pi Pico 2 W (RP2350 + CYW43439 WiFi). A plain Pico / Pico W
  (RP2040) also runs the renderer; WiFi needs a W board.
- Pico DVI Sock, Luke Wren's CC0 design (the pi3g/buyzero production run;
  the Adafruit DVI Sock is the same pin map): D0 GP12/13, CK GP14/15,
  D2 GP16/17, D1 GP18/19.
- One wire from the Sock's J5 pad (the square one, +5V) to the Pico's
  VSYS (physical pin 39). It puts 5 V on HDMI pin 18. Some projectors
  show "No Signal" without it, see the tip below.
- Any HDMI display or projector (signal is DVI 640x480@60, content 320x240)
- One momentary button (GP7 to GND) and a KY-040 rotary encoder
  (GP6/8/9), see below.
- An IR LED (5 mm, 940 nm, generic) on GP21 (pin 27), cathode to GND,
  no resistor. It switches the projector on and off and, if needed,
  to HDMI, see
  [Projector: HDMI at power-on](#projector-hdmi-at-power-on).
- Optional: an IR receiver (VS1838B) on GP22, only for learning a
  remote's codes with [tests/ir_capture](tests/README.md#spikes-in-this-folder).

### Wiring

![alt text](assets/wiring.png)

>[!Tip]
> **Monitor works, projector says "No Signal"?** The Sock leaves HDMI pin 18 (+5V) unconnected. Two of our three YG300 projectors (the AliExpress ones) only take the signal when that pin has 5 V.
>
> Solder a wire from the Sock's J5 square pad to VSYS (pin 39). J5 is the unpopulated 2-pin spot behind the HDMI socket, next to GP15 (on the Adafruit Sock it is the `5` pad). The round pad is GND, leave it empty. VSYS is live on USB and on the buck converter.
>
> **Resolution, refresh rate and drive strength made no difference, the 5 V did.** See [tests/hdmi_probe](tests/README.md#spikes-in-this-folder).

### Enclosure

<img src="enclosure/assets/assembly/hero.png" alt="The finished cage with the projector, seen from the front and the port end" width="720">

>[!Tip]
> The enclosure details [enclosure/README.md](enclosure/README.md)

---

## Firmware

### Ready-made firmware

No Arduino IDE and no clone of this repo: the [latest release](https://github.com/dattasaurabh82/pi_pico_komorebi_bokeh_stick/releases/latest) has one file per kind of YG300 projector.

- **[komorebi_yg300-aliexpress.uf2](https://github.com/dattasaurabh82/pi_pico_komorebi_bokeh_stick/releases/latest/download/komorebi_yg300-aliexpress.uf2)**: the projector does not pick HDMI by itself after it lost power. The lamp sends Power, then Source, Up and OK.
- **[komorebi_yg300-kleinanzeigen.uf2](https://github.com/dattasaurabh82/pi_pico_komorebi_bokeh_stick/releases/latest/download/komorebi_yg300-kleinanzeigen.uf2)**: the projector finds HDMI by itself. The lamp sends only Power.

1. **Download** the file for your projector.
2. **Hold BOOTSEL** on the Pico 2 W and plug it into a computer. A drive named `RP2350` appears.
3. **Drag the file** onto that drive. The Pico restarts with the firmware.

Then set the lamp up on its own page, see [Settings](#settings-the-lamps-own-page). An update keeps the WiFi and the settings of a unit.

For another projector, see [projector_ir](#other-projectors-and-remotes-projector_ir).

### Build and flash

Requires the Raspberry Pi Pico/RP2040/RP2350 (Earle Philhower) core, NOT
the Mbed core, the "PicoDVI - Adafruit Fork" library and the "IRremote"
library (Library Manager). Verified with core 6.5.0 (arduino-cli 1.6.0),
PicoDVI 1.3.2 and IRremote 4.7.1.

Three ways to get the program onto the Pico:

1. **Arduino IDE.** Open `main/main.ino`, pick the board Raspberry Pi Pico 2 W, Upload. The CPU speed menu does not matter: PicoDVI sets 252 MHz itself.
2. **[flash.sh](flash.sh)**, on macOS with arduino-cli. It compiles and flashes any sketch of this repo:

   ```bash
   ./flash.sh                                    # main/, the piece
   ./flash.sh tests/hdmi_probe                   # any sketch folder
   ./flash.sh main --port /dev/cu.usbmodem1101   # when more than one Pico is on USB
   ```

   It restarts the Pico into BOOTSEL by itself, waits for the `RP2350` drive and copies the `.uf2`. A failed build stops it: nothing is flashed, an older build is never used. With more than one Pico on USB it stops and lists the ports. `./flash.sh --help` prints this.
3. **By hand**, when the board is wedged. Hold BOOTSEL while plugging in, then:

   ```bash
   cd main
   TMPDIR=/tmp arduino-cli compile --fqbn rp2040:rp2040:rpipico2w --export-binaries .
   cp build/rp2040.rp2040.rpipico2w/main.ino.uf2 /Volumes/RP2350/NEW.UF2
   ```

   `TMPDIR=/tmp` works around a macOS ctags bug in arduino-cli.

The WiFi, the sky's place and the settings of a unit live in the last 4 KB
of flash and survive reflashing.

### Release files

[release.sh](release.sh) tests the firmware and builds the files for a release: one `.uf2` per projector profile, into `release/`. That folder is not in the repo. macOS only, like [flash.sh](flash.sh).

```bash
./release.sh                  # build the release files into release/
./release.sh --out <folder>   # build them into another folder
./release.sh --help           # print the usage
```

Which projectors: the `PROFILES` list at the top of the script, with the names of the files in [projector_ir/profiles/](projector_ir/profiles/) without `.json`. Today: `yg300-aliexpress` and `yg300-kleinanzeigen`.

1. **Tools**: it checks that arduino-cli, python3, clang++ and shasum are there.
2. **Commit**: it reads the commit and warns when files are not committed. The commit then ends in `-dirty`: do not publish such a build.
3. **Tests**: it runs the four host test sets in [tests/](tests/README.md).
4. **Settings page**: it checks that [main/page_data.h](main/page_data.h) is what [settings_page/](settings_page/) makes now.
5. **Builds**: it builds [main/](main/) once per profile, in a temporary copy with that profile's keys in `config.h`. The repo's own [main/config.h](main/config.h) is never changed. The files are copied only when all builds worked.
6. **Release notes**: it prints the SHA-256 lines and the commit for them.

The upload to GitHub and the tag are done by hand. The script never edits `release/release_notes.md`.

## How it works

The renderer (in `main/`) is built around one constraint: the second core
is fully occupied generating the DVI signal (PicoDVI bit-bangs TMDS on
PIO, on RP2040 and RP2350 alike), and the renderer was written for a
Cortex-M0+ with no FPU. So everything expensive is precomputed once at
boot into lookup tables, and the per-frame work is integer adds,
multiplies, and shifts.

![Frame pipeline](assets/frame_pipeline.png)

- **8-bit paletted framebuffer, double-buffered** (`DVIGFX8`, 2 x 77 KB).
  A pixel byte means "amount of light"; a 256-entry pale warm-white palette
  turns that into color. Changing the mood's color = rewriting the palette.
- **Dapples are stamps.** One 96x96 soft radial sprite (smoothstep falloff)
  is precomputed; each of the 16 dapples stamps it scaled to its own
  width/height (ellipticity) and brightness, **additively** with saturation:
  overlapping dapples merge into brighter pools, like real light.
- **Motion is sums of slow sines.** Position = anchor + two small sine
  drifts (periods 100 to 330 s, amplitudes a few px) + a shared "wind" lean.
  Brightness and shape breathe on their own slow sines. Dapples stay
  anchored and breathe; they never travel. Position is a pure function of
  time: nothing accumulates, nothing can drift off.
- **Fresh constellation every power-up.** 16 stirred floating-ADC reads seed
  the RNG; anchors, sizes, periods and phases are re-dealt each boot while
  the overall character stays fixed.
- **Vignette pass** multiplies every pixel by an edge falloff (two 1-D
  tables, `vig = vigx[x] * vigy[y]`), forcing hard black at all four raster
  edges: the wall shows floating light, not a projected rectangle.
- **`swap()`** waits for vsync and flips buffers; no tearing, no half-drawn
  frames.

## The "surprise me" button

One momentary button between **GP7 (physical pin 10) and GND (physical pin
8 or 13)**, two adjacent pins, no resistor needed (internal pull-up).
Enclosure label: *surprise me*.

![Surprise button flow](assets/mood_button.png)

A press never hard-cuts. The light breathes out (~0.8 s eased fade to
black), the RNG is re-seeded from 16 stirred floating-ADC reads, all 16
dapples are re-dealt (new anchors, sizes, speeds, phases), and the light
breathes back in (~1.2 s). Same character, fresh constellation: the same
thing a power cycle does, minus the wait, plus the grace.

Debounce is 50 ms on the falling edge, and presses are ignored while a
fade is already running.

**Held for 3 seconds** it opens the [settings page](#settings-the-lamps-own-page), with the light on or asleep. A click while the lamp is asleep does nothing.

Mood *presets* (palette temperature + parameter ranges as data) remain an
easy future addition on the same engine.

## The encoder: warmth / breeze / density / contrast

A KY-040 rotary encoder (DT=GP6, CLK=GP8, SW=GP5, physical pins 9/11/7,
GND at pin 38, VCC to **3V3(OUT), never 5V, and not the 3V3_EN pad next
to it**) carries the three adjustable
parameters. Since the piece has no display, the interaction grammar is:

- **Click** cycles the selected parameter: warmth, breeze, density,
  contrast. The selected parameter *announces itself* on the wall in its
  own language. Warmth: a brief palette shimmer. Breeze: a single gust.
  Density: one dapple blinks out and back. Contrast: every pool tightens
  and brightens for a moment.
- **Turn** adjusts the selected parameter, hard-capped to safe ranges
  (warmth, breeze and contrast 0 to 100, density 8 to 28; limits chosen
  by visual spike tests, see `tests/density_spike`). Contrast is the
  "kind of light" dial: at 0 the pools are big, soft and dim like an
  overcast day, at 100 small, bright and hard-edged like full sun.
- After 30 s without interaction, selection falls back to warmth (the
  most lamp-like expectation).
- **Holding it** does nothing any more. The WiFi is changed on the
  [settings page](#settings-the-lamps-own-page) (next section).

Density changes never re-deal the field: all 28 dapples always exist and
melt in/out of visibility, so turning the knob feels continuous.

The four dials set the baseline. When the piece is online, the sky adds
its own offset on top (next section); the serial log shows both numbers
per detent, "set" and "on the wall".

The encoder is read via **pin-change interrupts** (full quadrature
table), not polling: the render loop runs at 60 Hz (vsync-locked), far
too slow to poll a fast twirl. The four parameters are session-only by design; see the flash rule below.

## Settings: the lamp's own page

WiFi, on and off times, weekends, time zone and the sky's place are set on a page the Pico serves itself, on its own hotspot. No computer, no app, no reflash.

<img src="assets/settings_page/phone_wifi.png" alt="The WiFi page on a phone" width="220"> <img src="assets/settings_page/phone_lamp_1.png" alt="The Lamp page on a phone" width="220">

1. **Hold the "surprise me" button for 3 seconds**, with the light on or asleep. The light breathes out and the hotspot **komorebi** opens (WPA2 password `komorebi`, both in [main/config.h](main/config.h)).
2. **Join it with a phone or a laptop.** The page opens by itself, or at `http://192.168.4.1`.
3. **Set what is needed and tap "save".** The lamp restarts and the clock decides: light or rest.

A lamp with no WiFi stored opens the hotspot by itself at power-on. With nobody on the page for 3 minutes the hotspot goes away and the lamp carries on, offline when it has no WiFi.

A lamp without WiFi takes the time from the phone or computer that saves, so its hours work there too, see [The clock from the device](settings_page.md#the-clock-from-the-device).

The guide with pictures, the rules behind it and what is still to test are in [settings_page.md](settings_page.md).

> [!Important]
> **The wall is dark while the hotspot is open.** The lamp shows light or serves the page, never both.

It is deliberately plain: no third-party WiFi manager, only the WiFi, WebServer, DNSServer and EEPROM libraries that ship with the core ([main/wifi_portal.cpp](main/wifi_portal.cpp)). If a Mac is attached, the boot log is on the USB serial port at 115200 (`[wifi]` lines; the board waits 2 s for a host).

**The flash rule** (why all of this happens before the video starts) is
explained under "Two hard-won facts" below.

## Projector: HDMI at power-on

Our YG300 projectors wait in standby after a power loss. So the Pico
presses the remote's Power key for them, from an IR LED on GP21 pointed at
the projector's IR window. Some projectors then find HDMI by themselves.
Others, like the AliExpress YG300s, start on their first input; for those
the Pico also presses the keys that pick HDMI.

The keys and the waits live in a marked block in
[main/config.h](main/config.h), written by the projector_ir tool:

```cpp
constexpr ProjectorKey IR_KEY_POWER  = {"Power",  "NEC", 0x00, 0xA8, nullptr, 0};
constexpr ProjectorKey IR_KEY_SOURCE = {"Source", "NEC", 0x00, 0x97, nullptr, 0};
// ... Up, OK

constexpr ProjectorStep PROJECTOR_POWER = {&IR_KEY_POWER, 3000, 0};
constexpr uint8_t       PROJECTOR_OFF_PRESSES = 1;   // Power presses to switch off
constexpr uint32_t      PROJECTOR_OFF_GAP_MS  = 1500;

constexpr bool          PROJECTOR_SELECT_INPUT = true;
constexpr ProjectorStep PROJECTOR_INPUT_SEQUENCE[] = {
  {&IR_KEY_SOURCE, 8000, 0},
  {&IR_KEY_UP,     1500, 0},
  {&IR_KEY_OK,     1500, 0},
};
```

Each key names its IRremote protocol (`"NEC"` here), so remotes with
other protocols work too, and keys no protocol matches are sent as raw
timings.

Power goes out at the start time of the [evening schedule](#evening-schedule-on-at-1600-off-at-2100),
or after a switch-on inside its window. Source 8 s after Power, then each
key after the one before. Set `PROJECTOR_SELECT_INPUT` to `false` for a
projector that finds HDMI by itself: it then gets Power only.

`PROJECTOR_OFF_PRESSES` says how to switch the projector off: 1 for the
AliExpress YG300 (Power is a plain toggle), 2 for the Kleinanzeigen one
(the first press asks to confirm). The
[evening schedule](#evening-schedule-on-at-1600-off-at-2100) sends them at
its off time.

At the start time Power goes out in `setup()`, before WiFi. After a
switch-on it goes out once NTP has set the clock, about 15 s in, because
the clock decides whether the projector should be on at all. The input
keys go out from the render loop, so the light starts as usual while the
projector boots.
Each key takes about 68 ms on core 0; the video core is not disturbed
(see [tests/ir_dvi_spike](tests/README.md#spikes-in-this-folder)).

**Power is one toggle code**, so the Pico sends it only at a real
switch-on (Pico and projector switched on together), at the start time
and at the off time. A sigh, watchdog, portal or flash reboot sends
nothing.

> [!Warning]
> **Not for projectors that switch themselves on after a power loss.** The Power key would switch them off.

> [!Note]
> **After a first setup the lamp still owes the projector Power** and sends it when the light starts. This is not checked with a projector yet, see [Still to test](settings_page.md#still-to-test). If the wall stays dark, switch everything off and on once.

### Other projectors and remotes: projector_ir

[projector_ir](projector_ir/README.md) is a terminal tool that teaches
the Pico another projector's remote. You record the remote once by hand,
tidy the waits, let the Pico replay it until the picture lands on HDMI,
and save it as a profile. Then the tool builds komorebi with that profile
and flashes it, or writes it into the block in `config.h` above.

> [!Important]
> **Clone the whole repo to use it.** The tool builds [main/](main/) next to it, so `projector_ir/` alone cannot build anything. Start it with `uv run main.py` inside `projector_ir/`, see its [README](projector_ir/README.md#before-you-start).

The codes of the YG300 remote are also in
[tests/README.md](tests/README.md#ir-codes-yg300-remote).

## Evening schedule: on at 16:00, off at 21:00

The piece runs by itself, by the clock. At the start time the light and
the projector come on; at the off time the light breathes out, the
projector gets its off presses, and the Pico rests until the next day's
start time: no video, WiFi off, a slow clock. The full spec, the tests
and what we measured on the way are in
[evening_schedule.md](evening_schedule.md).

Times, weekends and time zone are set on the [settings page](settings_page.md#the-lamp-page). What is saved on a unit counts. The values a unit starts with sit in [main/config.h](main/config.h), next to the projector block:

```cpp
constexpr bool    SCHEDULE_ENABLED       = true;      // false: run all the time, as before
constexpr uint8_t SCHEDULE_START[2]      = {16, 0};   // hour, minute: light and projector on
constexpr uint8_t SCHEDULE_OFF[2]        = {21, 0};   // hour, minute: both off, the Pico rests
constexpr bool    SCHEDULE_SKIP_WEEKENDS = false;     // true for the office: no Saturday, Sunday
#define SCHEDULE_TIMEZONE "CET-1CEST,M3.5.0,M10.5.0/3"   // Berlin
```

A start equal to the off time means all the time; an off time earlier
than the start is a window past midnight.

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

For a look at the piece outside the window, three keys over the USB
serial port (115200): `r` while resting runs it now, `x` ends that run,
`?` prints the state, the clock and the next start. A fourth key, `s`,
opens the [settings page](settings_page.md) like the held button. A run started with
`r` also ends by itself at the next sigh. Use a monitor that reconnects
by itself after a restart (the Arduino IDE's does), or the lines of the
start are lost. More in
[evening_schedule.md](evening_schedule.md#run-now-by-hand).

The clock comes from NTP at every boot and is kept in the RP2350's
always-on timer, which survives a restart, so a resting Pico knows the
time without WiFi. Local time, summer time included, comes from the time
zone rule. Without WiFi at switch-on there is no clock until somebody
saves on the [settings page](settings_page.md#the-clock-from-the-device):
until then the piece runs all the time, as before.

> [!Warning]
> **The Pico never sees the projector, IR goes one way.** If someone switches the projector off with the remote, the off press at 21:00 switches it on again. Leave the remote alone, or switch everything off and on once.

## A lamp that answers the sky (in progress)

Once the piece is online it learns, roughly, what the sky is doing
outside: where the sun is, how cloudy or rainy it is, how windy, what
season. It
then uses that knowledge the way a good lamp would, not the way a window
would. On a grey November afternoon it grows brighter, warmer and denser,
like a summer canopy that isn't there. At night it becomes the light the
day withheld. On a sunny June noon it mostly leaves you alone, because
nothing needs compensating. We call this **complement** mode, and it is
the default.

The other mode, **mirror**, does the opposite: the wall shows the sky as
it is. Night is dim and cool, a storm is lively, winter is sparse. Same
model, sign flipped.

Switching between the two is part of the "surprise me" gesture: press
once and the light breathes out and back in with a fresh constellation,
as always. Press twice quickly and it breathes back in as the other
world. The breath is the announcement; there is no other indicator.

What the data changes is deliberately small and slow. Your encoder
settings for warmth, breeze, density and contrast are the intent; the
sky only nudges around them, and every nudge fades in over minutes, so
an hourly update never pops. One constant sets how much the sky is
allowed to nudge at all. Five things are nudged: warmth (sun height,
cooled by cloud), breeze (wind), density (season), brightness (sun and
cloud), contrast (cloud and rain: overcast light is flat, sun is crisp).

Where the knowledge comes from, all free, no accounts, no keys:

- **Open-Meteo** for cloud cover, wind, precipitation, sunrise and sunset,
  and the local time offset. One small request at every boot and sigh.
- **NTP** (the same time servers every computer uses) for the clock.
- **ip-api.com** for a city-level location from the network the piece is
  on, so it still knows where it is after moving house. The sun's height
  and direction are then computed on the board itself, no service needed.

A unit can also be given another place, so two units side by side answer
two skies. On the [settings page](settings_page.md#the-lamp-page): a city from its list. Or over the serial port: `p Beijing`, `p Portland, US`, or
`p 39.9042 116.4074 Beijing`, and `p auto` to go back to the network. The
place is stored on the unit and survives a reflash. It only changes the
sky; on and off still go by the clock of where the unit stands. Read the
limits first, they are at the top of [sky_place.md](sky_place.md#limits-read-these-first):
a typo can land in a real place, and setting a place restarts the unit.

The hosts, paths, fields asked for and NTP servers are all in the "Sky
sources" block of [main/config.h](main/config.h).

And when it doesn't know? It behaves exactly as it does today. No WiFi,
no data: neutral, both modes identical, the surprise button still works.
Weather fetch failed: the last values are kept for a few hours, then the
piece slowly returns to neutral. Nothing about the sky is ever written
to flash (see the flash rule), so a cold offline boot is simply the
piece you already have. The one exception is a place set with `p`: it is
stored on the unit, written before the video starts.

Status: live on the wall since 14 Sept 2026, in tuning. `SKY_INFLUENCE`
in config.h sets how much the sky may push (1.0 while tuning, 0.3 is
the intended "you'd notice side by side" level). To see it work with a
serial console, follow the step-by-step script in
[tests/README.md](tests/README.md#manual-test-script-for-the-wall-build-main).

## Two hard-won facts about WiFi and video on one Pico

If you build something like this, these two cost us the most time. Both
are handled in the code, and both are worth knowing before you change it.

**1. Flash writes and video do not mix.** Writing the Pico's flash while
the DVI output runs freezes the whole board, even with the video core
stopped first (`tests/eeprom_dvi_spike`, `tests/core1reset_flash_spike`).
So the WiFi portal, and every EEPROM write, runs strictly before
`display.begin()`, and "reconfigure later" is a flag in a watchdog
scratch register plus a reboot, never a live write.

**2. WiFi traffic and video do not mix either.** With DVI live, any
network traffic degrades the station link within minutes (the board
stays "connected" but can't be reached) and, worse, within hours the
video core stops producing frames: the wall goes black and the board
needs a power cycle. Ruled out by experiment: the 252 MHz clock (perfect
without video), power saving, the render code. Left standing: DVI's DMA
and PIO activity against the WiFi chip's SPI DMA. With the radio switched
off after the boot fetch the board ran 16.5 hours without a single
dropped frame; with traffic it died four times in two days.

So the piece does all its networking in the few seconds before the video
starts, and refreshes the sky with a **sigh**: every three hours the
light breathes out, the board reboots with your dials and mode preserved
in watchdog scratch registers, joins WiFi, fetches, and breathes back in.
About ten seconds of dark, three times a day. Sun position and season
stay live from the clock in between; only the weather ages, and it is
kept for six hours before fading toward neutral.

The reboot also resets the video output, so a monitor that lost sync
during the dark gap re-syncs by itself (tested).

How this was found: `tests/sky_spike` with a `SPIKE_MODE` switch (no
video / no video at 252 MHz / video live), a Mac-side log pinging the
router and the weather API in parallel, a hardware watchdog with a
"last stage" recorder in a scratch register, an overnight bisect with the
radio off, and [flash.sh](flash.sh) for reliable flashing on macOS. The
live-traffic code path (keepalive, hourly fetch, reconnects) is still in
`sky.cpp` behind `SKY_LIVE_NET`, off.

## Code layout (main/)

```
main.ino        thin orchestrator: schedule (rest?) → wifi.boot() → clock → schedule (run?) → projector::boot() → display → inputs → engine → swap
config.h        every pin, limit, tuning constant, WiFi name/timeouts, IR sequence
engine.*        KomorebiEngine: dapples, palette, fades, announcements
render.*        fx:: sprite/vignette tables, additive scaled blit
controls.*      RotaryEncoder (ISR quadrature) + ClickButton grammar (click, hold)
params.h        the three user values + capped adjustment
wifi_portal.*   the start's WiFi: join it, or the hotspot with the settings page (captive portal)
portal_core.*   the hotspot's rules without hardware: what a start does, the check of a save, the JSON (host-tested)
page_data.h     the settings page as bytes, written by settings_page/build.py
settings.*      times, weekends and time zone saved on the unit, config.h when nothing is saved
settings_core.* their checks and the record (host-tested)
storage.h       where each record sits in the last flash sector, the one EEPROM size
projector.*     IR keys that switch the projector on (and to HDMI) and off
schedule.*      evening schedule: clock in the always-on timer, window, Running / Resting, serial keys r / x / s / ? / p
schedule_core.* the time zone rule, the window, what a start does (host-tested)
place.*         which sky the unit shows: a city from the settings page or p <city> over serial, the lookup, the place stored on the unit
sky_core.*      pure sky maths: JSON scan, sun position, model, decay (host-tested)
sky.*           SkyClient: fetches, clock, keepalive, reconnects, staleness
```

## Repo layout

```
main/            current installation sketch (build this)
tests/           proven experiments, the frozen variants A and C, setup notes, troubleshooting, fallback plans
projector_ir/    terminal tool: record a projector's remote, build and flash komorebi with it
flash.sh         compile and flash main/ or any sketch in tests/ (macOS, arduino-cli)
release.sh       test the firmware and build the release files, one .uf2 per projector (macOS, arduino-cli)
settings_page/   sources of the lamp's settings page: build.py writes main/page_data.h, mock.py is a pretend lamp
settings_page.md the settings page: guide with pictures, the rules, what is tested and what is still to test
evening_schedule.md  spec: light and projector on and off by the clock
sky_place.md     spec: which sky a unit shows, set per unit over serial
assets/          diagrams (SVG sources + rendered PNGs)
```

Variant history and comparisons: see commit log. Variants A
([tests/komorebi](tests/komorebi/komorebi.ino)) and C
([tests/komorebi_noise](tests/komorebi_noise/komorebi_noise.ino)) are
kept diffable against `main/` on purpose.

---

## LICENSE

[MIT](LICENSE)
