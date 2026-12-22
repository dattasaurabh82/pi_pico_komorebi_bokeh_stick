# Sky place: which sky a unit shows

Every unit answers a sky: its sun, its weather, its season. By default that is the sky above the network the unit is on. A unit can be given another place instead, so two units side by side in Berlin can answer Berlin and Beijing.

Built and tested on one AliExpress unit, `2026-12-17`.

> [!Note]
> **Since `2026-12-22` the place can also be chosen on the lamp's [settings page](settings_page.md#the-lamp-page)**, from a list of 1094 cities, with no computer. The serial way below stays, for any place that is not in the list.

## Contents

- [Limits, read these first](#limits-read-these-first)
- [Two settings, kept apart](#two-settings-kept-apart)
- [Setting the place](#setting-the-place)
- [What happens after p](#what-happens-after-p)
- [Where the place comes from](#where-the-place-comes-from)
- [Settings in config.h](#settings-in-configh)
- [Log lines](#log-lines)
- [What changed in main/](#what-changed-in-main)
- [Tests](#tests)
- [Later, not now](#later-not-now)

---

## Limits, read these first

> [!Warning]
> **A typo can land in a real place.** `p Bejing` is a village in Indonesia. The unit prints the city and the country it found. Check it once with `?`.

> [!Important]
> **Setting a place restarts the unit.** About 15 to 20 seconds dark while it runs. The projector stays on.

1. **A city name has 16 letters at most.** For a longer one use coordinates.
2. **A label given with coordinates is cut to 8 letters.** It is only a label.
3. **Latin spelling only.** `p Beijing` works, the same name in Chinese script finds nothing. A name with an umlaut works and comes back in English (`München` as Munich).
4. **A name that exists more than once gives the biggest city.** `p Springfield` is the one in Missouri. Add the country: `p Portland, US`.
5. **A city needs WiFi to be looked up.** Without WiFi the old place stays. Coordinates need no lookup.
6. **Type `p` first.** Without it the letters `r` and `x` inside a name act as keys.
7. **On and off do not follow the place.** They go by the clock of where the unit stands, see below.
8. **Not tested: a unit that stands in China.** We could not check what a network there reaches.

---

## Two settings, kept apart

1. **Where the unit stands** decides when it switches on and off. That is the schedule's clock: the time zone and the times saved on the [settings page](settings_page.md#the-lamp-page), or `SCHEDULE_TIMEZONE` in [main/config.h](main/config.h) with the start and off time next to it when nothing is saved ([evening_schedule.md](evening_schedule.md)).
2. **Which sky it shows** decides the light while it is on: the sun's height, the weather, the season. That is the place of this document.

Neither knows about the other. A unit in Berlin that shows Beijing is on from 16:00 to 21:00 Berlin time and shows what Beijing's sky is doing at that moment.

Three units, the same build on all:

| Unit | Stands in | Clock | Place |
|---|---|---|---|
| A | Berlin | Berlin | nothing set: Berlin, from the network |
| B | Berlin | Berlin | `p Beijing` |
| C | Beijing | China, one line in its `config.h` | `p Berlin` |

> [!Note]
> **During a Berlin evening it is night in Beijing, all year.** At 16:00 to 21:00 Berlin time the sun there is 16 to 73 degrees under the horizon. In winter Berlin is dark then too, so the two units differ only by wind and cloud. In summer they differ a lot.

We kept the clock as a rule in `config.h` and did not let the unit find it from the network: the rule is exact through summer time and works while the unit rests without WiFi. Found from the network, it would be an hour off for one start on the two summer-time nights, and wrong behind a VPN.

---

## Setting the place

Over the USB serial port, 115200, in the Arduino IDE's serial monitor. `p`, the place, Enter.

```text
p Beijing                     a city
p Portland, US                a city and a country, two letters
p 39.9042 116.4074 Beijing    latitude, longitude, a label
p auto                        forget it: the unit goes by the network again
?                             shows the place and where it comes from
```

1. **It works while resting and while running.**
2. **It is stored on the unit**, next to the WiFi network. It stays through a reflash and a power cut.
3. **One build for every unit.** The place is not in the build.

---

## What happens after p

The lookup needs WiFi, and WiFi is only on during a start. Flash is only written before the video starts (main README, "Two hard-won facts"). So the unit keeps what was typed and restarts.

1. **While running**: the light breathes out like a sigh, the Pico restarts, the projector stays on and gets no IR. A run by hand goes on after it.
2. **While resting**: the Pico starts only for the lookup, then rests again. No IR, no picture.
3. **During the start**: WiFi, then the city is looked up at Open-Meteo's geocoding service (no key, plain HTTP, like the weather). The coordinates, the name and the country are stored on the unit.
4. **Then as always**: NTP, the weather for that place, the video.
5. **Not found, or no WiFi**: the unit says so and keeps its old place.

---

## Where the place comes from

In this order:

1. **Stored on this unit**, set with `p`.
2. **Fixed in `config.h`**, when `SKY_PLACE_FIXED` is true: one place for every unit of that build.
3. **The network**: ip-api.com answers with the city of the network's public address. This is how it was before, and still is when nothing is set.

With a place given, ip-api is not asked at all. And a unit with a stored place and no WiFi still knows where the sun stands, from the place and the clock; only the weather is missing.

---

## Settings in config.h

```cpp
// ---------- Sky place: which sky the piece shows (sky_place.md) ----------
constexpr bool        SKY_PLACE_FIXED = false;      // false: as before, the network decides
constexpr float       SKY_PLACE_LAT   = 52.5200f;   // used when SKY_PLACE_FIXED is true
constexpr float       SKY_PLACE_LON   = 13.4050f;
constexpr const char* SKY_PLACE_NAME  = "Berlin";
constexpr const char* SKY_GEOCODE_HOST = "geocoding-api.open-meteo.com";
constexpr const char* SKY_GEOCODE_PATH = "/v1/search";
```

The block sits outside the part that [projector_ir](projector_ir/README.md) writes. That tool builds from a copy of `main/`, so its builds carry the place code too.

---

## Log lines

New lines start with `[place]`. From the test run:

```text
[place] asked: Beijing. Looked up at the next start
[sched] p: restart to take the place. The light breathes out, the projector stays on
[place] found and stored on this unit: Beijing, CN  39.908, 116.397 (looked up)
[place] the sky of: Beijing, CN  39.908, 116.397 (stored on this unit)
[sky] place given (Beijing): the network is not asked for it
[sky]   time     2026-12-17 11:45 local (UTC+8), day 351 of year
[sched] clock: 2026-12-17 04:45:54 CET, Thursday (from NTP; the always-on timer was +18 ms off)
```

The last two lines are the two settings side by side: the sky's time is Beijing's, the schedule's clock is where the unit stands.

```text
[place] 'Xyzzyqqq' was not found. The place stays as it was
[place] refused: the name is longer than 16 letters. Use coordinates: p <latitude> <longitude> <label>
[place] forgotten: no place stored on this unit
[place] no place set: the network decides (ip-api)
```

---

## What changed in main/

1. **New `place.h` / `place.cpp`**: reads the text after `p`, keeps it for the next start in the power manager's scratch registers 1 to 5 (the schedule has 0), looks a city up, stores the place in the EEPROM area behind the WiFi record, hands it to the sky layer.
2. **`sky.h` / `sky.cpp`**: `setPlace()`. With a place given, `bootSync()` skips ip-api.
3. **`schedule.cpp`**: the key reader takes a line after `p`. `?` prints the place. While resting, a waiting place lets the start through for the lookup.
4. **`main.ino`**: `place::boot()` after WiFi and before the sky's fetches; a place set while running restarts through the sigh.
5. **`config.h`**: the block above.
6. **Unchanged**: the weather fetch, the sun calculation, the model, the schedule's times and clock, the projector keys.

---

## Tests

On one AliExpress unit over serial, `2026-12-17`, 04:43 to 04:50. The projector was attached; the picture was not looked at.

- [x] **`?` with nothing set**: "no place set: the network decides".
- [x] **`p Beijing` while resting**: lookup start, found (Beijing, CN 39.908, 116.397), stored, resting again, no IR.
- [x] **`r` after that**: the sky lines show Beijing, 11:44 local, UTC+8, sun 26.5 degrees up, while the schedule's clock says 04:44 CET.
- [x] **`p New York` while running**: restart, found, the run by hand goes on, "not a power-on: no IR".
- [x] **`p 39.9042 116.4074 Beijing`**: stored without a lookup.
- [x] **`p Xyzzyqqq`**: not found, the place stays.
- [x] **`p Portland, US`**: Portland, US 45.523, -122.676.
- [x] **A name of 25 letters, and `p` alone**: refused with a hint, no restart.
- [x] **`p auto`**: forgotten, ip-api asked again, Berlin from the network.
- [x] **Reflash with a place stored**: the place is still there.
- [x] **Power off and on with a place stored**: the place is still there.
- [ ] **Two units side by side**, one Berlin and one Beijing, and the difference on the wall.
- [ ] **A lookup without WiFi.**
- [ ] **`SKY_PLACE_FIXED` true**: compiled, not run.

---

## Later, not now

- **The clock from the network**, for a unit that travels, if the hour's slip on the summer-time nights is acceptable.
- **A place field in the WiFi setup page**, for setting it without a computer.
- **Names in other scripts.**
