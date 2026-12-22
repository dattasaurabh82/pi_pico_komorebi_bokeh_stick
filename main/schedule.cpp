// schedule.cpp: see schedule.h. The thinking (the zone's rule, the window, what
// a start does) is in schedule_core.cpp and runs on the Mac too.
#include "schedule.h"
#include <Arduino.h>
#include <sys/time.h>
#include "pico/aon_timer.h"
#include "hardware/powman.h"
#include "hardware/watchdog.h"
#include "hardware/clocks.h"
#include "config.h"
#include "controls.h"
#include "log.h"
#include "place.h"
#include "projector.h"
#include "schedule_core.h"
#include "settings.h"
#include "wifi_portal.h"

namespace schedule {
namespace {
constexpr time_t SANE_EPOCH = 1700000000;     // after Nov 2023: a real time
const char* const WD[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };

bool clock_ = false;
bool byHand_ = false;                         // this run was started with r, outside the window
Zone zone_;
Plan plan_;

// The times and the zone this unit goes by: saved on it, or config.h (settings.h).
void loadPlan() {
  static bool done = false;
  if (done) return;
  done = true;
  const settings::Values& v = settings::get();
  plan_.startMin = v.startMin;
  plan_.offMin = v.offMin;
  plan_.skipWeekends = v.skipWeekends;
  plan_.enabled = SCHEDULE_ENABLED;
  if (!parseZone(v.rule, zone_)) {
    LOGE("[sched] the time zone rule '%s' cannot be read: going by UTC\n", v.rule);
    parseZone("UTC0", zone_);
  }
}

// The marks: power manager scratch register 0 (schedule_core.h, "the marks").
uint32_t word() { return powman_hw->scratch[0]; }
void setWord(uint32_t w) { powman_hw->scratch[0] = w; }
void setFlag(uint32_t f) { setWord(mark::with(word(), f)); }
void clearFlag(uint32_t f) { setWord(mark::without(word(), f)); }

void fmtLocal(time_t t, char* out, size_t n) {
  Local l = toLocal(zone_, t);
  snprintf(out, n, "%s %02d:%02d", WD[l.wday], l.hour, l.minute);
}
void fmtWindow(char* out, size_t n) {
  snprintf(out, n, "%02u:%02u to %02u:%02u", plan_.startMin / 60, plan_.startMin % 60, plan_.offMin / 60, plan_.offMin % 60);
}

bool aonTime(struct timespec& ts) {
  return mark::has(word(), mark::F_CLOCK) && aon_timer_is_running() && aon_timer_get_time(&ts) && ts.tv_sec > SANE_EPOCH;
}

[[noreturn]] void restart() {
  Serial.flush();
  delay(100);
  watchdog_reboot(0, 0, 10);
  for (;;) {}
}

// Serial keys. r, x, s and ? act at once. p starts a line (p Beijing): it ends
// with Enter, or after 1.5 s of silence for a monitor that sends no line end,
// and its text is then in line_. Returns the key (0: none). Everything else
// is dropped.
char     line_[64];
uint8_t  lineLen_ = 0;
bool     collecting_ = false;
uint32_t lastCharMs_ = 0;

char readKey() {
  char k = 0;
  while (Serial.available()) {
    int c = Serial.read();
    if (collecting_) {
      lastCharMs_ = millis();
      if (c == '\n' || c == '\r') { collecting_ = false; line_[lineLen_] = 0; return 'p'; }
      if (lineLen_ < sizeof(line_) - 1) line_[lineLen_++] = (char)c;
      continue;
    }
    if (c == 'r' || c == 'R') k = 'r';
    else if (c == 'x' || c == 'X') k = 'x';
    else if (c == 's' || c == 'S') k = 's';
    else if (c == '?') k = '?';
    else if (c == 'p' || c == 'P') { collecting_ = true; lineLen_ = 0; lastCharMs_ = millis(); k = 0; }
  }
  if (collecting_ && millis() - lastCharMs_ > 1500) { collecting_ = false; line_[lineLen_] = 0; return 'p'; }
  return k;
}

// ?: where the piece stands. Changes nothing.
void logStatus(bool resting) {
  bool window = hasWindow(plan_);
  time_t now = time(nullptr);
  bool inside = window && clock_ && inWindow(zone_, plan_, now);
  if (resting)       LOGE("[sched] state: resting\n");
  else if (!window)  LOGE("[sched] state: running all the time (%s)\n", SCHEDULE_ENABLED ? "start equals off" : "the schedule is off");
  else if (!clock_)  LOGE("[sched] state: running all the time (no clock)\n");
  else if (inside)   LOGE("[sched] state: running by the clock\n");
  else if (byHand_)  LOGE("[sched] state: running by hand\n");
  else               LOGE("[sched] state: running, the off is due\n");
  logClock("now");
  if (window) {
    char win[24]; fmtWindow(win, sizeof win);
    LOGE("[sched] window: %s, weekends %s (%s)\n", win, plan_.skipWeekends ? "skipped" : "on",
         settings::saved() ? "saved on this unit" : "from config.h");
  }
  if (window && clock_) {
    if (inside && !resting) {
      LOGE("[sched] off: at %02u:%02u\n", plan_.offMin / 60, plan_.offMin % 60);
    } else {
      time_t start = nextStart(now);
      if (start) {
        char when[32]; fmtLocal(start, when, sizeof when);
        long mins = (long)(start - now + 59) / 60;
        LOGE("[sched] next start: %s (in %ld h %02ld min)\n", when, mins / 60, mins % 60);
      }
      if (byHand_ && !resting) {
        long left = (long)SKY_SIGH_MINUTES - (long)(millis() / 60000UL);
        if (SKY_SIGH_MINUTES) LOGE("[sched] by hand: ends with x, or by itself at the next sigh (in about %ld min)\n", left > 0 ? left : 0);
        else                  LOGE("[sched] by hand: ends with x (no sigh set, it does not end by itself)\n");
      }
    }
  }
  place::logStatus(resting);
  LOGE("[sched] keys: r run now (while resting), x end a run by hand, s the settings page, p <city> the sky's place, ? this\n");
}
}

void clockAfterBoot(bool ntpOk) {
  loadPlan();
  struct timeval now; gettimeofday(&now, nullptr);
  if (ntpOk && now.tv_sec > SANE_EPOCH) {
    struct timespec ntp = { now.tv_sec, (long)now.tv_usec * 1000L };
    struct timespec kept;
    char was[48];
    if (aonTime(kept)) {
      long long d = ((long long)kept.tv_sec - ntp.tv_sec) * 1000LL + (kept.tv_nsec - ntp.tv_nsec) / 1000000LL;
      snprintf(was, sizeof was, "the always-on timer was %+lld ms off", d);
    } else {
      snprintf(was, sizeof was, "the always-on timer set");
    }
    if (aon_timer_is_running()) aon_timer_set_time(&ntp);
    else                        aon_timer_start(&ntp);
    setFlag(mark::F_CLOCK);
    clock_ = true;
    char src[64]; snprintf(src, sizeof src, "from NTP; %s", was);
    logClock(src);
    return;
  }
  struct timespec kept;
  if (aonTime(kept)) {
    struct timeval tv = { kept.tv_sec, (suseconds_t)(kept.tv_nsec / 1000) };
    settimeofday(&tv, nullptr);
    clock_ = true;
    logClock("from the always-on timer, no NTP");
    return;
  }
  clock_ = false;
  LOGE("[sched] no clock: no NTP, and the always-on timer holds no time\n");
}

bool haveClock() { return clock_; }

bool clockKept() {
  struct timespec ts;
  return aonTime(ts);
}

void clockFromDevice(uint32_t utc) {
  if ((time_t)utc <= SANE_EPOCH) return;
  struct timespec dev = { (time_t)utc, 0 };
  struct timespec kept;
  char was[56];
  if (aonTime(kept)) snprintf(was, sizeof was, "the always-on timer was %+lld s off", (long long)kept.tv_sec - (long long)utc);
  else               snprintf(was, sizeof was, "the always-on timer set");
  if (aon_timer_is_running()) aon_timer_set_time(&dev);
  else                        aon_timer_start(&dev);
  setFlag(mark::F_CLOCK);
  time_t t = (time_t)utc;
  struct tm g;
  gmtime_r(&t, &g);
  LOGE("[sched] clock from the device that saved: %04d-%02d-%02d %02d:%02d:%02d UTC (%s)\n",
       g.tm_year + 1900, g.tm_mon + 1, g.tm_mday, g.tm_hour, g.tm_min, g.tm_sec, was);
}

bool insideWindow(time_t t) {
  loadPlan();
  return inWindow(zone_, plan_, t);
}

time_t nextStart(time_t t) {
  loadPlan();
  return (time_t)startAfter(zone_, plan_, t);
}

bool offDue() {
  static int8_t was = -1;                  // inside the window at the last check (-1: not yet)
  if (!clock_ || !hasWindow(plan_)) return false;
  bool in = insideWindow(time(nullptr));
  if (was < 0) { was = in; return false; }
  bool due = was && !in;
  was = in;
  return due;
}

bool freshStart() { return mark::fresh(word()); }

void owePower() { setFlag(mark::F_OWED); }

void restIfResting() {
  loadPlan();
  if (mark::stateOf(word()) != State::Resting) return;
  struct timespec kept;
  RestingIn in;
  in.enabled = SCHEDULE_ENABLED;
  in.settingsAsked = WifiPortal::settingsRequested();
  bool newWifi = WifiPortal::newWifiWaits();
  in.placeWaits = place::pending() || newWifi;   // both need WiFi now, and rest again after it
  in.clock = aonTime(kept);
  in.inside = in.clock && inWindow(zone_, plan_, kept.tv_sec);
  uint32_t w = word();
  RestingGo go = restingStep(w, in);
  setWord(w);
  if (go == RestingGo::Start) {
    // The system clock is left unset here, so the boot's NTP really runs.
    LOGE("[sched] was resting, but %s: running\n", !SCHEDULE_ENABLED ? "the schedule is off now"
         : in.clock ? "inside the window now" : "there is no clock");
    return;
  }
  if (go == RestingGo::Pass) {
    // The state stays Resting, no IR. The hotspot ends in a restart, and the
    // lookup's start rests again in lightOrRest().
    if (in.settingsAsked) LOGE("[sched] resting, the settings were asked for: the hotspot, no IR\n");
    else if (newWifi)     LOGE("[sched] resting, a new WiFi waits: a start to try it, then resting again\n");
    else                  LOGE("[sched] resting, a place waits: a start for the lookup, then resting again\n");
    return;
  }
  clockAfterBoot(false);                   // the time from the always-on timer, no WiFi
  time_t start = nextStart(time(nullptr));
  char when[32]; fmtLocal(start, when, sizeof when);
  LOGE("[sched] resting until %s: no video, WiFi off, 48 MHz\n", when);
  Serial.flush();
  set_sys_clock_khz(48000, true);
  rp2040.wdt_begin(8000);
  ClickButton hold;                        // "surprise me", held: the settings page
  hold.begin(PIN_BTN_SURPRISE, SETTINGS_HOLD_MS);
  uint32_t lastLog = millis();
  for (;;) {
    rp2040.wdt_reset();
    time_t now = time(nullptr);
    char key = readKey();                  // serial keys, see schedule.h
    if (key == '?') logStatus(true);
    if (key == 'x') LOGE("[sched] x: resting already, nothing to end\n");
    if (key == 'p' && place::request(line_)) {
      LOGE("[sched] p: restart for the lookup, then resting again. No IR\n");
      restart();
    }
    bool held = hold.poll(millis()) == ClickButton::HOLD;
    if (key == 's' || held) {
      LOGE("[sched] %s: the settings page. Restart into the hotspot, no IR\n", held ? "button held" : "s");
      WifiPortal::requestSettings();
      restart();
    }
    if (!start || now >= start || key == 'r') {
      fmtLocal(now, when, sizeof when);
      if (key == 'r') {
        LOGE("[sched] r: run now, by hand (%s): restart, the projector gets Power\n", when);
        setFlag(mark::F_HAND);
      } else {
        LOGE("[sched] start time (%s): running, restart\n", when);
      }
      setWord(mark::with(mark::withState(word(), State::Running), mark::F_START));
      restart();
    }
    if (millis() - lastLog >= 60000) {
      lastLog = millis();
      long mins = (long)(start - now + 59) / 60;
      char nowS[32]; fmtLocal(now, nowS, sizeof nowS);
      LOGE("[sched] resting (%s), next start %s (in %ld h %02ld min)\n", nowS, when, mins / 60, mins % 60);
    }
    delay(50);                             // short, so the keys and the button answer at once
  }
}

bool lightOrRest(bool startFlag, bool coldBoot) {
  loadPlan();
  time_t now = time(nullptr);
  Clock c;
  c.enabled = SCHEDULE_ENABLED;
  c.window = plan_.startMin != plan_.offMin;
  c.clock = clock_;
  c.inside = clock_ && inWindow(zone_, plan_, now);
  uint32_t w = word();
  Start s = startStep(w, startFlag, c);    // the state is written before any off press goes out
  setWord(w);
  char win[24], at[32];
  fmtWindow(win, sizeof win);
  fmtLocal(now, at, sizeof at);
  const char* what = coldBoot ? "switch-on" : "restart";
  switch (s.why) {
    case Why::ScheduleOff: if (coldBoot) LOGE("[sched] schedule off (SCHEDULE_ENABLED false): running all the time\n"); break;
    case Why::AllDay:      if (coldBoot) LOGE("[sched] start equals off: running all the time\n"); break;
    case Why::NoClock:     LOGE("[sched] no clock (no NTP): running all the time, no off time until a boot gets the clock\n"); break;
    case Why::Inside:      if (coldBoot || s.power) LOGE("[sched] %s (%s): inside %s, running\n", what, at, win); break;
    case Why::ByHand:      LOGE("[sched] run by hand (%s), outside %s: running until x, or the next sigh\n", at, win); break;
    case Why::Outside:     break;
  }
  if (s.run) {
    byHand_ = s.byHand;
    if (s.power && !startFlag) LOGE("[sched] the projector is in standby: it gets Power\n");
    return s.power;
  }
  if (s.offFirst) {
    // Running restarted outside the window: the projector is on. Off first.
    LOGE("[sched] %s (%s) while running, outside %s: projector off, then resting\n", what, at, win);
    projector::switchOff(millis());
    while (projector::offBusy()) { projector::tick(millis()); delay(10); }
  } else {
    LOGE("[sched] %s (%s), outside %s: resting. No IR: the projector stays in standby\n", what, at, win);
  }
  restNow();
  return false;
}

void restNow() {
  if (!SCHEDULE_ENABLED) return;
  LOGE("[sched] restart into Resting\n");
  setWord(mark::withState(word(), State::Resting));
  Serial.flush();
  delay(500);                              // let a connected computer read the last lines
  watchdog_reboot(0, 0, 10);
  for (;;) {}
}

bool takeStartFlag() {
  bool f = mark::has(word(), mark::F_START);
  clearFlag(mark::F_START);
  return f;
}

void carryRunByHand() {
  if (byHand_ && clock_ && hasWindow(plan_) && !insideWindow(time(nullptr))) setFlag(mark::F_HAND);
}

KeyAction keysWhileRunning() {
  char key = readKey();
  if (!key) return KeyAction::None;
  if (key == '?') { logStatus(false); return KeyAction::None; }
  bool window = clock_ && hasWindow(plan_);
  bool inside = window && insideWindow(time(nullptr));
  if (key == 'r') {
    LOGE("[sched] r: running already%s\n", (byHand_ && window && !inside) ? " (by hand)" : "");
    return KeyAction::None;
  }
  if (key == 's') {
    LOGE("[sched] s: the settings page. The light breathes out, then the hotspot\n");
    return KeyAction::Settings;
  }
  if (key == 'p') {
    if (!place::request(line_)) return KeyAction::None;
    if (byHand_ && window && !inside) setFlag(mark::F_HAND);   // the run by hand goes on after the restart
    LOGE("[sched] p: restart to take the place. The light breathes out, the projector stays on\n");
    return KeyAction::Restart;
  }
  // x
  if (!window) { LOGE("[sched] x: running all the time, nothing to end\n"); return KeyAction::None; }
  if (inside)  { LOGE("[sched] x: running by the clock, it ends at %02u:%02u\n", plan_.offMin / 60, plan_.offMin % 60); return KeyAction::None; }
  if (!byHand_) { LOGE("[sched] x: not a run by hand, nothing to end\n"); return KeyAction::None; }
  byHand_ = false;
  LOGE("[sched] x: ending the run by hand\n");
  return KeyAction::EndRun;
}

void logClock(const char* source) {
  if (!clock_) { LOGE("[sched] no clock\n"); return; }
  loadPlan();
  Local l = toLocal(zone_, time(nullptr));
  LOGE("[sched] clock: %04d-%02d-%02d %02d:%02d:%02d %s, %s (%s)\n",
       l.year, l.month, l.day, l.hour, l.minute, l.second, l.name, WD[l.wday], source);
}

}
