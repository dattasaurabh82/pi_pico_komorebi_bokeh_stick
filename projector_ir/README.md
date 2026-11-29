# projector_ir

> [!NOTE]
> **Status**: working. All screens are built: Checks, Profiles, Record, Edit, Replay, Save, Build and flash.
>
> **Verified**: `2026-11-29` on macOS with the two YG300 projectors. Recorded the remote, replayed until the test picture showed, saved profiles, built komorebi with a profile, flashed it from the tool, and a real power-on landed on HDMI.
>
> **Open**: Windows and Linux are not tested yet (install routes, finding the Pico's drive, the terminal). No tab completion.
>
> **Next**: a run on Windows and on Linux.

---

<br><br>

A terminal tool that teaches the Pico a projector's remote. You do the job once by hand while the Pico watches: switch the projector on and press the remote's keys until the picture is on HDMI. Then you tidy the timing, let the Pico replay it until it works without you, and build komorebi with it.

![The Profiles screen: the projectors the tool knows](assets/profiles.png)

## Contents

- [At a glance](#at-a-glance)
- [Before you start](#before-you-start)
  - [Get the whole repo](#get-the-whole-repo)
  - [What you need](#what-you-need)
  - [Start the tool](#start-the-tool)
- [How it works](#how-it-works)
- [The screens, step by step](#the-screens-step-by-step)
  - [1. Checks](#1-checks)
  - [2. Profiles](#2-profiles)
  - [3. The learning program](#3-the-learning-program)
  - [4. Record](#4-record)
  - [5. Edit](#5-edit)
  - [6. Replay](#6-replay)
  - [7. Save](#7-save)
  - [8. Build and flash](#8-build-and-flash)
- [Command line](#command-line)
- [Profiles: the files](#profiles-the-files)
- [Known projectors](#known-projectors)
- [When something goes wrong](#when-something-goes-wrong)
- [Files](#files)
- [Reading paths](#reading-paths)

---

## At a glance

- **For** komorebi installations where the Pico switches the projector on by IR after a power loss, and picks HDMI when the projector does not find it by itself.
- **You need** the whole repo, [uv](https://docs.astral.sh/uv/), the Pico with an IR LED and an IR receiver, the projector and its remote.
- **Start** with `uv run main.py` in this folder. The tool checks everything else and offers to install the Arduino parts.
- **Result**: a profile per projector in [profiles/](profiles/), and komorebi built and flashed with it.
- **Every projector gets Power** after a power loss. A profile is either **Power only** (the projector finds HDMI by itself) or **Power and input** (Power, then the keys that pick HDMI).

> [!Warning]
> **Not for projectors that switch themselves on after a power loss.** Every profile sends Power first, and Power would switch those off again.

---

## Before you start

### Get the whole repo

> [!Important]
> **Clone the whole repository, not only this folder.** The tool builds komorebi from [main/](../main/) next to it and writes your profile into a copy of [main/config.h](../main/config.h). On its own, `projector_ir/` cannot build anything.

```bash
git clone https://github.com/dattasaurabh82/pi_pico_komorebi_bokeh_stick.git
cd pi_pico_komorebi_bokeh_stick/projector_ir
```

### What you need

1. **The komorebi Pico**: a Raspberry Pi Pico 2 W with the Pico DVI Sock, wired as in the main [README](../README.md#wiring), including the J5 5 V wire.
2. **An IR LED** (5 mm, 940 nm): anode on GP21 (pin 27), cathode on GND (pin 28). No resistor. Point it at the projector's IR window.
3. **An IR receiver** (VS1838B or similar): OUT on GP22 (pin 29), VCC on 3V3 OUT (pin 36), GND on GND (pin 38). Only needed while you use this tool; komorebi does not use it.
4. **The projector**, plugged in at the wall, its HDMI cable on the Pico, and **its remote**.
5. **A USB data cable** between the Pico and your computer. Some cables only charge.
6. **uv** on your computer. The tool does not install it.

On macOS and Linux:

```bash
curl -LsSf https://astral.sh/uv/install.sh | sh
```

On Windows (PowerShell):

```powershell
powershell -ExecutionPolicy ByPass -c "irm https://astral.sh/uv/install.ps1 | iex"
```

Everything else (Python, the screen library, arduino-cli, the Pico board support and the libraries) the tool checks on its first screen. uv brings Python and the two Python packages (Textual and pyserial) by itself.

### Start the tool

```bash
uv run main.py
```

The first start takes a moment while uv sets up the environment. Quit with `q` on any screen.

---

## How it works

```mermaid
flowchart LR
  A["Checks"] --> B["Profiles"]
  B -->|"n: record"| C["Record"]
  C --> D["Edit"]
  D --> E["Replay"]
  E -->|"enter"| F["Save"]
  F --> B
  B -->|"enter"| E
  B -->|"b"| G["Build and flash"]
  B -->|"l"| H["Learning program<br/>onto the Pico"]
```

1. **The learning program** runs on the Pico while you set things up. It hears the remote through the receiver, sends keys through the LED, and shows a still test picture on HDMI ("HDMI OK"), so you can see when the projector has reached the HDMI input.
2. **Record** writes down which keys you pressed and when, counted from the moment the projector got power.
3. **Edit** and **Replay** turn that into a sequence the Pico can send by itself.
4. **Build and flash** puts the sequence into komorebi and flashes it. From then on komorebi sends it at the [evening schedule](../evening_schedule.md)'s start time and after a real power-on inside its window, and the off presses at its off time.

---

## The screens, step by step

Every screen lists its keys at the bottom, one per line. In the screen text, keys are in single quotes ('space'). While the tool builds, flashes or installs, every key waits, `q` included: the footer says "Working, keys wait until it is done." and shows the keys greyed out until it is done.

The dots mean the same everywhere:

- **Green ●**: right.
- **Yellow ●**: look at it, works but needs your attention.
- **Red ●**: broken, fix it first.
- **Grey ○**: not there, or not checked yet.
- **Grey ◌**: checking or waiting.

### 1. Checks

![Checks: everything needed is in place](assets/checks.png)

The first screen. It answers one question: can this computer do the job?

1. **Arduino command line (arduino-cli)**: found, and which version.
2. **Pico board support (rp2040)**, **PicoDVI library**, **IR library (IRremote)**: installed, and which version. A dim "tested with" note shows only when your version differs from the one we tested with (arduino-cli `1.6.0`, core `6.4.0`, PicoDVI `1.3.2`, IRremote `4.7.1`).
3. **Pico connected**: a Pico on USB, found by its Raspberry Pi USB ID.
4. **Port free**: no other program holds the Pico's serial port.
5. **Serial permission** (Linux only): your user may open the port.
6. **Program on the Pico**: "learning program, version 3" when it runs. Anything else is grey and fine here; Record and Replay need it later.

When something is missing, select its line: the explanation shows under the list.

- **arduino-cli, the board support, the libraries**: the tool shows the command it would run. Press 'i', say yes, and it runs it and shows the output.
- **arduino-cli on macOS** comes from brew (`brew install arduino-cli`). Without brew, the tool points to Arduino's install page.
- **arduino-cli on Linux** comes from Arduino's install script, into `~/.local/bin`.
- **arduino-cli on Windows**: download Arduino's 64 bit `.msi` from [Arduino's install page](https://arduino.github.io/arduino-cli/latest/installation/), install it, open a new terminal.
- **The tool never installs** brew, uv, or anything that needs `sudo`.

Keys:

- **up/down**: select a line, its details show under the list.
- **i**: install the selected item, asks first (only when there is something to install).
- **r**: check again, takes a few seconds.
- **enter**: continue to Profiles (only when everything needed is green).
- **q**: quit.

### 2. Profiles

![Profiles: two known projectors, details of the selected one](assets/profiles.png)

The home screen. One line per projector: its profile name, the projector, the kind (Power only, or Power and input) and how its Replay runs went. Under the list: the selected profile's keys with their times after power-on, and its notes.

Keys:

- **up/down**: select a profile.
- **n**: new profile by recording the remote. For a projector that does not find HDMI by itself, or a remote the tool does not know yet.
- **o**: new Power-only profile, for a projector that finds HDMI by itself. Pick a Power key a saved profile already knows, then Edit, Replay, Save. No recording needed.
- **enter**: replay the selected profile.
- **e**: edit the selected profile.
- **b**: build komorebi with the selected profile and flash it.
- **l**: flash the learning program onto the Pico, for Record and Replay.
- **escape**: back to Checks.
- **q**: quit.

### 3. The learning program

Record and Replay talk to the learning program ([ir_learning/](ir_learning/)), not to komorebi. Press 'l' on Profiles: the tool builds it and flashes it (see [Build and flash](#8-build-and-flash)).

On the projector it shows a still test picture: "HDMI OK" in large letters, a frame along the edges (does the whole picture fit on the wall?) and four colour bars. When the projector shows it, the projector is on HDMI.

> [!Tip]
> **After you flash komorebi, the learning program is gone from the Pico.** Press 'l' on Profiles to put it back before you record or replay again.

### 4. Record

![Record: before the start, the receiver test line](assets/record-ready.png)

1. **Switch the projector off at the wall.**
2. **Press 'space' at the moment you switch it back on.** That moment is "power-on", every time is counted from it.
3. **Use the remote as you normally would**: Power first, then the keys that pick HDMI.
4. **Press 'space' again** when the projector shows the test picture "HDMI OK".

Before you start, press any key on the remote: the line "Receiver hears" shows its code. That tells you the receiver works.

![Record: four keys recorded, 15 s after power-on](assets/record.png)

What the tool does with what it hears:

- **Names**: a code a saved profile knows keeps its name (Power, Source, ...). New codes are "key 1", "key 2", and you rename them in Edit.
- **Held keys**: a key held for about 0.3 s or longer counts as held, and Edit shows for how long. A normal press is one row.
- **Unknown remotes**: a code no protocol matches is kept as raw timings and sent back the same way.
- **IR noise**: short stray signals are counted on one line ("IR noise ignored: 12"), not shown as keys. A phone's front camera with face unlock, for example, flashes infrared.

Keys:

- **space**: start (the projector gets power now), and stop (the test picture is on the wall, go to Edit).
- **escape**: back to Profiles, throws this recording away.
- **q**: quit.

### 5. Edit

![Edit: Power and three input keys, Source selected](assets/edit.png)

The recording as a timeline in two groups: **Power** (one key) and **Input** (the keys that pick HDMI, or none). Each row shows the wait before the key and its time after power-on. Power's wait counts from power-on, the first input key's from Power, every other from the key before.

The first recorded key is taken to be Power and marked as a toggle (one code for on and off). If that is wrong, rename it or press 'w' on the right key.

Warnings, on the row they concern:

- **short wait** (yellow): under 1 s. Projector menus often miss keys that come this fast.
- **long wait, needed?** (yellow): over 15 s. Often a pause while you looked, not something the projector needs.
- **cannot be sent** (red): a raw signal longer than the learning program can send.

The waits you recorded are your own reaction times, so they are on the slow, safe side. The tool never shortens them by itself.

Keys:

- **up/down**: select a key.
- **+/-**: wait 0.5 s longer or shorter.
- **>/<**: wait 0.1 s longer or shorter.
- **r**: rename the key, everywhere it appears.
- **d**: delete this row. The other rows keep their times.
- **w**: make this the Power key. The rows before it are dropped, after a yes.
- **t** (Power row): toggle, one code switches on and off.
- **f** (Power row): switching off needs Power twice, because the projector asks to confirm. Off by default: one press.
- **h** (held rows): send the hold too, or one short press.
- **x**: send this key now, to see what the projector does.
- **enter**: continue to Replay.
- **escape**: back, throws these changes away.
- **q**: quit.

### 6. Replay

![Replay: ready, the keys with their planned times](assets/replay-ready.png)

1. **Switch the projector off at the wall.**
2. **Press 'space' at the moment you switch it back on.** The Pico sends each key at its time.
3. **Hands off the remote.** When the last key is sent, look at the projector.

![Replay: all keys sent, does the test picture show?](assets/replay-ask.png)

4. **Answer 'y'** when the test picture "HDMI OK" is on the wall, **'n'** when not.

The tool keeps a tally: "Since the last change: worked in 2 of 3 Replay runs". There is no required number of runs; you decide when it is reliable enough. A change in Edit that changes what gets sent (a wait, a delete, a new Power key, the hold) starts the tally again.

> [!Note]
> **On the wall, the waits are minimums.** komorebi sends the input keys only after it has joined WiFi and fetched the sky, so they go out later than in Replay, never earlier. A sequence that works in Replay also works on the wall.

Keys:

- **space**: start, the projector gets power now.
- **enter**: continue to Save.
- **up/down**: select a key.
- **x**: send the selected key now, to check it alone.
- **f**: switch the projector off the way komorebi will at its off time: Power once, or twice 1.5 s apart. Use it while the projector is on.
- **y / n**: after a run, the test picture is on the wall, or not.
- **escape**: back (during a run: stop it, it does not count).
- **q**: quit.

### 7. Save

![Save: profile name, projector, notes](assets/save.png)

1. **Profile name**: lower case letters, digits and hyphens, for example `yg300-aliexpress`. It also names the built file. A name another profile has is refused.
2. **Projector**: as people would say it.
3. **Notes**: optional, for example how the projector's input menu behaves.

The profile is saved in [profiles/](profiles/) with its Replay tally, and you are back on Profiles with it selected. Editing a saved profile fills the fields in; a new name renames the file.

Keys:

- **tab**: next field.
- **enter**: save.
- **escape**: back to Replay, nothing saved.

### 8. Build and flash

![Build and flash: working, keys greyed out](assets/build-working.png)

Press 'b' on Profiles. The tool:

1. **Checks** that [main/config.h](../main/config.h) has the marked block it writes into.
2. **Copies main/** to a temporary folder and writes the profile into the copy. Your repo's `config.h` stays as it is.
3. **Builds** with arduino-cli and keeps the result as `builds/komorebi_<profile>.uf2`.

![Build and flash: built, ready to flash](assets/build-done.png)

4. **Flashes** when you press 'f': it restarts the Pico into its USB drive mode (BOOTSEL), waits for the `RP2350` drive and copies the file onto it. The Pico restarts with komorebi by itself.

> [!Important]
> **The restart after flashing is not a power-on.** komorebi sends the IR keys after a real power-on inside the schedule's window (16:00 to 21:00 by default) or at its start time: switch the Pico and the projector off and on together, inside the window, to see it work.

**Make a profile the default**: 'w' writes the profile into the repo's own [main/config.h](../main/config.h), so a build from the Arduino IDE has it too. It shows the change first, line by line, and asks. Only the lines between the `// >>> projector_ir` and `// <<< projector_ir` markers change. Commit the file yourself afterwards.

Keys:

- **f**: flash it onto the Pico now.
- **r**: build again.
- **w**: make this profile the default in main/config.h, shows the change first.
- **escape**: back to Profiles.
- **q**: quit.

---

## Command line

```bash
uv run main.py                                  # screens, the Pico found by its USB ID
uv run main.py --port /dev/cu.usbmodem1131101   # screens, on this serial port
uv run main.py --check                          # checks only, one line each, then exit
uv run main.py --check --port COM5              # checks only, on this serial port
```

- **`--check`**: runs the [checks](#1-checks) without screens and prints one line each. Exit code `0` when everything needed is in place, `1` otherwise. Handy to paste into a message when asking for help.
- **`--port <serial port>`**: use this port instead of finding the Pico by its USB ID, for example with two Picos on one computer.

Expected output of `--check` when all is well:

```text
projector_ir checks
ok    Arduino command line (arduino-cli)     1.6.0
ok    Pico board support (rp2040)            6.4.0
ok    PicoDVI library                        1.3.2
ok    IR library (IRremote)                  4.7.1
ok    Pico connected                         yes, Pico 2W (cu.usbmodem1131101)
ok    Port free                              yes
ok    Program on the Pico                    learning program, version 3
ready
```

The words in the first column: **ok** right, **look** works but check it, **fix** needed and missing, **skip** not checked because something before it is missing, **info** for your information.

---

## Profiles: the files

One JSON file per projector in [profiles/](profiles/). They are plain text, so you can share them, and copy one into another clone of the repo.

Shortened from [yg300-aliexpress.json](profiles/yg300-aliexpress.json), with Up and OK left out:

```json
{
  "name": "yg300-aliexpress",
  "projector": "YG300 mini projector (AliExpress)",
  "keys": {
    "Power": {
      "protocol": "NEC",
      "address": "0x00",
      "command": "0xA8",
      "toggle": true
    },
    "Source": {
      "protocol": "NEC",
      "address": "0x00",
      "command": "0x97"
    }
  },
  "power": {
    "key": "Power",
    "wait_ms": 3000
  },
  "input": [
    {
      "key": "Source",
      "wait_ms": 8000
    }
  ],
  "power_off": {
    "presses": 1,
    "gap_ms": 1500
  },
  "replay": {
    "runs": 1,
    "on_hdmi": 1,
    "last_on_hdmi": "2026-11-29"
  },
  "notes": "Starts on the first input after a power loss."
}
```

- **`keys`**: the keys the profile uses. `protocol` is IRremote's name for it (`NEC`, `SAMSUNG`, `SONY`, ...) or `RAW`; a raw key has `khz` and `raw` (the mark and space lengths in microseconds) instead of `address` and `command`.
- **`power`**: the Power key and its wait from power-on. Always there.
- **`input`**: the keys that pick HDMI, each with its wait. An empty list `[]` means Power only. A held key has `repeats`.
- **`power_off`**: how to switch it off: `presses` 1, or 2 when the projector asks to confirm, `gap_ms` apart. For the [evening schedule](../evening_schedule.md).
- **`replay`**: the tally from the last Replay runs, when there were any.

The full description, also of the block the tool writes into `config.h`, is in the [spec](SPEC.md#profiles).

---

## Known projectors

- **[yg300-aliexpress](profiles/yg300-aliexpress.json)**: YG300 mini projector bought on AliExpress. Power, then Source, Up, OK: after a power loss it starts on its first input, and the source list wraps, so Up lands on HDMI. Verified on the wall `2026-11-29`. Power off is a simple toggle, one press.
- **[yg300-kleinanzeigen](profiles/yg300-kleinanzeigen.json)**: YG300 mini projector bought on Kleinanzeigen. Power only: it finds HDMI by itself. Same Power code as the AliExpress one. Verified on the wall `2026-11-28`. Switching off needs Power twice: the first press asks to confirm (tested with 'x' `2026-11-29`).

The YG300 remote's full code list is in [tests/README.md](../tests/README.md#ir-codes-yg300-remote).

---

## When something goes wrong

> [!Warning]
> **Port free: "in use by another program".** Close the Arduino IDE's serial monitor, or a second copy of this tool, then press 'r'.

> [!Warning]
> **"The learning program does not answer".** komorebi or another program is on the Pico. Press 'l' on Profiles to flash the learning program.

> [!Tip]
> **The RP2350 drive does not appear when flashing.** Hold the white BOOTSEL button on the Pico while you plug it in, then press 'f' again. The tool keeps looking for the drive for 20 s.

> [!Tip]
> **Linux: "Serial permission: not in group dialout".** Run `sudo usermod -aG dialout $USER`, log out and in again, then press 'r'.

> [!Tip]
> **Lots of "IR noise ignored" while recording.** Something flashes infrared at the receiver, for example a phone's front camera. Keep it away.

> [!Tip]
> **arduino-cli "not on PATH" (Linux).** The install script put it into `~/.local/bin`. The tool uses it from there; add that folder to PATH for your own terminal.

---

## Files

```text
projector_ir/
  README.md          this file
  SPEC.md            the spec, decisions and build log
  main.py            starts the tool (--check, --port)
  pyproject.toml     uv project: Textual, pyserial
  uv.lock            exact package versions
  checks.py          the dependency checks and install commands
  link.py            the serial link to the learning program
  recording.py       turns what the receiver heard into rows
  sequence.py        Power and input steps with their waits
  profiles.py        reads and writes the profile files
  config_block.py    writes a profile into the block in config.h
  build.py           arduino-cli build, flashing to the RP2350 drive
  screens/           one file per screen
  ir_learning/       the learning program for the Pico
  profiles/          one JSON file per projector
  assets/            the screenshots in this README
  builds/            built .uf2 files (not in git)
```

- [main.py](main.py): starts the screens, or prints the checks with `--check`.
- [checks.py](checks.py): what the Checks screen and `--check` look at.
- [link.py](link.py): finds the Pico, opens its port at 115200, talks to the learning program.
- [recording.py](recording.py) and [sequence.py](sequence.py): the rules for names, held keys, noise, waits.
- [profiles.py](profiles.py): the files in [profiles/](profiles/).
- [config_block.py](config_block.py): the block between the markers in [main/config.h](../main/config.h).
- [build.py](build.py): building in a temporary copy, flashing.
- [screens/](screens/): Checks, Profiles and Save, Record, Edit, Replay, Build and flash.
- [ir_learning/ir_learning.ino](ir_learning/ir_learning.ino): the learning program. The tool builds and flashes it; with the Arduino IDE it needs IRremote and PicoDVI.

---

## Reading paths

- **Set up a new projector**: [Before you start](#before-you-start), then [Record](#4-record), [Edit](#5-edit), [Replay](#6-replay), [Save](#7-save), [Build and flash](#8-build-and-flash).
- **A projector that finds HDMI by itself**: [Profiles](#2-profiles), key 'o'.
- **Something does not work**: [When something goes wrong](#when-something-goes-wrong), then `uv run main.py --check`.
- **How komorebi uses the profile**: the main [README](../README.md#projector-hdmi-at-power-on) and [main/config.h](../main/config.h).
- **Why the tool works the way it does**: the [spec](SPEC.md).
