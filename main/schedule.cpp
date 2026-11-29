// schedule.cpp: see schedule.h.
#include "schedule.h"
#include <Arduino.h>
#include <sys/time.h>
#include "pico/aon_timer.h"
#include "hardware/powman.h"
#include "config.h"
#include "log.h"

namespace {
// powman scratch[0]: MAGIC in the upper 16 bits, flags in bits 8-15,
// the state (Running / Resting, from step 3) in bits 0-7.
constexpr uint32_t MAGIC       = 0x5CED0000u;
constexpr uint32_t F_CLOCK     = 1u << 8;     // the always-on timer holds NTP time
constexpr time_t   SANE_EPOCH  = 1700000000;  // after Nov 2023: a real time

bool clock_ = false;

bool ours() { return (powman_hw->scratch[0] & 0xFFFF0000u) == MAGIC; }
void setFlag(uint32_t f) {
  if (!ours()) powman_hw->scratch[0] = MAGIC;
  powman_hw->scratch[0] |= f;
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

void logClock(const char* source) {
  struct tm lt;
  if (!localTime(lt)) { LOGE("[sched] no clock\n"); return; }
  static const char* WD[] = { "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday" };
  LOGE("[sched] clock: %04d-%02d-%02d %02d:%02d:%02d %s, %s (%s)\n",
       lt.tm_year + 1900, lt.tm_mon + 1, lt.tm_mday, lt.tm_hour, lt.tm_min, lt.tm_sec,
       lt.tm_isdst ? "CEST" : "CET", WD[lt.tm_wday], source);
}

}
