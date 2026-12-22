# Settings page: spec

All settings of a unit on one page, served by the Pico itself on its own hotspot: WiFi, start and stop, weekends, time zone, sky. No computer, no app, no reflash.

Spec written `2026-12-22`, being built step by step (see [Build steps](#build-steps)). It extends the WiFi portal we already have ([main/wifi_portal.cpp](main/wifi_portal.cpp)), it does not replace how that works.

## Contents

- [How it behaves](#how-it-behaves)
- [Buttons](#buttons)
- [When the hotspot opens](#when-the-hotspot-opens)
- [The page](#the-page)
- [WiFi rules](#wifi-rules)
- [Closing](#closing)
- [The projector](#the-projector)
- [What must not break](#what-must-not-break)
- [Storage](#storage)
- [Between page and firmware](#between-page-and-firmware)
- [Files and who changes them](#files-and-who-changes-them)
- [Build steps](#build-steps)
- [Tests](#tests)
- [Later, not now](#later-not-now)

---

## How it behaves

1. **Hold the "surprise me" button for 3 seconds**, with the light on or asleep.
2. The light breathes out. The unit restarts, scans for WiFi once and opens the "komorebi" hotspot.
3. The phone joins it and the page opens by itself (captive portal). It shows what is saved.
4. **Save**: everything is stored together, the unit restarts, and the clock decides: light or rest.
5. **No save**: it closes by itself and nothing has changed.

The hotspot and the picture never run together (main README, "Two hard-won facts"). So the settings are always dark time.

---

## Buttons

| Action | "Surprise me" | Encoder |
|---|---|---|
| Click | new pattern, as before | next dial, as before |
| Double click | complement or mirror, as before | |
| Turn | | changes the dial, as before |
| Hold 3 s | **opens the settings**, running and resting | nothing (was: forget the WiFi) |

1. **The hold acts at 3 s, with the finger still on the button.** The light fading out is the sign to let go. The release after it does nothing.
2. **Between 0.6 s and 3 s** nothing happens.
3. **While resting** the button is read in the resting loop. Only the hold does something there.
4. **It waits its turn**: a hold while projector keys are still going out (start or off) is kept and taken when the last key is sent.
5. **`s` on serial** does the same as the hold, for tests and for work on site.

---

## When the hotspot opens

| Start | WiFi | What happens |
|---|---|---|
| Hold or `s` | saved or not | opens, always |
| Fresh start | none saved | opens: first setup |
| Fresh start | saved, cannot be joined | opens; at the end the saved WiFi is tried once more, then the light starts without WiFi |
| Any other restart (sigh, start time, place, watchdog) | none saved, or cannot be joined | **does not open.** The light goes on without fresh weather, the next sigh tries again |
| After a save | the new WiFi cannot be joined | opens again and says so |

A **fresh start** is one where nothing ran before: a power-on, or the first start after a flash. The state in the power manager's scratch register is then empty.

> [!Note]
> **The fourth line is new.** Until now a missing router means 3 minutes of dark at every sigh.

---

## The page

One page, in this order. Saved values are filled in.

1. **WiFi**: the networks found, strongest first, and "Other network" to type a name. Password. "Scan again".
2. **On from, off at**: two times. Past midnight is fine. Both the same: the page says "on all day".
3. **Weekends**: on or off.
4. **Time zone**: the phone's zone when none is saved. Later the saved one stays until somebody changes it.
5. **Sky**: "Automatic (where the lamp is)" or a city from the built-in list. A place set over serial shows by its name.
6. **Save** and **Close without saving**.

The phone has no internet on the hotspot: the page loads nothing from outside, and cities and time zones are inside it.

---

## WiFi rules

1. **Saved WiFi found**: selected, and the password field says it is saved. Left empty, the saved password stays.
2. **Saved WiFi not found**: "Last WiFi: X, not found" above the list, nothing selected.
3. **Nothing selected**: the saved WiFi stays. Times can be changed without touching it.
4. **"Scan again" only when tapped.** The hotspot drops for a few seconds, as today. What was already typed is kept in the page.
5. **A new WiFi is tried before it replaces the old one.** It joins: it becomes the saved one. It does not: the old one stays, and the hotspot opens again with "Could not join X. Check the password."
6. **The other settings are saved either way.** A wrong password does not lose the times.
7. **The password never leaves the unit**: the page only learns that there is one.

---

## Closing

1. **Without anybody on it** the hotspot closes after 3 minutes, as today.
2. **An open page keeps it open**, for 15 minutes at most since the last change on the page. A forgotten phone must not keep the lamp dark.
3. **Closed without saving**: the unit goes back to what it was doing, running, resting or run by hand. The dials keep their values.
4. **Saved**: the clock decides. Outside the new times the projector is switched off first, then the unit rests.

---

## The projector

Power is a toggle, so the unit must know whether it still owes it.

1. **A power-on owes Power.** The mark is kept in the power manager's scratch register, with the state, and survives restarts.
2. **It is paid** when the light starts and Power goes out. Until then, any number of restarts (first setup, a wrong password) keeps the debt.
3. **Nothing is owed after a flash or a sigh**, as today: no IR.
4. **Opened while running**: the projector is on and stays on. Back in the light, no Power is sent.

> [!Important]
> **Not known yet: what a projector does while it gets no picture for some minutes.** If one switches itself off, the unit does not know, and the light does not come back after the settings. To be watched on both projectors before a unit goes out.

---

## What must not break

1. **The captive portal**: DNS answers every name, every unknown address redirects to the page. iPhone and Android open it by themselves. The server stays the core's `WebServer` with `DNSServer`, as in the portal that has run on phones since September. No server of our own.
2. **Flash is written before the video only.**
3. **Units in use keep their WiFi and their place** through the update. The two records stay where they are.
4. **No settings saved**: the values in [main/config.h](main/config.h) count, as today. A unit that is only updated behaves as before.
5. **The serial keys** `r`, `x`, `?`, `p`.
6. **The projector_ir block** in `config.h`: not touched, the tool rewrites it.

---

## Storage

The last flash sector, `EEPROM`. The two old records stay as they are, two are new.

| At | Record | Size |
|---|---|---|
| 0 | WiFi (`KOM1`) | 108 bytes, unchanged |
| 128 | place (`PLC1`) | 52 bytes, unchanged |
| 256 | settings (`SET1`): start, off, weekends, zone name, zone rule | up to 112 bytes |
| 384 | WiFi to try (`TRY1`), same shape as the WiFi record | 108 bytes |

> [!Warning]
> **Every write erases the whole sector and writes back only the size that was opened.** WiFi and place open 256 bytes today. One of them left at 256 would delete the new records. The size (512) is defined once, in `storage.h`, and nothing else calls `EEPROM.begin()`.

1. Each record has a magic number and the same checksum as today. A broken one counts as not there.
2. A save puts all records in memory first and writes once.

---

## Between page and firmware

```text
GET  /        the page, gzipped, from flash
GET  /state   what is saved and what was found, JSON
POST /save    everything on the page, form encoded
POST /scan    scan again
POST /alive   the page is open; touched=1 after a change
POST /close   close without saving
other         302 to /
```

`GET /state`:

```json
{
  "wifi": {
    "saved": "HomeWiFi",
    "saved_found": true,
    "failed": "",
    "networks": [
      { "ssid": "HomeWiFi", "rssi": -52, "open": false }
    ]
  },
  "start": "16:00",
  "off": "21:00",
  "weekends": true,
  "zone": "",
  "place": { "name": "Beijing", "cc": "CN", "lat": 39.908, "lon": 116.397 }
}
```

`zone` is empty when none is saved. `place` is `null` for Automatic. `failed` is the name of a WiFi that could not be joined.

`POST /save`:

```text
wifi       keep | set
ssid       1 to 32 bytes, with wifi=set
pass       empty or 8 to 63 characters, with wifi=set
keep_pass  1: the saved WiFi with its saved password
start      HH:MM
off        HH:MM
weekends   1 | 0
zone       Europe/Berlin
rule       CET-1CEST,M3.5.0,M10.5.0/3
place      keep | auto | set
name       up to 31 bytes, with place=set
cc         two letters, with place=set
lat, lon   with place=set
```

1. **The firmware checks everything again.** One wrong field: `400` with the field's name, and nothing is stored.
2. **The page sends the zone's rule** (POSIX), from a table made out of the system's zone files. The firmware does not know zones by name.
3. **Answers are JSON**, so a network name with quotes or an umlaut cannot break the page.

---

## Files and who changes them

| Part | Files | Built by |
|---|---|---|
| Base | `storage.h`, `settings.h`, `settings.cpp`, `settings_core.*` (checks, no hardware), `tests/settings_host/` | lead, first |
| Clock and button | `schedule.*`, `controls.*`, `projector.*`, `main.ino`, `place.*` | agent 1 |
| Hotspot | `wifi_portal.*` | agent 2 |
| Page | `settings_page/` (page, city and zone tables, build script, a mock Pico for the browser), `main/page_data.h` (built) | agent 3 |

One file has one owner. Everything is built and tested on the Mac, with the tools that are there. Nothing gets installed.

The seams between the parts are in the code already: `storage.h`, `settings.h`, `WifiPortal::boot(freshStart)`, `requestSettings()`, `settingsRequested()`, `place::stored()`, `put()`, `putAuto()`, `PAGE_GZ`, and the constants in `config.h`. A part that needs one changed says so in its report and does not change it alone.

**An agent:**

1. Works in its own copy of the repo, `/tmp/komorebi_<part>`, made from the repo folder after step 2. So a half-finished part never breaks the build of another.
2. Compiles there with `arduino-cli` and its own build folder, waits until it is done, reads the result, fixes, and compiles again. The page agent builds the page and runs it in a browser instead.
3. Runs the tests of its part and the ones that were there before.
4. Reports what it changed, what it tested with the real output, and what is open. "Should work" is not a result.
5. Does not touch the repo folder, git, the serial port, the Pico or the phone.
6. Keeps `PROGRESS.md` in its copy: one line with the time for every finished piece, and what comes next. The lead reads the state from it, and an agent that was stopped is continued from it.

**The lead:**

1. Reads each part, runs its tests again, and copies it into the repo folder, one part after the other. After each one: compile.
2. Flashes with [flash.sh](flash.sh), nothing else. There is one Pico.
3. Notes the result in `context/RESUME.md`. Commits on the branch after each tested step, pushes only when it is called good.
4. Looks every few minutes whether the agents are alive (`PROGRESS.md`), and starts a stopped one again.

---

## Build steps

- [x] **1. Spec** (`2026-12-22`).
- [x] **2. Base** (`2026-12-22`). Records, checks, host tests. On the Pico: WiFi and place still there after the update, and unchanged by a save. The schedule does not use the saved times yet, that is step 3.
- [ ] **3. Three parts side by side** (started `2026-12-22`): clock and button, hotspot, page. Each tested alone.
- [ ] **4. Put together.** Build, then a review by an agent that has not seen the work.
- [ ] **5. On the Pico**, over USB and the home WiFi.
- [ ] **6. On the phone**, with the real hotspot.
- [ ] **7. Docs**: README, `evening_schedule.md`, `sky_place.md`, `tests/README.md`.

---

## Tests

**On the Mac:**

- [x] Records: a broken one is ignored, every single wrong bit is seen (`tests/settings_host`).
- [ ] Times: same day, past midnight, start equals off, weekends off.
- [ ] Every field of `/save` with wrong, empty and too long values.
- [ ] Network names with quotes, umlauts, emoji, 32 bytes.
- [ ] The page in a browser against the mock: every WiFi case, phone width, dark and light.
- [x] Zone rules: all 94 rules of the Mac's 599 zones, read by the Pico's C library for every hour of 2027. 93 are the same as on the Mac. Greenland (`<-02>2<-01>,M3.5.0/-1,M10.5.0/0`) is not: the Pico does not read the time before midnight. The page has to send another rule for it.

**On the Pico, over USB (a test build serves the page on the home WiFi, so the Mac stays online):**

- [x] Update keeps WiFi and place.
- [x] A save of the settings leaves WiFi and place as they are, byte by byte.
- [ ] The other way round: a new WiFi or place leaves the saved settings as they are.
- [ ] `s` while running and while resting, then closed: back to the same state.
- [ ] Save new times: inside the window it runs, outside it rests.
- [ ] Save during a run by hand.
- [ ] A WiFi that does not exist: the old one stays, the message shows, the times are saved.
- [ ] A sigh without WiFi: no 3 minutes of dark.
- [ ] First setup after a power-on: the log shows Power going out after the save (needs a replug by hand).
- [ ] The old keys `r`, `x`, `?`, `p`.

**On the phone (a Pixel 8 on USB, driven over adb):**

- [ ] The page from the mock, through `adb reverse`: looked at by a person, before the firmware is done.
- [ ] The page opens by itself after joining "komorebi" (opened with `s`).
- [ ] Scan again, then save. A wrong password.
- [ ] Hold the button, by hand: running, resting.
- [ ] An iPhone: none here, later.

**With a projector:**

- [ ] No picture for 3 and for 15 minutes, on both projectors.
- [ ] First setup in the evening: the projector comes on after the save.

---

## Later, not now

- **Firmware files as GitHub releases**, one per projector.
- **The same page on the home WiFi while the unit rests.**
- **The clock from the phone**, for a place without WiFi.
- **A hotspot name per unit.** Settled for now: units are set up one at a time.

- **The projector while the page is open.** Seen on the YG300 on `2026-12-22`: about 90 seconds without a picture, it stayed on and showed "no signal", and the light came back after the save. Fine for now. To tune later: what the wall shows in that time, and whether it still stays on over the full 15 minutes.
