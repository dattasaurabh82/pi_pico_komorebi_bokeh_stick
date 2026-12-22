# Settings page

All settings of a lamp on one page, served by the Pico itself on its own hotspot: WiFi, on and off times, weekends, time zone, sky. No computer, no app, no reflash.

<img src="assets/settings_page/phone_wifi.png" alt="The WiFi page on a phone" width="250"> <img src="assets/settings_page/phone_lamp_1.png" alt="The Lamp page on a phone, hours and weekends" width="250"> <img src="assets/settings_page/phone_lamp_2.png" alt="The Lamp page on a phone, time zone, sky and Save" width="250">

> [!Important]
> **The lamp shows light or serves the page, never both.** While the hotspot is open the wall is dark and the projector shows "no signal". The reason is in the main README, [Two hard-won facts](README.md#two-hard-won-facts-about-wifi-and-video-on-one-pico).

## Contents

- **Using it**
  - [Set up a lamp](#set-up-a-lamp)
  - [The WiFi page](#the-wifi-page)
  - [The Lamp page](#the-lamp-page)
  - [The look](#the-look)
  - [When something does not work](#when-something-does-not-work)
- **How it works**
  - [Buttons](#buttons)
  - [When the hotspot opens](#when-the-hotspot-opens)
  - [WiFi rules](#wifi-rules)
  - [The clock from the device](#the-clock-from-the-device)
  - [Closing](#closing)
  - [Safeguards](#safeguards)
  - [The projector](#the-projector)
  - [What must not break](#what-must-not-break)
  - [Storage](#storage)
  - [Between page and firmware](#between-page-and-firmware)
- **Working on it**
  - [Change the page](#change-the-page)
  - [Test without a phone](#test-without-a-phone)
  - [Still to test](#still-to-test)
  - [Tested](#tested)
  - [Later, not now](#later-not-now)

---

## Set up a lamp

We need the lamp plugged in, a phone or a laptop, and the name and password of the WiFi at the place.

```mermaid
flowchart TD
  hold["Hold 'surprise me'<br/>for 3 seconds"] --> out["The light breathes out,<br/>the lamp restarts"]
  out --> hot["The hotspot 'komorebi' opens,<br/>the wall is dark"]
  hot --> join["A phone or laptop<br/>joins the hotspot"]
  hot --> nobody["Nobody joins<br/>for 3 minutes"]
  join --> page["The page opens by itself:<br/>WiFi and Lamp"]
  page --> save["save"]
  page --> close["close without saving"]
  save --> restart["The lamp restarts<br/>with the new settings"]
  close --> back["The lamp goes back to<br/>what it was doing"]
  nobody --> back
  restart --> clock{"Inside the<br/>on hours?"}
  clock -->|"yes"| light["The light comes on"]
  clock -->|"no"| rest["The lamp sleeps until<br/>the start time"]
```

1. **Hold the "surprise me" button for 3 seconds.** With the light on, the light breathes out: that is the sign to let go. With the lamp asleep nothing shows, the hold still counts.
2. **Wait about 15 seconds.** The lamp restarts and looks for the WiFi networks around it.
3. **Join the WiFi `komorebi` on the phone.** The password is `komorebi`.
4. **Open the page.** Android shows "Sign in to Wi-Fi network": tap it. If nothing shows, open `http://192.168.4.1` in a browser.

   <img src="assets/settings_page/phone_sign_in.png" alt="Android's notification: Sign in to Wi-Fi network, komorebi" width="420">

5. **On the WiFi page, choose the network and type its password.** A lamp that already has its WiFi shows it as saved: leave it as it is.
6. **On the Lamp page, set the hours, the weekends, the time zone and the sky.**
7. **Tap "save".** One save takes both pages. The page says "saved" and the lamp restarts.

   <img src="assets/settings_page/phone_saved.png" alt="The page after save: saved. The lamp restarts now." width="250">

8. **Done.** Inside the on hours the light comes on. Outside them the lamp sleeps until the start time. The phone goes back to its own WiFi by itself.

> [!Note]
> **A new lamp opens the hotspot by itself.** With no WiFi saved, the hotspot comes at power-on: start at step 3.

> [!Tip]
> **No WiFi at the place?** Set the hours and tap "save" without choosing a network. The lamp takes the time from your phone or computer, and the hours work. After a power cut, save once more, see [The clock from the device](#the-clock-from-the-device).

> [!Tip]
> **Only one thing to change?** Hold the button, change it, save. Everything else stays, the WiFi and its password included.

> [!Note]
> **Changed nothing?** Tap "close without saving", or just leave. The hotspot closes by itself and the lamp goes back to what it was doing, see [Closing](#closing).

---

## The WiFi page

<img src="assets/settings_page/phone_wifi.png" alt="The WiFi page: network, password, scan again, save" width="250">

1. **Network**: the networks the lamp found, the strongest first. The saved one is marked "saved". "weak signal" and "no password" are marked too. The last entry is "other network", to type a name that is not in the list.
2. **Password**: for a saved network the field says "saved". Left empty, the saved password stays.
3. **"scan again"**: looks once more. The hotspot stays up and the page stays open.
4. **The lamp joins 2.4 GHz networks only.** A network that is 5 GHz only does not show.

---

## The Lamp page

<img src="assets/settings_page/phone_lamp_1.png" alt="The Lamp page: hours and weekends" width="250"> <img src="assets/settings_page/phone_lamp_2.png" alt="The Lamp page: time zone, sky, Save" width="250">

1. **Hours**: "on from" and "off at". An off time earlier than the start is a night past midnight. Both the same means on all day.
2. **Weekends**: on like every day, or off on Saturday and Sunday.
3. **Time zone**: the zone of the phone or computer when none is saved yet. The page then says "From this device." Later the saved one stays until somebody changes it. The on and off times go by this zone.
4. **Sky**: "automatic (where the lamp is)", or a city from the built-in list of 1094 cities. Type its name in English. The city only changes which sky the light answers, not the hours. The limits are in [sky_place.md](sky_place.md#limits-read-these-first).
5. **"save"** and **"close without saving"** sit under both pages, in the window `~ $ save-settings`.

The phone has no internet on the hotspot. So the page loads nothing from outside: cities and time zones are inside it.

---

## The look

The page follows the **CAN design language**: small windows titled like file paths on a flat desk, mono type, lowercase labels, one accent colour. The theme is terminal: dark, with a green accent. There is one theme, also on a phone that is set to light.

1. **Every group is a window** with its path in the bar: `~/wifi/`, `~/hours/`, `~/weekends/`, `~/time-zone/`, `~/sky/`, and `~ $ save-settings` for "save" and "close without saving".
2. **One accent, green**: the mark of the chosen row, a ticked box, the focus ring, the status dot. Red is for errors only, amber for what is not saved.
3. **The status dot** at the top right and the last words of the status line say the same. Green and "as on the lamp": the page shows what the lamp has. Amber and "not saved": something was changed.
4. **Amber also without a change**, when the page shows something the lamp does not have yet: a time zone taken from the device, or a WiFi that could not be joined. And while the page waits for the lamp: "asking the lamp", "no answer".
5. **The status line** at the bottom: `komorebi | 192.168.4.1 | as on the lamp`.
6. **The type is the device's own mono font.** Nothing is embedded, so it costs no space and looks a little different from device to device.
7. **On a computer** it is the same column, centred in the window, with hover states.

Decided on `2026-12-22`: no light theme and no theme switch.

---

## When something does not work

1. **"Could not join X. Check the password."** The new WiFi did not work. The lamp kept the old one and opened the hotspot again. Join `komorebi` again, type the password again, Save. The hours and the rest were saved the first time.
2. **No sign-in window.** Open `http://192.168.4.1` in a browser while the phone is on `komorebi`.
3. **The hotspot `komorebi` is not there.** It closed: nobody was on the page for 3 minutes. Hold the button again.
4. **The wall stays dark after a save.** Outside the on hours that is right: the lamp sleeps until the start time.
5. **The light does not come back and the projector is off.** The projector switched itself off while it had no picture. The lamp cannot see that. Switch the lamp and the projector off and on once.
6. **The network is not in the list.** Tap "scan again", or choose "other network" and type the name. 5 GHz only networks never show.
7. **The lamp runs all the time.** Without WiFi and without a "save" since the last power cut it has no clock. Open the page and tap "save", also with nothing changed. See [The clock from the device](#the-clock-from-the-device).

```mermaid
flowchart TD
  save["Save with a new WiFi"] --> keep["Hours, weekends, time zone and sky<br/>are stored at once"]
  keep --> restart["The lamp restarts and<br/>tries the new WiFi"]
  restart --> ok{"Joined?"}
  ok -->|"yes"| saved["The new WiFi becomes<br/>the saved one"]
  ok -->|"no"| old["The old WiFi stays"]
  saved --> clock["The clock decides:<br/>light or sleep"]
  old --> again["The hotspot opens again and says<br/>which WiFi could not be joined"]
```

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
3. **While resting** the button is read in the resting loop. Only the hold does something there: a click does not wake the light.
4. **It waits its turn**: a hold while projector keys are still going out is kept and taken when the last key is sent. A hold while the off is on its way opens the settings after the off.
5. **`s` on serial** does the same as the hold, for tests and for work on site.

---

## When the hotspot opens

| Start | WiFi | What happens |
|---|---|---|
| Hold or `s` | saved or not | opens, always |
| Fresh start | none saved | opens when the lamp has no clock: first setup. With a clock it does not open, the clock decides: light or rest |
| Fresh start | saved, cannot be joined | opens; at the end the saved WiFi is tried once more, then the light starts without WiFi |
| Any other restart (sigh, start time, place, watchdog) | none saved, or cannot be joined | **does not open.** The light goes on without fresh weather, the next sigh tries again |
| After a save | the new WiFi cannot be joined | opens again and says so |

A **fresh start** is one where nothing ran before: a power-on, or the first start after a flash. The state in the power manager's scratch register is then empty.

> [!Note]
> **The fourth line is new with this page.** Before it, a missing router meant 3 minutes of dark at every sigh.

> [!Note]
> **Why the second line asks for the clock.** After a "save" without a WiFi the lamp has its clock from the device. The restart must go on to the light or to rest, not back into the hotspot. Changed on `2026-12-22`.

---

## WiFi rules

1. **Saved WiFi found**: selected, and the password field says it is saved. Left empty, the saved password stays.
2. **Saved WiFi not found**: the page opens on the WiFi page and says "Last WiFi: X, not found". Nothing is selected.
3. **Nothing selected**: the saved WiFi stays. Times can be changed without touching it.
4. **"scan again" only when tapped.** The radio scans beside the hotspot, so the phone stays on it and the page stays open. Only when that scan brings nothing does the hotspot drop for a few seconds, as the old portal did.
5. **A new WiFi is tried before it replaces the old one.** It joins: it becomes the saved one. It does not: the old one stays, and the hotspot opens again with "Could not join X. Check the password."
6. **It is tried at once, also on a resting lamp.** The person who typed the password is still there to see a wrong one.
7. **The other settings are saved either way.** A wrong password does not lose the times.
8. **The password never leaves the unit**: the page only learns that there is one.

---

## The clock from the device

A lamp without WiFi has no time from the network (NTP). That is a lamp with no WiFi saved, or one whose WiFi is out of reach. So it takes the time from the device that saves.

1. **Every "save" sends the device's clock**, as the field `now`. The lamp puts it into its always-on timer. It is the same from a phone and from a computer, because the page runs in the browser.
2. **The on and off hours then work without WiFi.** Without any clock the lamp runs all the time, as before.
3. **The network wins.** A lamp that joins its WiFi sets the clock from NTP at its next start, as before.
4. **A value that is not a real time is left out, and the save still passes.** Not digits, longer than 10 digits, before November 2023 or after the year 2100. A device with a wrong clock must still be able to set the WiFi.
5. **It survives restarts, not a power cut.** After a power cut a lamp without WiFi runs all the time, until somebody opens the page and taps "save" again. A lamp with no WiFi saved opens its hotspot by itself at power-on, so the page is right there.

The log says what came in, and how far off the timer was:

```text
[sched] clock from the device that saved: 2026-12-22 22:10:34 UTC (the always-on timer was +10 s off)
```

In the code: the save in [settings_page/page.js](settings_page/page.js), `checkSave()` and `plan()` in [main/portal_core.cpp](main/portal_core.cpp), `clockFromDevice()` and `clockKept()` in [main/schedule.cpp](main/schedule.cpp), `handleSave()` in [main/wifi_portal.cpp](main/wifi_portal.cpp).

---

## Closing

1. **Without anybody on it** the hotspot closes after 3 minutes.
2. **An open page keeps it open**, for 15 minutes at most since the last change on the page. A forgotten phone must not keep the lamp dark.
3. **Closed without saving**: the unit goes back to what it was doing, running, resting or run by hand. The dials keep their values.
4. **Saved**: the clock decides. Outside the new times the projector is switched off first, then the unit rests. Inside them a resting unit starts and the projector gets Power.
5. **A run by hand goes on after a save too.** `r` on serial starts the light outside the hours, for a look or a test. It ends with `x` or at the next sigh, not with the settings, see [evening_schedule.md](evening_schedule.md#run-now-by-hand).

---

## Safeguards

1. **A watchdog runs while the hotspot is open.** If the program hangs there, the unit restarts after 8 seconds (`WIFI_PORTAL_WATCHDOG_MS` in [main/config.h](main/config.h)) and goes back to what it was doing: the light, the rest, or a first setup again.
2. **It is switched off when the hotspot ends.** Joining a WiFi after it can take 15 seconds, longer than the watchdog allows. [main/main.ino](main/main.ino) starts it again for the light.
3. **A save that is too large is refused.** The page sends about 200 bytes. The core's server reads a body piece by piece and gives up when memory runs out, without a crash. Seen with 2 MB: refused after 4 seconds, the unit kept answering.
4. **A sender that never finishes is ended by the watchdog.** Seen with one byte every 2 seconds: the unit restarted and rested again.

---

## The projector

Power is a toggle, so the unit must know whether it still owes it.

1. **A power-on owes Power.** The mark is kept in the power manager's scratch register, with the state, and survives restarts.
2. **It is paid** when the light starts and Power goes out. Until then, any number of restarts (first setup, a wrong password) keeps the debt.
3. **Nothing is owed after a flash or a sigh**: no IR.
4. **Opened while running**: the projector is on and stays on. Back in the light, no Power is sent.

> [!Important]
> **The lamp cannot see the projector.** If a projector switches itself off while it gets no picture, the light does not come back after the settings.
>
> Seen on one YG300 on `2026-12-22`: about 90 seconds without a picture, it stayed on, showed "no signal", and the light came back after the save.
>
> **The full 15 minutes and the other projectors are not checked yet**, see [Still to test](#still-to-test).

> [!Note]
> **The wall stays dark while the page is open, and we leave it so.** Decided `2026-12-22`: no picture and no word there. A Save writes the flash, and a flash write with the video running freezes the board ([Two hard-won facts](README.md#two-hard-won-facts-about-wifi-and-video-on-one-pico)).

---

## What must not break

1. **The captive portal**: DNS answers every name, every unknown address redirects to the page. Phones and laptops open it by themselves. The server is the core's `WebServer` with `DNSServer`, as in the portal that has run since September. No server of our own.
2. **Flash is written before the video only.**
3. **Units in use keep their WiFi and their place** through the update. The two records stay where they are.
4. **No settings saved**: the values in [main/config.h](main/config.h) count. A unit that is only updated behaves as before.
5. **The serial keys** `r`, `x`, `?`, `p`. New: `s`.
6. **The projector_ir block** in [main/config.h](main/config.h): not touched, the [projector_ir](projector_ir/README.md) tool rewrites it.

---

## Storage

The last flash sector, `EEPROM`. The two old records stay as they are, two are new. The places are defined once, in [main/storage.h](main/storage.h).

| At | Record | Size |
|---|---|---|
| 0 | WiFi (`KOM1`) | 108 bytes, unchanged |
| 128 | place (`PLC1`) | 52 bytes, unchanged |
| 256 | settings (`SET1`): start, off, weekends, zone name, zone rule | 104 bytes |
| 384 | WiFi to try (`TRY1`), same shape as the WiFi record | 108 bytes |

> [!Warning]
> **Every write erases the whole sector and writes back only the size that was opened.** WiFi and place opened 256 bytes before. One of them left at 256 would delete the new records. So the size (512) is set in [main/storage.h](main/storage.h) and nothing else calls `EEPROM.begin()`.

1. Each record has a magic number and a checksum. A broken one counts as not there.
2. A save puts all records in memory first and writes once.
3. There is no key to forget the settings. A unit that was saved once says "saved on this unit" from then on.

---

## Between page and firmware

```mermaid
sequenceDiagram
  participant P as Phone
  participant L as Lamp
  P->>L: joins the hotspot
  P->>L: the phone's own check, any address
  L-->>P: 302 to the page
  P->>L: GET /
  L-->>P: the page, gzipped
  P->>L: GET /state
  L-->>P: what is saved, the networks found
  loop every 10 s while the page is open
    P->>L: POST /alive
  end
  P->>L: POST /save
  L-->>P: ok, or 400 with the name of the wrong field
  Note over L: one write to flash, then a restart
```

```text
GET  /        the page, gzipped, from flash
GET  /state   what is saved and what was found, JSON
POST /save    everything on both pages, form encoded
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
now        the device's clock, seconds since 1970, UTC
```

1. **The firmware checks everything again.** One wrong field: `400` with the field's name, and nothing is stored. Only a wrong `now` is left out instead, see [The clock from the device](#the-clock-from-the-device).
2. **The page sends the zone's rule** (POSIX), from a table made out of the system's zone files. The firmware does not know zones by name. It reads the rule itself ([main/schedule_core.cpp](main/schedule_core.cpp)), times before midnight included, so every rule of the table works as it is.
3. **Answers are JSON**, so a network name with quotes or an umlaut cannot break the page.

---

## Change the page

The page is built on the computer and sits in the firmware as bytes. Its sources are in [settings_page/](settings_page/):

- [page.html](settings_page/page.html), [page.css](settings_page/page.css), [page.js](settings_page/page.js): the page itself, both tabs.
- [build.py](settings_page/build.py): puts them together with the tables, gzips the result and writes [main/page_data.h](main/page_data.h).
- [zones.py](settings_page/zones.py) and [zones.tsv](settings_page/zones.tsv): the time zones and their rules, from this computer's zone files.
- [cities.py](settings_page/cities.py), [cities.tsv](settings_page/cities.tsv) and [city_names.tsv](settings_page/city_names.tsv): the cities for the sky, from GeoNames.
- [checks.py](settings_page/checks.py): the lamp's limits in Python, the same rules as [main/settings_core.cpp](main/settings_core.cpp).
- [mock.py](settings_page/mock.py): a pretend lamp for the browser.

> [!Important]
> **After every change to the page: build, then flash.** A changed `page.js` alone changes nothing on the lamp.

```bash
cd settings_page
python3 build.py     # writes ../main/page_data.h
cd ..
./flash.sh           # compiles main/ and flashes it
```

Expected from `build.py`:

```text
page: 86581 bytes, gzipped 36455 bytes, written to main/page_data.h
```

1. **The limit is 60000 bytes gzipped.** `build.py` stops above it.
2. **Nothing from outside**: no fonts, no scripts, no images by address. The phone is offline on the hotspot.
3. **A new field** needs four places: the page, `checkSave()` in [main/portal_core.cpp](main/portal_core.cpp), [checks.py](settings_page/checks.py), and the list under [Between page and firmware](#between-page-and-firmware).
4. **Colours come only from the `--can-*` tokens** at the top of [page.css](settings_page/page.css), theme terminal of the CAN design language. `--can-strong` and `--can-line-strong` are written as values: an old browser in a sign-in window may not know `color-mix()`.
5. **Lowercase is written in the source**, never made by CSS. A WiFi name, a city and a time zone keep their case.
6. **The firmware side** is [main/wifi_portal.cpp](main/wifi_portal.cpp) (hotspot, server, the start) with [main/portal_core.cpp](main/portal_core.cpp) (everything that needs no hardware), [main/settings.cpp](main/settings.cpp) with [main/settings_core.cpp](main/settings_core.cpp), and [main/storage.h](main/storage.h).

*The city list is made from [GeoNames](https://www.geonames.org/) data (cities15000), licensed CC BY 4.0.*

---

## Test without a phone

**1. The page in a browser, no lamp:**

```bash
cd settings_page
python3 mock.py --scenario first
```

It serves the page at `http://127.0.0.1:8377/` and answers like the lamp. Every Save is checked with the lamp's limits and printed.

1. **Scenarios**: `found` (saved WiFi in the list), `notfound`, `first` (nothing saved), `failed` (a new WiFi could not be joined), `many` (a long list with odd names), `set` (zone and city saved). `/?s=NAME` in the browser switches too.
2. **`--refuse FIELD`** makes a Save fail on that field, `--dead` never answers, `--scan-seconds N` keeps the lamp away for N seconds after "scan again".
3. **On a phone over USB** (Android): `adb reverse tcp:8377 tcp:8377`, then open `http://localhost:8377/` in the phone's browser.

**2. The real firmware from the computer, no hotspot:**

Set `SETTINGS_TEST_ON_HOME_WIFI` to `1` in [main/config.h](main/config.h) and flash. `s` on serial then serves the same page on the saved WiFi and prints its address:

```text
[wifi] test page at http://192.168.1.236/
```

So `curl` on the computer reaches `/state` and `/save` while the computer stays online.

> [!Warning]
> **Never in a release.** Set it back to `0` and flash again.

**3. The rules on the computer, no hardware:** [tests/settings_host](tests/settings_host), [tests/portal_host](tests/portal_host) and [tests/schedule_host](tests/schedule_host), each with `./run.sh`. They are listed in [tests/README.md](tests/README.md#spikes-in-this-folder).

---

## Still to test

> [!Important]
> **Open as of `2026-12-22`.** None of these blocks daily use on a lamp that is already set up. The first two should pass before a lamp goes to somebody else.

**With a person, a phone or a laptop:**

- [ ] **First setup of a lamp with no WiFi saved.** Power on, the hotspot opens by itself, choose the network, type the password, save. The lamp joins, then light or sleep.
- [ ] **A new WiFi that works**, on a lamp that already has one: it becomes the saved one.
- [ ] **A lamp with no WiFi saved, used without WiFi.** Power on, "save" without choosing a WiFi. Then no second hotspot, and the hours work.
- [ ] **A wrong password typed on the real page.** After joining `komorebi` again the page says "Could not join". *Passed from the computer on the test build, and on the page against `mock.py`, not yet through the hotspot.*
- [ ] **"other network"** with a typed name, and a network without a password.
- [ ] **A city and a time zone picked by hand on the phone.** *A place set through `/save` from the computer worked. The two search boxes were only used against `mock.py`.*
- [ ] **Android after the hotspot came back.** Once it said "komorebi has no internet access" in place of "Sign in to Wi-Fi network". *Seen once, after the old "Scan again" that dropped the hotspot. Not seen since.*

**With a projector:**

- [ ] **Plugged in during the on hours**: the lamp sends Power by itself once it knows the time.
- [ ] **First setup in the evening**: the projector comes on after the Save.
- [ ] **15 minutes without a picture**, on each kind of projector we use. *About 90 seconds were fine on one YG300.*

**On the lamp alone:**

- [ ] **A hold exactly while the off is on its way.** *In the code, the moment was not hit in the test.*
- [ ] **A power-on with the saved WiFi out of reach.** The hotspot opens, closes after 3 minutes, and the saved WiFi is tried once more, which can take 15 seconds. The watchdog must be off by then, or it restarts the unit in the middle of the join. *In the code ([Safeguards](#safeguards), point 2), never run on the lamp. To try: switch the router off, plug the lamp in, wait.*
- [ ] **A sigh without WiFi**: no hotspot, no 3 minutes of dark. *Covered on the computer only.*
- [ ] **The clock over days without WiFi**: how far it moves.
- [ ] **Hours past midnight, "on all day", and a skipped weekend**, on the lamp over real days. *Covered on the computer only.*

---

## Tested

All on `2026-12-22`, on one Pico 2 W over USB, with a Pixel 8 and one YG300.

**On the computer:**

- [x] Records, times, zone names and all 94 zone rules of the Mac's 599 zones: `tests/settings_host`, 2806 checks.
- [x] What a start does, every field of `/save` with wrong, empty and too long values, network names with quotes, umlauts and emoji, the JSON, when the hotspot closes: `tests/portal_host`, 11217 checks.
- [x] The device's clock in a save with real, wrong and too long values, and what a start does when the clock is known. *Part of the same `tests/portal_host`.*
- [x] The zone rules against the Mac's own table for every half hour of 2027, the window, the marks, the button: `tests/schedule_host`, 5302 checks. Havana and Cuba are left out: the Mac's table disagrees with the rule in its own file.
- [x] The page against `mock.py`, every WiFi case, at phone width.

**On the Pico, from the computer (test build):**

- [x] The update keeps WiFi and place. A save of the settings leaves them as they are, byte by byte.
- [x] The page, `/state`, the redirect for the phones' checks.
- [x] Wrong values are refused with the field's name, nothing is stored.
- [x] A good save is there after the restart.
- [x] A WiFi that does not exist: dropped, the old one stays, the page names it, the times are saved.
- [x] New hours around now: a resting lamp starts and sends Power. The old hours again: Power off, resting.
- [x] `s` while running by hand, then closed: back to the run by hand, dials restored, no IR.
- [x] The keys `r`, `x`, `?`, `s`.
- [x] With the watchdog on: the page, "Scan again" and 20 seconds of nothing, no restart.
- [x] A save of 2 MB: refused, the unit keeps answering. A sender of one byte every 2 seconds: the watchdog restarts the unit, resting again.

**With the real button, the phone and the projector:**

- [x] Unplug and replug: a fresh start, outside the hours, resting, no IR.
- [x] `r`: Power, then the input keys. The projector came on and showed the light.
- [x] Hold 3 s with the light on: the light breathes out, the hotspot opens, the phone shows the sign-in, the page opens, Save, the light is back.
- [x] Hold 3 s asleep: the hotspot with no light and no IR. Nobody on it: closed after 3 minutes, resting again.
- [x] "Scan again": the hotspot stays up, the page stays open, "Found 9 networks."
- [x] The same with the watchdog on, on the real hotspot: the page, "Scan again", "Close without saving", resting again.

**The CAN look (the labels are lowercase from here on):**

- [x] Built: 36455 bytes gzipped, the limit is 60000.
- [x] Against `mock.py`, at phone width and in a 900 px window: both pages, first setup, a WiFi that could not be joined, a change (amber, "not saved"), "saved". Dark also with the device set to light.
- [x] On the Pixel over the real hotspot: the sign-in opens the page, both pages, "scan again" ("Found 9 networks.", the dot stays green), "save" with nothing changed: "saved", and the light is back.
- [x] **The amber dot and "not saved"** after a change, on the real page over the hotspot.
- [x] A fresh reviewer read the change against CAN's rules. Fixed after it: the two mixed colours as values, the dot no longer green when the page shows something the lamp does not have, names for screen readers, the edge of an empty box.

**On the second unit, the one that shows Beijing's sky:**

- [x] The update keeps its WiFi and its place. `r`: it joined the WiFi, fetched Beijing's sky, and Power and the input keys went out. `x`: Power, resting again.
- [x] The update to the CAN look keeps its WiFi, its place and the hours saved on it.
- [x] **From a Mac** on the hotspot: a hold of 3 seconds opens the hotspot, the Mac joins it and the page works.
- [x] **The clock from the phone**, with the Pixel over the real hotspot, the saved WiFi out of reach: after "save" the lamp logged the phone's time, equal to the Mac's clock to the second. Its own timer had been 10 seconds off and was right afterwards. The lamp rested by that clock.
- [x] **The clock from a Mac**, over the real hotspot: after "scan again" and "save" the lamp logged the Mac's time. Its own timer had been 9 seconds off, from a flash, and was right afterwards. The changed off time was saved with it.

---

## Later, not now

- **Next: a reset button on GP9** (pin 12, to ground on pin 13, no resistor, like "surprise me"). Held for 5 seconds, with the lamp awake or asleep: the light breathes out, the lamp forgets its WiFi, hours, weekends, time zone and sky place, and restarts as a new lamp with the hotspot open. A short touch does nothing. It has no other job: the clock decides when the light runs. *Decided on `2026-12-22`. The button gets soldered later, the code comes with it. To test the pin: a wire from pin 12 to pin 13.*
- **A fixed size limit before a body is read.** Not needed today, see [Safeguards](#safeguards). The check is written (`judgeHead()` in [main/portal_core.cpp](main/portal_core.cpp)) and not wired in: the core's server has no place for it.
