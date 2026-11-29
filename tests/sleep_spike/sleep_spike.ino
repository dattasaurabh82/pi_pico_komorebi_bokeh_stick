// SPIKE: can the Pico 2 W rest, sleep and keep time the way the evening
// schedule needs (evening_schedule/README.md)? No DVI, no projector.
// One automatic run, about 4 minutes, no keys needed:
//
//   0  start report, BH1750 reading, WiFi + NTP, local time and weekday,
//      the always-on (AON) timer set from NTP
//   0  light rest: WiFi off, clock down to 48 MHz, a light reading every 10 s,
//      meanwhile the AON timer runs on the low-power oscillator (LPOSC):
//      30 s as is, 30 s corrected to its measured speed
//   1  after a watchdog restart: do the scratch registers and the AON timer survive?
//   2-4  three deep sleeps (Pstate) of 20 s, woken by the AON timer,
//      a light reading after each wake. USB drops during each sleep.
//   5  NTP again: how far the AON timer drifted over restart and sleeps,
//      then a summary every 15 s
//
// Progress and results live in the power manager's scratch registers 0-5
// (the SDK uses 6 and 7 for Pstate; the Arduino core uses none).
// A power-on clears them and starts a new run. Serial 115200.
// At the start: 'x' within 5 s = stay idle (to flash something else).
// After the run: 'r' = run again.
//
// Wiring: BH1750 as in tests/bh1750_spike (SDA GP2, SCL GP3, Wire1).
// WiFi: the network the main sketch's portal saved (same EEPROM record).
#include <WiFi.h>
#include <EEPROM.h>
#include <Wire.h>
#include <time.h>
#include "pico/low_power.h"
#include "pico/aon_timer.h"
#include "hardware/powman.h"
#include "hardware/watchdog.h"
#include "hardware/clocks.h"

#define PIN_BH_SDA   2
#define PIN_BH_SCL   3
#define BH_ADDR      0x23
#define SLEEP_MS     20000
#define SLEEPS       3
#define LPOSC_TEST_MS 30000
#define TZ_BERLIN    "CET-1CEST,M3.5.0,M10.5.0/3"

// scratch[0]: MAGIC | flags << 8 | step
#define MAGIC        0x5EE70000u
#define S_STEP       (powman_hw->scratch[0] & 0xFF)
#define F_WD_SCRATCH (1u << 8)    // scratch survived the watchdog restart
#define F_WD_AON     (1u << 9)    // AON timer kept running across it
#define F_WAKE1      (1u << 10)   // wake 1..3 seen as a Pstate wake
#define F_NTP0       (1u << 13)   // NTP worked at the start
#define F_NTP1       (1u << 14)   // NTP worked at the end
#define F_REST_USB   (1u << 15)   // USB answered during the light rest
// scratch[1]: AON ms (low 32 bits) just before the last restart / sleep
// scratch[2]: LPOSC error as is, ppm (int32)
// scratch[3]: measured LPOSC Hz (also used by Pstate, see below)
// scratch[4]: LPOSC error after correction, ppm (int32)
// scratch[5]: AON-measured length of sleeps 1..3, 100 ms units, 10 bits each

// Pstate switches the AON timer to the LPOSC and asks this function for the
// LPOSC's real speed (weak in the SDK). We answer with our measurement.
extern "C" uint32_t powman_timer_get_lposc_calib_freq(void) {
  return powman_hw->scratch[3];
}

struct Creds { uint32_t magic; char ssid[33]; char pass[65]; uint32_t check; };
// void* so the Arduino prototype generator does not trip over the struct
static uint32_t credsChecksum(const void* rec) {
  uint32_t h = 2166136261u; const uint8_t* p = (const uint8_t*)rec;
  for (size_t i = 0; i < offsetof(Creds, check); i++) h = (h ^ p[i]) * 16777619u;
  return h;
}

static int64_t lastDriftMs = 0;   // step 5 result, RAM only (no restart after it)

static uint32_t aonMs32() { return (uint32_t)powman_timer_get_ms(); }
static void setStep(uint8_t s) { powman_hw->scratch[0] = MAGIC | (powman_hw->scratch[0] & 0xFF00) | s; }
static void setFlag(uint32_t f) { powman_hw->scratch[0] |= f; }
static bool flag(uint32_t f) { return powman_hw->scratch[0] & f; }

static void waitSerial(uint32_t ms) { for (uint32_t t = millis(); !Serial && millis() - t < ms;) delay(10); }

static void resetReport() {
  uint32_t r = powman_hw->chip_reset;
  static const char* NAMES[] = { "unknown", "power-on", "run pin", "soft reboot",
                                 "watchdog", "debug", "glitch", "brownout" };
  Serial.printf("[sleep] reset reason (core): %s, chip_reset 0x%08lx:%s%s%s%s%s\n",
                NAMES[rp2040.getResetReason()], (unsigned long)r,
                (r & POWMAN_CHIP_RESET_HAD_POR_BITS) ? " POR" : "",
                (r & POWMAN_CHIP_RESET_HAD_SWCORE_PD_BITS) ? " PSTATE_WAKE" : "",
                (r & POWMAN_CHIP_RESET_HAD_WATCHDOG_RESET_SWCORE_BITS) ? " WATCHDOG_SWCORE" : "",
                (r & POWMAN_CHIP_RESET_HAD_WATCHDOG_RESET_POWMAN_BITS) ? " WATCHDOG_POWMAN" : "",
                (r & POWMAN_CHIP_RESET_HAD_RUN_LOW_BITS) ? " RUN_PIN" : "");
  Serial.printf("[sleep] scratch 0-5: %08lx %08lx %08lx %08lx %08lx %08lx\n",
                (unsigned long)powman_hw->scratch[0], (unsigned long)powman_hw->scratch[1],
                (unsigned long)powman_hw->scratch[2], (unsigned long)powman_hw->scratch[3],
                (unsigned long)powman_hw->scratch[4], (unsigned long)powman_hw->scratch[5]);
  Serial.printf("[sleep] AON timer: %s, %llu ms\n", aon_timer_is_running() ? "running" : "STOPPED",
                (unsigned long long)powman_timer_get_ms());
}

// One-time high-resolution reading; the sensor powers itself down after it.
static float readLux(uint32_t* tookMs) {
  uint32_t t0 = millis();
  Wire1.setSDA(PIN_BH_SDA); Wire1.setSCL(PIN_BH_SCL);
  Wire1.begin();
  Wire1.beginTransmission(BH_ADDR); Wire1.write(0x01);            // power on
  if (Wire1.endTransmission() != 0) { Wire1.end(); *tookMs = millis() - t0; return -1; }
  Wire1.beginTransmission(BH_ADDR); Wire1.write(0x20); Wire1.endTransmission();  // one-time H-res
  delay(180);
  float lux = -1;
  if (Wire1.requestFrom(BH_ADDR, 2) == 2) { uint16_t raw = (Wire1.read() << 8) | Wire1.read(); lux = raw / 1.2f; }
  Wire1.end();
  *tookMs = millis() - t0;
  return lux;
}
static void luxLine(const char* when) {
  uint32_t took; float lux = readLux(&took);
  if (lux < 0) Serial.printf("[sleep] light %s: BH1750 not answering (%lu ms)\n", when, (unsigned long)took);
  else         Serial.printf("[sleep] light %s: %.1f lx (%lu ms from power-up to value)\n", when, lux, (unsigned long)took);
}

// Join the saved network, get NTP. Returns UTC epoch ms, 0 on failure.
static uint64_t ntpNow(const char* when) {
  EEPROM.begin(256);
  Creds c; EEPROM.get(0, c);
  if (!(c.magic == 0x4B4F4D31 && c.check == credsChecksum(&c) && c.ssid[0])) {
    Serial.printf("[sleep] %s: no saved WiFi network (main sketch portal never saved one)\n", when);
    return 0;
  }
  uint32_t t0 = millis();
  WiFi.mode(WIFI_STA);
  WiFi.setTimeout(7500);
  WiFi.begin(c.ssid, c.pass[0] ? c.pass : nullptr);
  while (!WiFi.connected() && millis() - t0 < 15000) delay(50);
  uint32_t tJoin = millis() - t0;
  if (!WiFi.connected()) { Serial.printf("[sleep] %s: WiFi '%s' did not join in %lu ms\n", when, c.ssid, (unsigned long)tJoin); return 0; }
  NTP.begin("pool.ntp.org", "time.google.com");
  NTP.waitSet(10000);
  uint32_t tAll = millis() - t0;
  struct timeval tv; gettimeofday(&tv, nullptr);
  if (tv.tv_sec < 1600000000) { Serial.printf("[sleep] %s: WiFi up in %lu ms, NTP failed\n", when, (unsigned long)tJoin); return 0; }
  uint64_t ms = (uint64_t)tv.tv_sec * 1000 + tv.tv_usec / 1000;
  setenv("TZ", TZ_BERLIN, 1); tzset();
  time_t s = tv.tv_sec; struct tm lt; localtime_r(&s, &lt);
  static const char* WD[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
  Serial.printf("[sleep] %s: WiFi joined in %lu ms, NTP set after %lu ms in all\n", when, (unsigned long)tJoin, (unsigned long)tAll);
  Serial.printf("[sleep] %s: local time %04d-%02d-%02d %02d:%02d:%02d %s, %s (%s)\n", when,
                lt.tm_year + 1900, lt.tm_mon + 1, lt.tm_mday, lt.tm_hour, lt.tm_min, lt.tm_sec,
                lt.tm_isdst ? "CEST" : "CET", WD[lt.tm_wday], (lt.tm_wday == 0 || lt.tm_wday == 6) ? "weekend" : "weekday");
  WiFi.disconnect(); WiFi.mode(WIFI_OFF);
  return ms;
}

// AON on the LPOSC against the crystal for LPOSC_TEST_MS. Returns error in ppm.
static int32_t lposcRun(uint32_t hz, uint32_t* measuredHz) {
  powman_timer_set_1khz_tick_source_lposc_with_hz(hz);
  uint64_t a0 = powman_timer_get_ms(), u0 = time_us_64();
  uint32_t nextLux = millis();
  while (time_us_64() - u0 < (uint64_t)LPOSC_TEST_MS * 1000) {
    if ((int32_t)(millis() - nextLux) >= 0) { luxLine("(light rest)"); if (Serial) setFlag(F_REST_USB); nextLux += 10000; }
    delay(20);
  }
  double aon = (double)(powman_timer_get_ms() - a0), real = (time_us_64() - u0) / 1000.0;
  *measuredHz = (uint32_t)(hz * aon / real + 0.5);
  return (int32_t)((aon - real) / real * 1e6);
}

static void goSleep(uint8_t nextStep) {
  setStep(nextStep);
  powman_hw->scratch[1] = aonMs32();
  Serial.printf("[sleep] deep sleep (Pstate) for %d s now, USB drops\n", SLEEP_MS / 1000);
  Serial.flush(); delay(300);
  int rc = low_power_pstate_until_aon_timer(aon_timer_make_timeout_time_ms(SLEEP_MS), nullptr, nullptr);
  Serial.printf("[sleep] Pstate did not start, error %d\n", rc);   // only reached on failure
}

static void summary() {
  uint32_t f = powman_hw->scratch[0], s5 = powman_hw->scratch[5];
  int32_t raw = (int32_t)powman_hw->scratch[2], cal = (int32_t)powman_hw->scratch[4];
  Serial.println("[sleep] ===== summary =====");
  Serial.printf("[sleep] %-4s NTP at the start\n", (f & F_NTP0) ? "ok" : "FAIL");
  Serial.printf("[sleep] %-4s USB alive during light rest (48 MHz, WiFi off)\n", (f & F_REST_USB) ? "ok" : "FAIL");
  Serial.printf("[sleep] info LPOSC as is: %+ld ppm = %+.1f s per hour; measured %lu Hz\n",
                (long)raw, raw * 3600e-6, (unsigned long)powman_hw->scratch[3]);
  Serial.printf("[sleep] info LPOSC corrected: %+ld ppm = %+.1f s per hour\n", (long)cal, cal * 3600e-6);
  Serial.printf("[sleep] %-4s scratch registers survive a watchdog restart\n", (f & F_WD_SCRATCH) ? "ok" : "FAIL");
  Serial.printf("[sleep] %-4s AON timer keeps running across a watchdog restart\n", (f & F_WD_AON) ? "ok" : "FAIL");
  for (int i = 0; i < SLEEPS; i++)
    Serial.printf("[sleep] %-4s deep sleep %d woke by itself (AON says %.1f s incl. boot)\n",
                  (f & (F_WAKE1 << i)) ? "ok" : "FAIL", i + 1, ((s5 >> (10 * i)) & 0x3FF) / 10.0);
  Serial.printf("[sleep] %-4s NTP at the end\n", (f & F_NTP1) ? "ok" : "FAIL");
  if (f & F_NTP0 && f & F_NTP1)
    Serial.printf("[sleep] info AON timer vs NTP after restart + %d sleeps: %+lld ms\n", SLEEPS, (long long)lastDriftMs);
  Serial.println("[sleep] 'r' = run again");
}

void setup() {
  Serial.begin(115200);
  bool running = (powman_hw->scratch[0] & 0xFFFF0000u) == MAGIC;
  uint8_t step = running ? S_STEP : 0;

  if (!running) {                                     // a new run (power-on or 'r')
    waitSerial(8000);
    Serial.println("\n[sleep] ===== sleep spike: new run, starts in 5 s ('x' = stay idle) =====");
    for (uint32_t t = millis(); millis() - t < 5000;) {
      if (Serial.available() && Serial.read() == 'x') { Serial.println("[sleep] idle. Flash something else, or 'r'."); setStep(99); return; }
      delay(10);
    }
    for (int i = 0; i < 6; i++) powman_hw->scratch[i] = 0;
    powman_hw->scratch[0] = MAGIC;
    resetReport();
    luxLine("at start");
    uint64_t now = ntpNow("start");
    struct timespec ts = { (time_t)(now / 1000), (long)(now % 1000) * 1000000L };
    if (now) setFlag(F_NTP0);
    aon_timer_start(&ts);                             // on the crystal; epoch 0 if NTP failed
    Serial.printf("[sleep] AON timer set to %llu ms\n", (unsigned long long)powman_timer_get_ms());

    Serial.println("[sleep] light rest: clock 150 -> 48 MHz, WiFi off; AON timer on the LPOSC for 2 x 30 s");
    Serial.flush();
    set_sys_clock_khz(48000, true);
    uint64_t a0 = powman_timer_get_ms(), u0 = time_us_64();
    uint32_t hz;
    int32_t raw = lposcRun(32768, &hz);
    powman_hw->scratch[2] = (uint32_t)raw;
    powman_hw->scratch[3] = hz;
    Serial.printf("[sleep] LPOSC as is (32768 Hz assumed): %+ld ppm, measured %lu Hz\n", (long)raw, (unsigned long)hz);
    uint32_t hz2;
    int32_t cal = lposcRun(hz, &hz2);
    powman_hw->scratch[4] = (uint32_t)cal;
    Serial.printf("[sleep] LPOSC corrected to %lu Hz: %+ld ppm\n", (unsigned long)hz, (long)cal);
    // back on the crystal, and undo what the LPOSC runs added or lost
    powman_timer_set_1khz_tick_source_xosc();
    powman_timer_set_ms(a0 + (time_us_64() - u0) / 1000);
    set_sys_clock_khz(150000, true);
    Serial.printf("[sleep] clock back to %lu MHz, AON back on the crystal\n", (unsigned long)(clock_get_hz(clk_sys) / 1000000));

    setStep(1);
    powman_hw->scratch[1] = aonMs32();
    Serial.println("[sleep] watchdog restart now");
    Serial.flush(); delay(300);
    watchdog_reboot(0, 0, 10);
    for (;;) {}
  }

  waitSerial(4000);
  if (step == 99) { Serial.println("[sleep] idle. 'r' = run."); return; }
  Serial.printf("\n[sleep] ----- step %u -----\n", step);
  resetReport();

  if (step == 1) {                                    // after the watchdog restart
    setFlag(F_WD_SCRATCH);                            // the MAGIC got us here
    uint32_t gap = aonMs32() - powman_hw->scratch[1];
    if (aon_timer_is_running() && gap < 10000) setFlag(F_WD_AON);
    Serial.printf("[sleep] watchdog restart: scratch kept, AON %s, %lu ms since before the restart\n",
                  aon_timer_is_running() ? "running" : "STOPPED", (unsigned long)gap);
    goSleep(2);
    return;
  }

  if (step >= 2 && step < 2 + SLEEPS) {               // after deep sleep 1..3
    int i = step - 2;
    uint32_t took = aonMs32() - powman_hw->scratch[1];
    if (powman_hw->chip_reset & POWMAN_CHIP_RESET_HAD_SWCORE_PD_BITS) setFlag(F_WAKE1 << i);
    uint32_t u = took / 100 > 1023 ? 1023 : took / 100;
    powman_hw->scratch[5] |= u << (10 * i);
    Serial.printf("[sleep] woke from deep sleep %d, AON says %lu ms since going to sleep\n", i + 1, (unsigned long)took);
    luxLine("after wake");
    if (i + 1 < SLEEPS) { goSleep(step + 1); return; }
    setStep(5);
  }

  if (S_STEP == 5) {
    uint64_t now = ntpNow("end");
    if (now) {
      setFlag(F_NTP1);
      lastDriftMs = (int64_t)powman_timer_get_ms() - (int64_t)now;
    }
    setStep(6);
  }
  summary();
}

void loop() {
  static uint32_t last = millis();
  if (S_STEP == 6 && millis() - last > 15000) { last = millis(); summary(); }
  if (Serial.available() && Serial.read() == 'r') {
    powman_hw->scratch[0] = 0;
    Serial.println("[sleep] new run"); Serial.flush(); delay(200);
    watchdog_reboot(0, 0, 10);
    for (;;) {}
  }
}
