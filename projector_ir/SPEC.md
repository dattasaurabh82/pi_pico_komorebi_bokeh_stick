# projector_ir: spec

A terminal tool that teaches the Pico a projector's remote. It records what a person does with the real remote after power-on, lets them tidy the timing, replays it until it reliably lands on HDMI, then writes the result into a build of [main/](../main/) and flashes it.

> [!Important]
> Decided on `2026-11-28`: a terminal UI (Textual) started with `uv run`, not a bundled app. The tool checks its dependencies first and guides people to install what is missing. It builds with the Arduino libraries already installed, no version pinning. Every projector gets a profile. The folder is `projector_ir/`.
>
> **Every projector gets Power after a power loss.** A profile is either **Power only** (the projector finds HDMI by itself) or **Power and input** (Power, then keys that pick HDMI). `main/` already works this way since `2026-11-28`.

---

## Contents

- [Why](#why)
- [What differs from projector to projector](#what-differs-from-projector-to-projector)
- [Flow](#flow)
- [Folder](#folder)
- [Starting the tool](#starting-the-tool)
- [Screens](#screens)
- [Profiles](#profiles)
- [The learning program on the Pico](#the-learning-program-on-the-pico)
- [The block in config.h](#the-block-in-configh)
- [Changes to main/](#changes-to-main)
- [Building and flashing](#building-and-flashing)
- [Screen rules](#screen-rules)
- [Out of scope](#out-of-scope)
- [Build order](#build-order)
- [Open points](#open-points)

---

## Why

Today the IR setup is half tests, half hand work: [tests/ir_capture](../tests/ir_capture/ir_capture.ino) reads codes, [tests/ir_send](../tests/ir_send/ir_send.ino) replays them, and the sequence and its waits were typed into [main/config.h](../main/config.h) by hand.

That worked for one projector. Someone with a different projector and a different remote has no way through it without reading the code.

The tool turns this into one guided path. People do the job once by hand, the Pico watches, and people keep the final say over every key and every wait. Doing it this way also shows them how their projector behaves.

---

## What differs from projector to projector

1. **The remote**: protocol (ours is NEC; Sony, RC5, Samsung and others exist; some remotes match none), address, key codes.
2. **The power key**: one toggle code (ours) or separate On and Off codes. **Switching off** may need a second press: the Kleinanzeigen YG300 asks to confirm, the AliExpress one switches off at once.
3. **Boot time**: how long until it takes keys after Power. Ours took Source 7 s after Power.
4. **Finding HDMI**: some projectors find the HDMI signal by themselves after Power (our Kleinanzeigen YG300), others start on their first input (our AliExpress YG300s).
5. **The input menu**: opens on the first input or the current one, wraps or not, needs OK or switches after a pause, or the remote has a direct HDMI key.
6. **Repeats**: some projectors ignore a single frame and need a key held.

The recording catches all of these at once, because it records what a person had to do on this projector.

> [!Warning]
> **Not for projectors that switch themselves on after a power loss.** Every profile sends Power, and Power would switch those off. The tool asks before recording, and the README says so plainly.

---

## Flow

```mermaid
flowchart LR
  A["Checks"] --> B["Profiles"]
  B -->|"new"| C["Record"]
  C --> D["Edit"]
  D --> E["Replay"]
  E -->|"not on HDMI"| D
  E -->|"on HDMI"| F["Save profile"]
  B -->|"pick one"| G["Build and flash"]
  F --> G
```

**A projector that finds HDMI by itself needs no recording**: in the [Profiles](#profiles-home) screen it gets a Power-only profile, with a Power key learned once or taken from a saved profile, and then goes to Replay.

---

## Folder

```text
projector_ir/
  README.md        for people: install, the steps, known projectors (written last)
  SPEC.md          this file
  main.py          starts the tool
  pyproject.toml   uv project (uv init --bare, packages added with uv add)
  uv.lock          exact package versions, made by uv
  checks.py        dependency checks and install actions
  link.py          serial link to the learning program (find, open, hello, LearningLink)
  recording.py     turns received frames into rows: names, held keys, noise
  sequence.py      Power and input steps with waits, from a recording, changed on Edit
  profiles.py      reads and writes the profile files (profiles/)
  config_block.py  reads and writes the block in config.h
  build.py         arduino-cli build in a temporary copy, BOOTSEL reset, copy to the drive
  screens/         one file per screen (checks_screen.py, profiles_screen.py with Save, record_screen.py, edit_screen.py, replay_screen.py, build_screen.py)
  ir_learning/     the learning program for the Pico (ir_learning.ino)
  profiles/        one JSON file per projector
  builds/          built .uf2 files, gitignored
```

The Python packages are **Textual** (screens, built on Rich) and **pyserial** (serial port). Nothing else.

---

## Starting the tool

```bash
cd projector_ir
uv run main.py
```

Arguments:

- `--check`: run the [dependency checks](#checks), print one line per check, exit. No screens. Exit code `0` when everything needed is green, `1` otherwise.
- `--port <serial port>`: use this port instead of finding the Pico by its USB ID. For two Picos on one computer.

All combinations:

```bash
uv run main.py                       # screens, Pico found by USB ID
uv run main.py --port /dev/cu.usbmodem1131101
uv run main.py --check               # checks only, Pico found by USB ID
uv run main.py --check --port COM5   # checks only, on this port
```

---

## Screens

### Checks

Always the first screen. Each check is one line with a dot (see [Screen rules](#screen-rules)). The other screens open only when every check marked **needed** is green.

**Layer 0: guide only, never installed by the tool.**

1. **Terminal and uv**: if the tool runs, these are there. The README has the install line for uv per OS.
2. **Install route for arduino-cli** (info, not needed): only shown while arduino-cli is missing. brew on macOS, Arduino's install script on Linux, Arduino's `.msi` installer on Windows. If brew is missing, we do not install brew.

**Layer 1: checked, installed after a yes.**

1. **Arduino command line (arduino-cli)**, needed. Found on `PATH` with `arduino-cli version`.
   - Missing on macOS, brew present: offer `brew install arduino-cli`.
   - Missing on Linux, curl present: offer Arduino's install script with `BINDIR=~/.local/bin` (by default the script installs into a `bin` folder inside the current folder). Found there but not on `PATH`: yellow, the tool uses it from there.
   - Missing on Windows: point to Arduino's install page for the 64 bit `.msi` installer, nothing else. A winget package (`ArduinoSA.CLI`) exists, but it is made by a third party and Arduino does not maintain or list it (checked on `2026-11-29`), so we do not offer it.
   - Otherwise: show the link to Arduino's install page, nothing else.
2. **Pico board support (rp2040:rp2040)**, needed. Read from `arduino-cli core list`. Missing: offer to install it, passing the board manager URL on the command only, so the person's arduino-cli settings stay untouched:

   ```bash
   arduino-cli core update-index --additional-urls https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
   arduino-cli core install rp2040:rp2040 --additional-urls https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json
   ```

3. **PicoDVI library (PicoDVI - Adafruit Fork)** and **IR library (IRremote)**, needed. Read from `arduino-cli lib list`. Missing: offer `arduino-cli lib install`, which also pulls their dependencies.

No pinning: whatever is installed is used, a missing one is installed at its latest version. arduino-cli and the Arduino IDE share the same folders by default, so anything installed through the IDE counts. Each line shows the version found. A dim note shows the version we tested with only when the installed one differs (arduino-cli `1.6.0`, core `6.4.0`, PicoDVI `1.3.2`, IRremote `4.7.1`).

**Layer 2: checked and explained, never fixed by the tool.**

1. **Pico connected**, needed. A serial port with the Raspberry Pi USB ID `0x2E8A`, or the `--port` given.
2. **Port free**, needed. Opening fails: "another program holds the port, close the Arduino IDE serial monitor".
3. **Serial permission (Linux only)**, needed. Not in the port's group: show `sudo usermod -aG dialout $USER`, then log out and in.
4. **Program on the Pico** (info). Answers `hello` as the learning program: green. Anything else (for example komorebi): grey "not the learning program", and the [Learning program](#learning-program) screen offers to flash it. Komorebi does not read serial input, so a `hello` does it no harm; after 2 s without an answer the line goes grey.

The checks run side by side, each line shows "checking" until its answer is in. The port is opened at 115200 only, never at 1200 baud, which would reboot the Pico into BOOTSEL.

The `main/config.h` check is not on this screen: it is only needed for building, so it runs first on [Build and flash](#build-and-flash).

Keys: `r` checks again, `i` installs the selected missing item (after a yes), `enter` continues.

### Profiles (home)

A list of the profiles in [profiles/](profiles/), one line each: name, kind (Power only, or Power and input), number of input keys, and how its last Replay runs went.

Keys:

- `n`: new profile by recording (goes to [Record](#record)), for a projector that does not find HDMI by itself.
- `o`: new Power-only profile, for a projector that finds HDMI by itself. Picks the Power key of a saved profile (both our YG300 remotes send `0xA8`), with a wait of 3 s, then goes to [Edit](#edit) and [Replay](#replay), because the Power wait needs testing too. A Power key no profile has yet: `n`, and record only Power.
- `e`: edit the selected profile (goes to [Edit](#edit)).
- `enter`: replay the selected profile (goes to [Replay](#replay)). `enter` is what people press on a selected row.
- `b`: build and flash `main/` with the selected profile (goes to [Build and flash](#build-and-flash)).
- `escape`: back to Checks.

Under the list: the selected profile's keys with their times after power-on, the last run on HDMI and the notes. A file that cannot be read shows as a red row with the reason. Coming back to this screen reads the files again, and a profile just saved is selected. Nothing holds the Pico's port on this screen (or on Checks): showing it closes any connection still open, and the screens Save passes through on its way back stay offline.

### Learning program

`l` on Profiles opens [Build and flash](#build-and-flash) for the [learning program](#the-learning-program-on-the-pico): it builds [ir_learning/](ir_learning/) (in a temporary copy, as `builds/learning_program.uf2`) and flashes it the [usual way](#building-and-flashing). Record and Replay point there when the learning program does not answer. Afterwards the check turns green.

The wiring it expects: IR receiver output on GP22 (pin 29), receiver VCC on 3V3 OUT (pin 36); IR LED anode on GP21 (pin 27), cathode on GND; the DVI Sock as for komorebi.

### Record

1. The screen says: "Switch the projector off at the wall. Press 'space' at the moment you switch it back on, then use the remote as you normally would: Power first, then the keys that pick HDMI. Press 'space' again when the projector shows the test picture "HDMI OK"."
2. `space` sets the start time (projector power-on).
3. Every key from the receiver appears live as a row: time since start, readable key name, protocol, address, command.
4. `space` again stops and opens [Edit](#edit). One key for start and stop: people reach for the same key to stop.

How rows are formed:

- **Power and input**: the first key the person names Power (or marks as the Power key in Edit) is the power part, with its wait counted from power-on. Every key after it is the input part.
- **Names**: a code that matches a key already in this profile, or in any saved profile with the same protocol and address, gets that key's name. New codes get "key 1", "key 2" and so on.
- **Held keys**: repeat frames never become rows. A normal press already sends one repeat frame (seen with the YG300 remote), so a key only counts as held from 3 repeat frames (about 0.3 s) on. Below that the row gets `repeats: 0`. A held key shows "held 0.9 s", and Edit lets people keep or drop the hold.
- **Unknown remotes**: a frame no protocol matches is kept with its raw timings, protocol `RAW`.
- **Noise**: raw frames shorter than 8 values never become rows. They are counted on one line ("IR noise ignored: 63"). A phone's front camera with face unlock flashes infrared and gave about 70 such frames in a few seconds in the bridge test, so showing them as rows would bury the real keys.

Times are taken on the computer when the frame arrives, so the start (`space`) and the keys share one clock.

### Edit

The sequence as a timeline in two groups, **Power** (one row) and **Input** (any number of rows, or none), one row per key: name, code, wait before it (Power's wait counts from power-on, the first input key's from Power, every other from the key before, like in `config.h`), total time.

Keys:

- `up` / `down`: select a row.
- `w`: make the selected key the Power key. The rows before it are dropped after a yes.
- `+` / `-`: the wait of the selected row, 0.5 s steps.
- `>` / `<`: the same, 0.1 s steps.
- `d`: delete the row (a wrong press, a stray key). The other rows keep their time after power-on.
- `r`: rename the key. The name goes into the profile and the log lines.
- `t` (Power row only): mark Power as a toggle (one code for on and off). Shown with a note on the Replay screen.
- `h` (held rows only): send the hold too, or send one short press.
- `f` (Power row only): switching off needs Power twice (the projector asks to confirm), or once. Shown under the Power row as "To switch off: ...". Does not touch the Replay tally.
- `x`: send the selected key now, to see what it does.
- `enter`: go to [Replay](#replay). Only when there is a Power key and every key can be sent.

The first recorded key is taken to be Power (the Record screen asks for Power first): it is named Power and marked as a toggle, with a yellow note until the person renames it or picks another Power key with `w`. A rename applies to the key everywhere it appears. `x` needs the learning program; when the port is busy, the screen says sending is off.

Warnings, each on the row it concerns:

- **Yellow "short wait"**: under 1.0 s. Projector menus often miss keys that come too fast.
- **Yellow "long wait, needed?"**: over 15 s. Usually a pause while the person looked, not something the projector needs.
- **Red "cannot be sent"**: a raw frame longer than the [raw limit](#the-learning-program-on-the-pico).

The waits a person recorded are their human reaction times, so they are on the slow, safe side. The tool never shortens them by itself.

### Replay

1. "Switch the projector off at the wall. Press `space` at the moment you switch it on."
2. The tool sends each row through the Pico at its time, and shows each one as it goes out.
3. When the last key is sent: "Does the projector show the test picture "HDMI OK"? 'y' / 'n'".
4. Each answer is tallied: "Since the last change: worked in 2 of 3 Replay runs". There is no required number of runs: people decide when it is reliable enough. After a `n` the screen suggests adjusting the waits in [Edit](#edit).
5. `escape` during a run stops it (not counted) and goes back to Edit. `enter` goes on to Save at any time.
7. Before a run, `up` / `down` and `x` send single keys, to check each one alone.
8. Before a run, `f` switches the projector off the way komorebi will at its off time: Power once, or twice 1.5 s apart. Use it while the projector is on.

Only one screen holds the Pico's port at a time: Edit lets go of it before Replay opens, and takes it back on return. A screen left while it was still connecting closes that connection again.

Any change on Edit that changes what gets sent (a wait, a delete, a new Power key, the hold) starts the tally again. A rename or the toggle mark does not.

> [!Note]
> **The test picture is the proof.** Version 2 of the learning program shows a still picture on HDMI ("HDMI OK", a frame around the edges, four colour bars). So "on HDMI" means the projector really shows the Pico's picture, not just an empty HDMI input with "No Signal".

With a key marked as a toggle, the screen reminds: "Power is a toggle. If the projector was already on, this run switches it off."

The tool keeps the time, not the Pico: it sends each key over serial at the right moment. USB adds a few milliseconds, which does not matter against waits of seconds.

> [!Note]
> **On the wall, waits are minimums.** `main/` sends the input keys from `loop()`, which only starts after WiFi and the sky fetch. In the test on `2026-11-29` Power went out at 3.1 s and Source at 16.1 s, not at 11 s. Replay sends each key at exactly its wait, so a sequence that passes Replay also passes on the wall.

> [!Note]
> **On the wall the input keys come later than in Replay, never earlier.** `main/` sends them from `loop()`, which only starts after WiFi and the sky fetch. On `2026-11-29` Source went out 13 s after Power, not 8 s, and the projector still landed on HDMI. A wait is a minimum: a sequence that passes in Replay also passes on the wall.

### Save

Replay's `enter` opens it. Asks three things, then writes the profile file and goes back to Profiles:

1. **Profile name**, lower case with hyphens (for example `yg300-aliexpress`). It also names the built file. A name another profile has is refused; when editing a profile, keeping its name overwrites it, a new name renames the file.
2. **Projector name** as people would say it (for example "YG300 mini projector (AliExpress)"). Shown in the known-projector list in the README.
3. **Notes**, optional.

The kind (Power only, or Power and input) follows from the Input group: empty means Power only. Saving from Replay also stores the tally.

### Build and flash

1. Checks `main/config.h`: found, with both [markers](#the-block-in-configh) present. Markers missing: red, with the line numbers where they should go, and nothing is built.
2. Copies `main/` to a temporary folder.
3. Writes the [block](#the-block-in-configh) for the selected profile into the copy's `config.h`.
4. Builds with arduino-cli and keeps the result as `builds/komorebi_<profile>.uf2`.
5. Offers to flash it to the connected Pico, the [usual way](#building-and-flashing).

The repo's own `main/config.h` stays untouched by a build. A separate key, `w`, writes the profile's block into the repo's `main/config.h` as the default, after showing the change and asking.

**Why a temporary copy**: one repo serves several units with different projectors. Building for unit B must not leave unit B's settings in the repo for whoever builds next.

---

## Profiles

One JSON file per projector in [profiles/](profiles/). The data shape:

```json
{
  "name": "yg300-aliexpress",
  "projector": "YG300 mini projector (AliExpress)",
  "keys": {
    "Power": {
      "protocol": "NEC",
      "address": "0x00",
      "command": "0xA8",
      "repeats": 0,
      "toggle": true
    },
    "Source": {
      "protocol": "NEC",
      "address": "0x00",
      "command": "0x97",
      "repeats": 0
    },
    "Up": {
      "protocol": "NEC",
      "address": "0x00",
      "command": "0x95",
      "repeats": 0
    },
    "OK": {
      "protocol": "NEC",
      "address": "0x00",
      "command": "0x9E",
      "repeats": 0
    }
  },
  "power": { "key": "Power", "wait_ms": 3000 },
  "input": [
    { "key": "Source", "wait_ms": 8000 },
    { "key": "Up", "wait_ms": 1500 },
    { "key": "OK", "wait_ms": 1500 }
  ],
  "power_off": { "presses": 1, "gap_ms": 1500 },
  "replay": {
    "runs": 3,
    "on_hdmi": 3,
    "last_on_hdmi": "2026-11-29"
  },
  "notes": "Starts on the first input after power loss. The source list wraps, so Up lands on HDMI."
}
```

- **`address` and `command`** are hex strings, so people can compare them with what the receiver showed.
- **`power`** is always there: the key and its wait from power-on.
- **`input`** is the list of keys that pick HDMI. An empty list `[]` means Power only.
- **`power_off`**: how to switch the projector off, for the [evening schedule](../evening_schedule.md). `presses` is 1, or 2 for a projector that asks to confirm; `gap_ms` is the time between the two. Missing in an older file: one press.
- **A raw key** has `"protocol": "RAW"`, `"khz": 38` and `"raw"`: the mark and space lengths in microseconds, starting with a mark.
- **`keys`** lists the keys the profile uses. A new recording names every code that any saved profile knows (Power comes out as Power, not "key 1").
- **`repeats`** on a power or input entry: the hold, when one is kept.

The first two profiles come from what we already know:

1. `yg300-aliexpress`: Power and input as above, verified on `2026-11-28` (real power-on, picture on HDMI).
2. `yg300-kleinanzeigen`: Power only, same Power code `0xA8`. Verified with the new `main/` on the night of `2026-11-28` (Power, then the projector found HDMI by itself).

---

## The learning program on the Pico

[ir_learning/ir_learning.ino](ir_learning/ir_learning.ino) (called "bridge" until `2026-11-29`) merges what `ir_capture` and `ir_send` do, and (version 2) draws a still test picture on HDMI once at start; core 1 keeps sending it, core 0 only does IR and serial. No WiFi. IR receiver on GP22, IR LED on GP21 at 12 mA drive, IRremote with the LED feedback off (the Pico 2 W's LED sits on the WiFi chip).

> [!Note]
> Tested on `2026-11-28` with the AliExpress YG300 and its remote: every key received with the right code, a held key as repeats, Power, Source, Up, OK sent by protocol switched the projector on and to HDMI, Power sent as raw timings switched it on, garbage and an unsupported protocol answered with `error`. One fix open: see [Open points](#open-points).

It talks JSON, one message per line, at 115200 baud. Raw frames are limited to 200 mark and space values (the raw limit).

From the Pico to the tool:

```json
{ "t": "hello", "program": "projector_ir learning program", "version": 3, "receiver_pin": 22, "led_pin": 21, "picture": true }
{ "t": "rx", "protocol": "NEC", "address": "0x00", "command": "0xA8", "repeat": false }
{ "t": "rx", "protocol": "RAW", "seen_as": "UNKNOWN", "khz": 38, "raw": [9000, 4500, 560, 560] }
{ "t": "sent", "id": 7, "took_us": 67800 }
{ "t": "error", "msg": "unknown protocol SONYX" }
```

From the tool to the Pico:

```json
{ "c": "hello" }
{ "c": "send", "id": 7, "protocol": "NEC", "address": "0x00", "command": "0xA8", "repeats": 0 }
{ "c": "send_raw", "id": 8, "khz": 38, "raw": [9000, 4500, 560, 560] }
```

- **`hello`**: the tool sends it after opening the port. No answer within 2 s means another program runs.
- **`send`**: sent with IRremote's generic `IrSender.write()`, so every protocol IRremote can decode it can also send.
- **`send_raw`**: sent with `IrSender.sendRaw()`.
- **`seen_as`**: what IRremote made of a raw frame (`UNKNOWN`, `PULSE_DISTANCE`, `PULSE_WIDTH`). Those three are sent back as raw, since they cannot be rebuilt from address and command.
- **The receiver is paused while sending**, so the Pico does not hear its own LED.

---

## The block in config.h

The tool owns only the lines between two markers in [main/config.h](../main/config.h). Everything else in the file, including the comments that explain the projector feature, stays as people wrote it.

```cpp
// >>> projector_ir: written by projector_ir/main.py, profile "yg300-aliexpress".
// Edit with the tool, not by hand: the tool rewrites everything up to the end marker.
constexpr ProjectorKey IR_KEY_POWER  = {"Power",  "NEC", 0x00, 0xA8, nullptr, 0};
constexpr ProjectorKey IR_KEY_SOURCE = {"Source", "NEC", 0x00, 0x97, nullptr, 0};
constexpr ProjectorKey IR_KEY_UP     = {"Up",     "NEC", 0x00, 0x95, nullptr, 0};
constexpr ProjectorKey IR_KEY_OK     = {"OK",     "NEC", 0x00, 0x9E, nullptr, 0};

constexpr ProjectorStep PROJECTOR_POWER = {&IR_KEY_POWER, 3000, 0};
constexpr uint8_t       PROJECTOR_OFF_PRESSES = 1;   // Power presses to switch off
constexpr uint32_t      PROJECTOR_OFF_GAP_MS  = 1500;

constexpr bool          PROJECTOR_SELECT_INPUT = true;
constexpr ProjectorStep PROJECTOR_INPUT_SEQUENCE[] = {
  {&IR_KEY_SOURCE, 8000, 0},
  {&IR_KEY_UP,     1500, 0},
  {&IR_KEY_OK,     1500, 0},
};
// <<< projector_ir
```

- **Only keys the profile uses** are written.
- **The repeats** of a held key are the third value of a step.
- **A raw key** gets its own array above it (`constexpr uint16_t IR_RAW_<NAME>[] = {...};`) and points to it.
- **A Power-only profile** writes `PROJECTOR_SELECT_INPUT = false` and one placeholder input row, because C++ has no empty arrays. The firmware never sends it.
- **The protocol is a name** (`"NEC"`), resolved in [main/projector.cpp](../main/projector.cpp), so `config.h` does not need to include IRremote.

---

## Changes to main/

> [!Note]
> **Done on `2026-11-28`**: the split into `PROJECTOR_POWER`, `PROJECTOR_SELECT_INPUT` and `PROJECTOR_INPUT_SEQUENCE` (NEC keys only for now). `PROJECTOR_IR_ENABLED` is gone. Compiled both ways. Power only verified on the Kleinanzeigen YG300 (night of `2026-11-28`); Power and input verified on the AliExpress one (`2026-11-29`).

Done in [build step 7](#build-order), `2026-11-29`:

1. **`config.h`**: `ProjectorKey` (name, protocol, address, command, raw pointer, raw length) and `ProjectorStep` (key pointer, wait, repeats), defined above the markers with the comments that explain them. `IR_NEC_ADDRESS` and the unused key constants are gone (the YG300 codes stay in `tests/README.md`). The markers go around the block, which holds only what the tool writes.
2. **`projector.cpp`**: sends by protocol with `IrSender.write()` (for NEC that is the same `sendNEC()` as before), raw keys with `IrSender.sendRaw()` at 38 kHz, with the repeats asked for. The log line names the protocol, and says so when IRremote cannot send one.
3. **Unchanged**: the cold-boot rule (keys only after a real power-on), Power in `setup()` before WiFi, the input keys from `loop()`, the IR LED wiring.

Added `2026-11-29`, for the [evening schedule](../evening_schedule.md): `PROJECTOR_OFF_PRESSES` and `PROJECTOR_OFF_GAP_MS` in the block, and `projector::switchOff()`, which sends Power that many times from `loop()` without blocking. Compiled with both YG300 profiles. Called at the off time since schedule build step 4.

---

## Building and flashing

The same approach as [tests/flash.sh](../tests/flash.sh), in Python so it runs on every OS:

1. **Build**: `arduino-cli compile --fqbn rp2040:rp2040:rpipico2w --export-binaries`. On macOS with `TMPDIR=/tmp` in the environment (the ctags bug noted in the [README](../README.md#build-and-flash)).
2. **Into BOOTSEL**: open the Pico's serial port at 1200 baud and close it. The Pico core takes that as "reboot into BOOTSEL".
3. **Wait for the drive**: up to 20 s for a drive whose root holds `INFO_UF2.TXT` mentioning RP2350. Looked for under `/Volumes` (macOS), drive letters (Windows) and `/media/$USER`, `/run/media/$USER` (Linux).
4. **Copy** the `.uf2` onto the drive. The Pico restarts by itself.
5. **No drive after 20 s**: "Hold BOOTSEL while plugging the Pico in", then the tool keeps waiting for the drive.

The restart after flashing is not a power-on, so a freshly flashed `main/` sends no IR until the next real power-on. The tool says so after flashing.

---

## Screen rules

From our conventions for terminal tools:

- **One fact per line, each with its own dot**: green right, yellow look, red broken, grey not present.
- **State words coloured by meaning**: "verified", "missing", "in use", "not the learning program".
- **Readable names**: "Arduino command line (arduino-cli)", "IR library (IRremote)", not package names alone.
- **Values come from the system**: versions, ports and drives are read, never written into the tool.
- **Footer**: one key per line, as "key: what it does".
- **Keys while working**: during a build, a flash or an install every key does nothing, `q` and `ctrl+q` included, and presses are dropped, not saved up. The footer then says "Working, keys wait until it is done." in yellow and shows the keys greyed out; they turn white again when the work is done. A flash stopped halfway would leave the Pico waiting in BOOTSEL.
- **Keys in screen text** are in single quotes ("Press 's' when the picture is on HDMI"). The footer lists them without quotes.
- **Nothing for developers on screen**: no protocol dumps. The one exception is the Build and flash screen, which shows arduino-cli's output in a scroll box, because that is what explains a failed build.
- **No cost when not running**, and little CPU while running: the serial link is read on events, not polled in a tight loop.
- **Mock first**: each screen gets a finished mock at real density and one round of corrections before it is built.

---

## Out of scope

- Projectors that switch themselves on after a power loss (see the warning under [What differs](#what-differs-from-projector-to-projector)).
- A bundled app or installers per OS.
- Installing package managers (brew, winget) or uv.
- Pinning Arduino core or library versions.
- Knowing whether the projector is actually on. HDMI's hot-plug line (pin 19) is not connected on the Pico DVI Sock (checked in its KiCad files on `2026-11-28`).
- Learning keys on a running installation: `main/` does not use the receiver.
- WiFi setup.

---

## Build order

Each step is built, tested on the Pico, and this spec updated before the next.

1. ✅ **Learning program**: [ir_learning/](ir_learning/) with the JSON messages, tested with a plain serial monitor against the YG300 remote on `2026-11-28`. The 50 ms wait after sending is still open.
2. ✅ **Checks**: the screen and `--check`, committed `2026-11-29`. The plan:
   1. ✅ **Bridge fix first**: the 50 ms wait after sending (compiled, flash and test pending).
   2. ✅ **Verify**: brew and Arduino's Linux install script confirmed on Arduino's install page; winget dropped (third party).
   3. ✅ **Mock**: four states rendered with Rich, then built as the real screen instead of a throwaway mock (`2026-11-29`).
   4. ✅ **Project setup**: `uv init --bare`, `uv add textual pyserial` (Textual 8.2.8, pyserial 3.5).
   5. ✅ **Build**: `main.py`, `checks.py`, `link.py`, `screens/checks_screen.py`.
   6. **Test on the Mac** (done headless: all green, arduino-cli missing, port busy, `--check` exit codes `0` and `1`; still to do by hand): all green with the learning program; Pico unplugged (red); komorebi on the Pico (grey); serial monitor open (in use); `--check` and its exit codes. The install routes cannot be tested here, since everything is installed.
   7. **Test the install routes**: the Windows `.msi` guidance in the Windows VM (UTM), the install script on a Linux machine or VM.
   8. **Spec and RESUME** updated, then commit.
3. ✅ **Serial link and Record**: built and tested by hand with the remote and the projector `2026-11-29` (`link.py` LearningLink, `recording.py`, `screens/record_screen.py`). Tested without the remote: connects to the learning program, space starts, rows and repeats and noise counted from fed messages, s stops, escape goes back and Checks runs again. Until Profiles exists (step 6), `enter` on Checks goes straight to Record.
4. ✅ **Edit**: built and checked by hand `2026-11-29` (`sequence.py`, `screens/edit_screen.py`). Record's `s` opens it. Tested without the Pico: waits, rename (also refused when the name is taken), delete keeps the other times, make Power with the confirm, hold on and off, escape back.
5. ✅ **Replay**: built and checked by hand `2026-11-29` (`screens/replay_screen.py`, tally in `sequence.py`). Edit's `enter` opens it and hands the port over. After his first check: one key (`space`) starts and stops a recording, the five-run rule is gone (just a tally), `x` on Replay, and the learning program version 2 shows the test picture. Checks says yellow "older version" for version 1. Receiving IR while the test picture runs works too (checked by hand).
6. ✅ **Profiles**: built and checked by hand `2026-11-29` (`profiles.py`, `screens/profiles_screen.py` with Profiles and Save, the first two profiles in `profiles/`). Checks' `enter` now goes to Profiles. Tested with a stand-in for the Pico: both files load and save back unchanged, a Power-only profile goes Edit, Replay, Save and is selected afterwards, a bad name is refused, a saved profile opens in Edit. `b` waits for build step 8.
7. ✅ **Changes to main/**: protocol-generic sending and the markers, built `2026-11-29`, compiles with input on and off, real power-on on the AliExpress YG300 sent Power at 3.1 s, then Source, Up, OK and landed on HDMI.
8. ✅ **Build and flash**: built and checked by hand `2026-11-29` (`config_block.py`, `build.py`, `screens/build_screen.py`; `b` and `l` on Profiles). The block written for `yg300-aliexpress` is identical to the one in `main/config.h`. Built komorebi with the Kleinanzeigen profile and with a test profile holding a SAMSUNG Power key and a raw key held three frames (both compile; `main/config.h` untouched). Flashed the learning program from the tool onto the Pico (1200 baud, drive found, version 3 answered). `w` shows the change as a diff before writing. The learning program folder is now `ir_learning/` (was `bridge/`); it says "projector_ir learning program", the tool also accepts the old name. Checked by hand: komorebi flashed from the tool, real power-on landed on HDMI, learning program flashed back with `l`.
9. ✅ **Docs**: [README.md](README.md) with screenshots of every screen in [assets/](assets/), written `2026-11-29`. The main [README](../README.md#other-projectors-and-remotes-projector_ir) links it and says to clone the whole repo; [tests/README.md](../tests/README.md#spikes-in-this-folder) points from `ir_capture` and `ir_send` to this tool.

---

## Open points

- [x] Learning program: wait 50 ms after each send before the receiver comes back on. Today it reports one tiny frame (`"raw":[150]`) right after every send, the receiver settling after our own LED (the LED and the receiver sit side by side).
- [ ] Tab completion for bash and zsh: worth it for two arguments started through `uv run`?
- [x] Building into a temporary copy, with `w` to write the repo default (built `2026-11-29`).
- [ ] Raw keys assume a 38 kHz carrier, since the receiver cannot measure it. Fine until a remote proves otherwise.
- [ ] Finding the drive on Windows and Linux: test on both.
- [ ] Textual in the Windows terminal: test colours and keys.
- [x] Power-only build verified on the Kleinanzeigen YG300 (night of `2026-11-28`).
- [x] Power and input build (new `main/`) verified on the AliExpress YG300 with a real power-on (`2026-11-29`).
