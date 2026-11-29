// SPIKE: current draw of the Pico 2 W in each resting state the evening
// schedule could use (evening_schedule/README.md). Read a USB power meter
// between the computer and the Pico while it runs. No DVI, no projector.
//
// One automatic run, phases of 40 s each, every phase announced on serial:
//   1  awake, 150 MHz, WiFi off, doing nothing
//   2  light rest: 48 MHz, WiFi off, a light reading every 10 s
//   3  WiFi joined, 150 MHz, idle
//   4  deep sleep (Pstate), USB drops, wakes by itself after 40 s
//   then: done, awake at 150 MHz. 'r' = run again.
// "Running" (komorebi with DVI and WiFi) is measured with the main sketch.
// Serial 115200. BH1750 on GP2 / GP3 (Wire1). WiFi: the network the main
// sketch's portal saved.
#include <WiFi.h>
#include <EEPROM.h>
#include <Wire.h>
#include "pico/low_power.h"
#include "pico/aon_timer.h"
#include "hardware/powman.h"
#include "hardware/watchdog.h"
#include "hardware/clocks.h"

#define PHASE_MS  40000
#define MAGIC     0x90E40000u    // scratch[0]: MAGIC | step

struct Creds { uint32_t magic; char ssid[33]; char pass[65]; uint32_t check; };
static uint32_t credsChecksum(const void* rec) {   // void*: see sleep_spike
  uint32_t h = 2166136261u; const uint8_t* p = (const uint8_t*)rec;
  for (size_t i = 0; i < offsetof(Creds, check); i++) h = (h ^ p[i]) * 16777619u;
  return h;
}

static void phase(int n, const char* what) {
  Serial.printf("\n[power] ===== phase %d: %s, %d s. Read the meter now. =====\n", n, what, PHASE_MS / 1000);
}

static float readLux() {
  Wire1.setSDA(2); Wire1.setSCL(3); Wire1.begin();
  Wire1.beginTransmission(0x23); Wire1.write(0x01);
  if (Wire1.endTransmission() != 0) { Wire1.end(); return -1; }
  Wire1.beginTransmission(0x23); Wire1.write(0x20); Wire1.endTransmission();
  delay(180);
  float lux = -1;
  if (Wire1.requestFrom(0x23, 2) == 2) { uint16_t raw = (Wire1.read() << 8) | Wire1.read(); lux = raw / 1.2f; }
  Wire1.end();
  return lux;
}

void setup() {
  Serial.begin(115200);
  for (uint32_t t = millis(); !Serial && millis() - t < 6000;) delay(10);
  bool woke = (powman_hw->scratch[0] & 0xFFFF0000u) == MAGIC && (powman_hw->scratch[0] & 0xFF) == 4;
  powman_hw->scratch[0] = 0;
  if (woke) {
    Serial.println("\n[power] ===== woke from deep sleep. Done: awake at 150 MHz, WiFi off. 'r' = run again. =====");
    return;
  }
  Serial.println("\n[power] ===== power spike: starts in 5 s =====");
  delay(5000);

  phase(1, "awake, 150 MHz, WiFi off, doing nothing");
  delay(PHASE_MS);

  phase(2, "light rest, 48 MHz, WiFi off, light read every 10 s");
  Serial.flush();
  set_sys_clock_khz(48000, true);
  for (uint32_t t = millis(); millis() - t < PHASE_MS;) {
    Serial.printf("[power] light %.1f lx\n", readLux());
    delay(10000 - 180);
  }
  set_sys_clock_khz(150000, true);

  phase(3, "WiFi joined, 150 MHz, idle");
  EEPROM.begin(256);
  Creds c; EEPROM.get(0, c);
  if (c.magic == 0x4B4F4D31 && c.check == credsChecksum(&c) && c.ssid[0]) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(c.ssid, c.pass[0] ? c.pass : nullptr);
    for (uint32_t t = millis(); !WiFi.connected() && millis() - t < 15000;) delay(50);
    Serial.printf("[power] WiFi %s\n", WiFi.connected() ? "joined" : "did NOT join");
  } else {
    Serial.println("[power] no saved WiFi network, phase 3 is the same as phase 1");
  }
  delay(PHASE_MS);
  WiFi.disconnect(); WiFi.mode(WIFI_OFF);

  phase(4, "deep sleep (Pstate), USB drops, wakes by itself");
  Serial.flush(); delay(300);
  struct timespec zero = { 0, 0 };
  aon_timer_start(&zero);
  powman_hw->scratch[0] = MAGIC | 4;
  int rc = low_power_pstate_until_aon_timer(aon_timer_make_timeout_time_ms(PHASE_MS), nullptr, nullptr);
  powman_hw->scratch[0] = 0;
  Serial.printf("[power] deep sleep did not start, error %d\n", rc);
}

void loop() {
  if (Serial.available() && Serial.read() == 'r') {
    Serial.println("[power] new run"); Serial.flush(); delay(200);
    watchdog_reboot(0, 0, 10);
    for (;;) {}
  }
}
