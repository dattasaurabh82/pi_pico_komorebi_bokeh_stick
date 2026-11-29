// schedule.cpp: see schedule.h.
#include "schedule.h"
#include <Arduino.h>
#include <sys/time.h>
#include "pico/aon_timer.h"
#include "hardware/powman.h"
#include "hardware/watchdog.h"
#include "hardware/clocks.h"
#include "config.h"
#include "log.h"
#include "projector.h"

namespace {
// powman scratch[0]: MAGIC in the upper 16 bits, flags in bits 8-15,
// the state (Running / Resting, from step 3) in bits 0-7.
constexpr uint32_t MAGIC       = 0x5CED0000u;
constexpr uint32_t F_CLOCK     = 1u << 8;     // the always-on timer holds NTP time
constexpr uint32_t F_START     = 1u << 9;     // restarted from Resting at the start time
constexpr uint32_t STATE_MASK  = 0xFFu;
constexpr uint32_t ST_RUNNING  = 1, ST_RESTING = 2;
constexpr time_t   SANE_EPOCH  = 1700000000;  // after Nov 2023: a real time

bool clock_ = false;

bool ours() { return (powman_hw->scratch[0] & 0xFFFF0000u) == MAGIC; }
void setFlag(uint32_t f) {
  if (!ours()) powman_hw->scratch[0] = MAGIC;
  powman_hw->scratch[0] |= f;
}
void clearFlag(uint32_t f) { if (ours()) powman_hw->scratch[0] &= ~f; }
uint32_t stateNow() { return ours() ? (powman_hw->scratch[0] & STATE_MASK) : 0; }
void setState(uint32_t st) {
  if (!ours()) powman_hw->scratch[0] = MAGIC;
  powman_hw->scratch[0] = (powman_hw->scratch[0] & ~STATE_MASK) | st;
}

int minuteOfDay(const struct tm& t) { return t.tm_hour * 60 + t.tm_min; }
int startMin() { return SCHEDULE_START[0] * 60 + SCHEDULE_START[1]; }
int offMin()   { return SCHEDULE_OFF[0] * 60 + SCHEDULE_OFF[1]; }
bool weekend(int wday) { return wday == 0 || wday == 6; }

void fmtLocal(time_t t, char* out, size_t n) {
  static const char* WD[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
  struct tm lt; localtime_r(&t, &lt);
  snprintf(out, n, "%s %02d:%02d", WD[lt.tm_wday], lt.tm_hour, lt.tm_min);
}

bool aonTime(struct timespec& ts) {
  return ours() && (powman_hw->scratch[0] & F_CLOCK) && aon_timer_is_running()
         && aon_timer_get_time(&ts) && ts.tv_sec > SANE_EPOCH;
}

void tzOnce() {
  static bool done = false;
  if (done) return;
  setenv("TZ", SCHEDULE_TIMEZONE, 1);
  tzset();
  done = true;
}
}

namespace schedule {

void clockAfterBoot(bool ntpOk) {
  tzOnce();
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
    setFlag(F_CLOCK);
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

bool localTime(struct tm& out) {
  if (!clock_) return false;
  tzOnce();
  time_t t = time(nullptr);
  localtime_r(&t, &out);
  return true;
}

bool insideWindow(time_t t) {
  if (!SCHEDULE_ENABLED || startMin() == offMin()) return true;   // all the time
  tzOnce();
  struct tm lt; localtime_r(&t, &lt);
  int m = minuteOfDay(lt), s = startMin(), o = offMin();
  bool in;
  int startDay = lt.tm_wday;
  if (s < o) in = m >= s && m < o;
  else {                                   // window past midnight
    in = m >= s || m < o;
    if (m < o) startDay = (lt.tm_wday + 6) % 7;   // it started yesterday
  }
  return in && !(SCHEDULE_SKIP_WEEKENDS && weekend(startDay));
}

time_t nextStart(time_t t) {
  if (!SCHEDULE_ENABLED || startMin() == offMin()) return 0;
  tzOnce();
  struct tm base; localtime_r(&t, &base);
  for (int d = 0; d <= 8; d++) {
    struct tm c = base;
    c.tm_mday += d; c.tm_hour = SCHEDULE_START[0]; c.tm_min = SCHEDULE_START[1]; c.tm_sec = 0;
    c.tm_isdst = -1;                       // let mktime work out summer time
    time_t ct = mktime(&c);
    if (ct <= t) continue;
    struct tm chk; localtime_r(&ct, &chk);
    if (SCHEDULE_SKIP_WEEKENDS && weekend(chk.tm_wday)) continue;
    return ct;
  }
  return 0;
}

bool offDue() {
  static int8_t was = -1;                  // inside the window at the last check (-1: not yet)
  if (!SCHEDULE_ENABLED || !clock_ || startMin() == offMin()) return false;
  bool in = insideWindow(time(nullptr));
  if (was < 0) { was = in; return false; }
  bool due = was && !in;
  was = in;
  return due;
}

void restIfResting() {
  if (stateNow() != ST_RESTING) return;
  if (!SCHEDULE_ENABLED) {
    LOGE("[sched] was resting, but the schedule is off now: running\n");
    setState(ST_RUNNING);
    return;
  }
  struct timespec kept;
  if (aonTime(kept) && insideWindow(kept.tv_sec)) {
    // Resting inside the window: only after a change of the times and a
    // reflash or restart. Start now, as at the start time. The system clock
    // is left unset here, so the boot's NTP really runs.
    LOGE("[sched] resting, but inside the window now: running\n");
    setState(ST_RUNNING);
    setFlag(F_START);
    return;
  }
  clockAfterBoot(false);                   // the time from the always-on timer, no WiFi
  time_t start = clock_ ? nextStart(time(nullptr)) : 0;
  if (!start) {
    LOGE("[sched] was resting, but %s: running all the time\n", clock_ ? "there is no window" : "there is no clock");
    setState(ST_RUNNING);
    return;
  }
  char when[32]; fmtLocal(start, when, sizeof when);
  LOGE("[sched] resting until %s: no video, WiFi off, 48 MHz\n", when);
  Serial.flush();
  set_sys_clock_khz(48000, true);
  rp2040.wdt_begin(8000);
  uint32_t lastLog = millis();
  for (;;) {
    rp2040.wdt_reset();
    time_t now = time(nullptr);
    if (now >= start) {
      fmtLocal(now, when, sizeof when);
      LOGE("[sched] start time (%s): running, restart\n", when);
      setState(ST_RUNNING);
      setFlag(F_START);
      Serial.flush();
      delay(100);
      watchdog_reboot(0, 0, 10);
      for (;;) {}
    }
    if (millis() - lastLog >= 60000) {
      lastLog = millis();
      long mins = (long)(start - now + 59) / 60;
      char nowS[32]; fmtLocal(now, nowS, sizeof nowS);
      LOGE("[sched] resting (%s), next start %s (in %ld h %02ld min)\n", nowS, when, mins / 60, mins % 60);
    }
    delay(1000);
  }
}

void restIfOutsideWindow(bool coldBoot) {
  char win[24];
  snprintf(win, sizeof win, "%02u:%02u to %02u:%02u", SCHEDULE_START[0], SCHEDULE_START[1], SCHEDULE_OFF[0], SCHEDULE_OFF[1]);
  if (!SCHEDULE_ENABLED) { if (coldBoot) LOGE("[sched] schedule off (SCHEDULE_ENABLED false): running all the time\n"); return; }
  if (startMin() == offMin()) { if (coldBoot) LOGE("[sched] start equals off: running all the time\n"); return; }
  if (!clock_) { LOGE("[sched] no clock (no NTP): running all the time, no off time until a boot gets the clock\n"); return; }
  time_t now = time(nullptr);
  char at[32]; fmtLocal(now, at, sizeof at);
  if (insideWindow(now)) {
    if (coldBoot) LOGE("[sched] switch-on (%s): inside %s, running\n", at, win);
    return;
  }
  if (coldBoot) {
    LOGE("[sched] switch-on (%s): outside %s, resting. No IR: the projector stays in standby\n", at, win);
  } else {
    // Running restarted outside the window: the projector is on. Off first.
    LOGE("[sched] restart (%s) while running, outside %s: projector off, then resting\n", at, win);
    projector::switchOff(millis());
    while (projector::offBusy()) { projector::tick(millis()); delay(10); }
  }
  restNow();
}

void restNow() {
  if (!SCHEDULE_ENABLED) return;
  LOGE("[sched] restart into Resting\n");
  setState(ST_RESTING);
  Serial.flush();
  delay(500);                              // let a connected computer read the last lines
  watchdog_reboot(0, 0, 10);
  for (;;) {}
}

bool takeStartFlag() {
  bool f = ours() && (powman_hw->scratch[0] & F_START);
  clearFlag(F_START);
  return f;
}

void logClock(const char* source) {
  struct tm lt;
  if (!localTime(lt)) { LOGE("[sched] no clock\n"); return; }
  static const char* WD[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
  LOGE("[sched] clock: %04d-%02d-%02d %02d:%02d:%02d %s, %s (%s)\n",
       lt.tm_year + 1900, lt.tm_mon + 1, lt.tm_mday, lt.tm_hour, lt.tm_min, lt.tm_sec,
       lt.tm_isdst ? "CEST" : "CET", WD[lt.tm_wday], source);
}

}
