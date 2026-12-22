// pi_pico_komorebi — main.ino: thin orchestrator only.
// All tuning lives in config.h; behavior in engine/render/controls/params.
//
// Hardware: Pico 2 W + Pico DVI Sock (pico_sock_cfg, GP12-19).
//   GP7 (pin 10): "surprise me" button, to GND (pin 8 or 13).
//   GP6/8/5 (pins 9/11/7): KY-040 encoder DT/CLK/SW, GND at pin 38, VCC 3V3.
//   GP21 (pin 27): IR LED to the projector, wakes it at power-on and, if
//   needed, switches it to HDMI (projector.h, keys in config.h).
// WiFi: on boot, join the stored network or open the "komorebi" AP portal
//   (wifi_portal.h). Everything WiFi that writes flash happens BEFORE
//   display.begin(): a flash write with DVI live freezes the board.
// Interaction: encoder click cycles warmth -> breeze -> density -> contrast (the
// selected parameter announces itself visually); turning adjusts it.
// Selection falls back to warmth after SELECT_TIMEOUT_MS of inactivity.
// "Surprise me" held for 3 s: the settings page on the unit's own hotspot
// (settings_page.md). WiFi, times, time zone and sky are set there.
// Serial keys (115200): r run now while resting, x end that run, s the
// settings page, ? the state (schedule.h), p <city> the sky this unit shows
// (place.h).

#include <PicoDVI.h>
#include "config.h"
#include "params.h"
#include "controls.h"
#include "engine.h"
#include "wifi_portal.h"
#include "sky.h"
#include "projector.h"
#include "schedule.h"
#include "place.h"
#include "settings.h"
#include "log.h"

// Subclass only to read the video core's late-scanline counter (protected).
struct DVIGFX8Probe : public DVIGFX8 {
  using DVIGFX8::DVIGFX8;
  unsigned lateScanlines() const { return dvi0.late_scanline_ctr; }
};
DVIGFX8Probe display(DVI_RES_320x240p60, true, pico_sock_cfg);

KomorebiEngine engine;
RotaryEncoder  encoder;
ClickButton    encoderBtn;
ClickButton    surpriseBtn;
Params         params;
WifiPortal     wifi;
SkyClient      skyc;       // sky data layer
bool           skyComplement = SKY_DEFAULT_COMPLEMENT;   // false = mirror
uint32_t       lastSurpriseClick = 0;

Param    selected = Param::Warmth;
uint32_t lastInteraction = 0;

// Dials and mode survive a sigh reboot in watchdog scratch registers
// ([0] portal flag, [3] stage recorder; [1] dials, [2] magic + mode).
static constexpr uint32_t SIGH_MAGIC = 0x53494700;   // "SIG" + mode bit
static void saveStateForReboot() {
  watchdog_hw->scratch[1] = ((uint32_t)params.warmth << 24) | ((uint32_t)params.breeze << 16) |
                            ((uint32_t)params.density << 8) | (uint32_t)params.contrast;
  watchdog_hw->scratch[2] = SIGH_MAGIC | (skyComplement ? 1 : 0);
}
static bool restoreStateAfterReboot() {
  if ((watchdog_hw->scratch[2] & 0xFFFFFF00) != SIGH_MAGIC) return false;
  uint32_t d = watchdog_hw->scratch[1];
  params.warmth = (d >> 24) & 0xFF; params.breeze = (d >> 16) & 0xFF;
  params.density = (d >> 8) & 0xFF; params.contrast = d & 0xFF;
  skyComplement = watchdog_hw->scratch[2] & 1;
  watchdog_hw->scratch[2] = 0;
  return true;
}

static const char* modeName() { return skyComplement ? "complement" : "mirror"; }
static sky::Offsets skyOffsets() {
  sky::OffsetRanges r = { SKY_RANGE_WARMTH, SKY_RANGE_BREEZE, SKY_RANGE_DENSITY, SKY_RANGE_EXPOSURE, SKY_RANGE_CONTRAST };
  return sky::mapOffsets(skyc.vector(), skyComplement ? -1 : +1, SKY_INFLUENCE, r);
}
static void pushSky(const char* why) {        // recompute targets, hand to engine, say so
  STAGE(11);
  sky::Offsets o = skyOffsets();
  engine.setSkyTargets(o);
  LOGV("[sky] targets (%s): warmth %+.0f breeze %+.0f density %+.1f exposure %+.0f%% contrast %+.0f\n",
       why, o.warmth, o.breeze, o.density, o.exposure * 100.0f, o.contrast);
}

void setup() {
  SkyClient::prepareRadioForDvi();  // first: WiFi SPI divisor for the 252 MHz DVI clock
  bool wdReboot = watchdog_caused_reboot();
  uint32_t lastStage = watchdog_hw->scratch[3];
  STAGE(0);
  // Serial now (wifi.boot() starts it too, later): the projector lines below
  // come before WiFi. Waits up to 2 s for a host, as wifi.boot() does.
  Serial.begin(115200);
  for (uint32_t t = millis(); !Serial && millis() - t < 2000;) delay(10);
  settings::begin();           // times and time zone: saved on the unit, or config.h
  bool fresh = schedule::freshStart();   // nothing ran before: power-on, or the first start after a flash
  schedule::restIfResting();   // Resting: wait for the start time here, then restart. No WiFi, no video.
  // Projector: Power after a real power-on inside the window (after NTP, below)
  // or at the start time (here). Sigh, watchdog, portal and flash reboots are
  // soft resets: the projector is already on.
  static const char* RESET_NAME[] = { "unknown", "power-on", "run pin", "soft reboot",
                                      "watchdog", "debug", "glitch", "brownout" };
  RP2040::resetReason_t why = rp2040.getResetReason();
  bool sighPending = (watchdog_hw->scratch[2] & 0xFFFFFF00) == SIGH_MAGIC;
  bool coldBoot = why == RP2040::PWRON_RESET && !wdReboot && !sighPending;
  if (coldBoot) schedule::owePower();   // the projector is in standby: the light's first start sends Power
  LOGE("[boot] reset reason: %s\n", RESET_NAME[why]);
  bool startTime = schedule::takeStartFlag();   // restarted from Resting at the start time
  if (startTime) {
    LOGE("[boot] start time: the projector gets Power\n");
    projector::boot(true);         // Power now, before WiFi
  }
  wifi.boot(fresh); // connect, or the hotspot with the settings page. MUST precede display.begin().
  bool sighReboot = restoreStateAfterReboot();
  if (sighReboot)   LOGE("[boot] sigh reboot: dials restored (warmth %d breeze %d density %d contrast %d, %s)\n",
                         params.warmth, params.breeze, params.density, params.contrast, modeName());
  else if (startTime) LOGE("[boot] restart from Resting at the start time\n");
  else if (place::pending()) LOGE("[boot] restart for a place asked over serial\n");
  else if (wdReboot) LOGE("[boot] WATCHDOG REBOOT: the loop stalled >8 s, last stage %lu (see log.h)\n", (unsigned long)lastStage);
  else               LOGE("[boot] power-on / normal reset\n");
  // Which sky: a place asked for over serial is taken here (lookup, stored on
  // the unit), then the stored one or the one in config.h goes to the sky
  // layer. Still pre-DVI: it may write flash.
  place::boot(skyc, wifi.connected());
  bool ntpOk = false;
  if (wifi.connected()) {
    skyc.setCredentials(wifi.ssid(), wifi.pass());
    ntpOk = skyc.bootSync(10000);    // location (unless given), clock, weather. Still pre-DVI.
  }
  place::noteNetwork(skyc);
  schedule::clockAfterBoot(ntpOk);   // keep NTP time across restarts, or get it back
  bool power = schedule::lightOrRest(startTime, coldBoot);   // outside the window: rest now (does not return)
  // A start that owes the projector Power (a power-on, or out of Resting)
  // sends it now, after NTP: the clock decides first. Sigh, watchdog, place
  // and settings restarts send nothing.
  if (!startTime) projector::boot(power);
  STAGE(10); skyc.dumpSnapshot(Serial, modeName(), skyOffsets());
  STAGE(11); pushSky("boot");        // engine slides from baseline to these over SKY_SLEW_S
  if (sighReboot) engine.snapSkyToTargets();   // it was dark anyway: no 3-min drift after a sigh
  STAGE(0);
#if !SKY_LIVE_NET
  if (wifi.connected()) { WiFi.disconnect(); WiFi.mode(WIFI_OFF); LOGE("[sky] radio off (SKY_LIVE_NET 0): boot data only\n"); }
#endif
  if (!display.begin()) { // RAM alloc failed -> blink LED forever
    pinMode(LED_BUILTIN, OUTPUT);
    for (;;) digitalWrite(LED_BUILTIN, (millis() / 500) & 1);
  }
  engine.begin(&display);
  display.swap(false, true); // palette into both buffers
  rp2040.wdt_begin(8000);    // from here on: a loop stall > 8 s reboots the board
  surpriseBtn.begin(PIN_BTN_SURPRISE, SETTINGS_HOLD_MS);
  encoderBtn.begin(PIN_ENC_SW);
  encoder.begin(PIN_ENC_A, PIN_ENC_B);
}

void loop() {
  rp2040.wdt_reset();
  static uint32_t lastMs = 0;
  uint32_t now = millis();
  float dt = (now - lastMs) / 1000.0f;
  if (dt > 0.1f) dt = 0.1f; // first frame / hiccups
  lastMs = now;
  float t = now / 1000.0f;

  // --- inputs ---
  STAGE(13);
  static bool settingsAsked = false;   // held, or s on serial: breathe out, restart into the hotspot
  ClickButton::Event sev = surpriseBtn.poll(now);
  if (sev == ClickButton::HOLD && !settingsAsked) {
    LOGE("[btn] held %lu s: the settings page. The light breathes out, then the hotspot\n", (unsigned long)(SETTINGS_HOLD_MS / 1000));
    settingsAsked = true;
  }
  if (sev == ClickButton::CLICK) {
    if (now - lastSurpriseClick < DOUBLE_CLICK_MS) {   // 2nd click: flip the world
      skyComplement = !skyComplement;
      LOGE("[btn] double-click: mode -> %s\n", modeName());
      pushSky("mode flip");
      STAGE(10); skyc.dumpSnapshot(Serial, modeName(), skyOffsets()); STAGE(0);
    } else if (!engine.surpriseBusy()) {
      LOGV("[btn] surprise: breathe out, re-deal, breathe in\n");
      engine.startSurprise();
    } else {
      LOGV("[btn] surprise click ignored (fade running)\n");
    }
    lastSurpriseClick = now;
    lastInteraction = now;
  }

  static const char* PNAME[4] = { "warmth", "breeze", "density", "contrast" };
  ClickButton::Event ev = encoderBtn.poll(now);
  if (ev == ClickButton::CLICK) {
    selected = (Param)(((uint8_t)selected + 1) % PARAM_COUNT);
    engine.announce(selected, t);   // the param shows itself on the wall
    LOGV("[enc] click: selected %s (announcing)\n", PNAME[(uint8_t)selected]);
    lastInteraction = now;
  }

  int det = encoder.consumeDetents();
  if (det != 0) {
    params.adjust(selected, det);
    int v = selected == Param::Warmth ? params.warmth : selected == Param::Breeze ? params.breeze : selected == Param::Density ? params.density : params.contrast;
    int e = selected == Param::Warmth ? engine.effWarmth() : selected == Param::Breeze ? engine.effBreeze() : selected == Param::Density ? engine.effDensity() : engine.effContrast();
    LOGV("[enc] turn %+d: %s set %d (on the wall %d incl. sky)\n", det, PNAME[(uint8_t)selected], v, e);
    lastInteraction = now;
  }

  // Idle fallback: after a while, turning means warmth again (the most
  // lamp-like expectation for someone approaching the object cold).
  if (selected != Param::Warmth && (now - lastInteraction) > SELECT_TIMEOUT_MS) {
    selected = Param::Warmth;
    LOGV("[enc] idle %lu s: selection back to warmth\n", SELECT_TIMEOUT_MS / 1000);
  }

  // --- projector: rest of the HDMI sequence after a power-on ---
  projector::tick(now);

  // --- frame ---
  STAGE(12);
  engine.renderFrame(t, dt, params);
  STAGE(14);
  display.swap();
  STAGE(0);

  // --- sky: hourly refresh, reconnects; targets re-pushed every minute
  //     (the sun moves) and right after a successful fetch ---
  uint32_t fetchesBefore = skyc.fetchCount();
#if SKY_LIVE_NET
  skyc.tick();
#endif
  static uint32_t lastSkyPush = 0;
  if (skyc.fetchCount() != fetchesBefore) {
    pushSky("fetch");
    STAGE(10); skyc.dumpSnapshot(Serial, modeName(), skyOffsets()); STAGE(0);
    lastSkyPush = now;
  } else if (now - lastSkyPush > 60000) {
    lastSkyPush = now;
    pushSky("minute");
    const sky::Offsets& a = engine.skyApplied();
    LOGV("[sky] applied: warmth %+.1f breeze %+.1f density %+.1f exposure %+.0f%% contrast %+.1f -> wall warmth %d breeze %d density %d contrast %d | dvi late %u\n",
         a.warmth, a.breeze, a.density, a.exposure * 100.0f, a.contrast, engine.effWarmth(), engine.effBreeze(), engine.effDensity(), engine.effContrast(),
         display.lateScanlines());
  }
  static uint32_t lastSkyLog = 0;
  if (now - lastSkyLog > 600000) { lastSkyLog = now; skyc.logStatus(Serial); schedule::logClock("every 10 min"); }

  // --- schedule: the off time. Breathe out, projector off, restart into Resting ---
  static bool offPending = false, offSent = false;
  static uint32_t lastSchedCheck = 0;
  // Serial keys (schedule.h): x ends a run started by hand, the same way.
  // p set a place: breathe out and restart like a sigh, the start takes it.
  static bool placeRestart = false;
  schedule::KeyAction key = schedule::keysWhileRunning();
  if (key == schedule::KeyAction::EndRun && !offPending) {
    offPending = true;
    LOGE("[sched] by hand: breathing out, then the projector off (%s x%u)\n",
         PROJECTOR_POWER.key->name, (unsigned)PROJECTOR_OFF_PRESSES);
  }
  if (key == schedule::KeyAction::Restart) placeRestart = true;
  if (key == schedule::KeyAction::Settings) settingsAsked = true;
  // The settings wait until the projector's keys are out (after a start), then go the sigh's way. An off wins.
  if (settingsAsked && !offPending && !projector::busy() && !engine.surpriseBusy() && !engine.sighDone()) engine.startSigh();
  if (placeRestart && !offPending && !engine.surpriseBusy() && !engine.sighDone()) engine.startSigh();
  if (!offPending && now - lastSchedCheck >= 1000) {
    lastSchedCheck = now;
    if (schedule::offDue()) {
      offPending = true;
      LOGE("[sched] off time %02u:%02u: breathing out, then the projector off (%s x%u)\n",
           settings::get().offMin / 60, settings::get().offMin % 60, PROJECTOR_POWER.key->name, (unsigned)PROJECTOR_OFF_PRESSES);
    }
  }
  if (offPending && !offSent) {
    if (!engine.surpriseBusy()) engine.startSigh();   // no-op while a fade runs; the sigh fade is the off fade
    if (engine.sighDone()) { projector::switchOff(now); offSent = true; }
  }
  if (offSent && !projector::offBusy()) {
    if (settingsAsked) WifiPortal::requestSettings();   // held while the off was on its way: the hotspot comes after it
    schedule::restNow();
  }

  // --- the sigh: breathe out, reboot with dials kept, fetch fresh sky pre-DVI ---
  if (!offPending && SKY_SIGH_MINUTES && now > SKY_SIGH_MINUTES * 60000UL && !engine.surpriseBusy() && !engine.sighDone()) {
    LOGE("[sigh] %lu min up: breathing out, will reboot to refresh the sky\n", now / 60000UL);
    engine.startSigh();
  }
  if (!offPending && engine.sighDone()) {
    saveStateForReboot();
    if (settingsAsked) {             // the hotspot is next (wifi_portal.h). A run by hand goes on after it
      schedule::carryRunByHand();
      WifiPortal::requestSettings();
    }
    Serial.flush();
    delay(100);
    rp2040.reboot();
  }
}
