// settings.cpp: see settings.h.
#include "settings.h"
#include <Arduino.h>
#include "config.h"
#include "log.h"
#include "storage.h"

namespace settings {
namespace {
Values now_;
bool   saved_ = false;

Values fromConfig() {
  Values v;
  memset(&v, 0, sizeof v);
  v.startMin = SCHEDULE_START[0] * 60 + SCHEDULE_START[1];
  v.offMin = SCHEDULE_OFF[0] * 60 + SCHEDULE_OFF[1];
  v.skipWeekends = SCHEDULE_SKIP_WEEKENDS;
  strncpy(v.rule, SCHEDULE_TIMEZONE, sizeof(v.rule) - 1);
  return v;
}
}

void begin() {
  Record r;
  storage::get(storage::AT_SETTINGS, r);
  saved_ = unpack(r, now_);
  if (!saved_) now_ = fromConfig();
  char on[6], off[6];
  formatTime(now_.startMin, on);
  formatTime(now_.offMin, off);
  LOGE("[set] %s to %s, weekends %s, time zone %s (%s)\n", on, off, now_.skipWeekends ? "off" : "on",
       now_.zone[0] ? now_.zone : now_.rule, saved_ ? "saved on this unit" : "from config.h");
}

const Values& get() { return now_; }
bool saved() { return saved_; }

bool put(const Values& v) {
  const char* wrong = firstWrong(v);
  if (wrong) { LOGE("[set] not stored: %s is wrong\n", wrong); return false; }
  storage::put(storage::AT_SETTINGS, pack(v));
  now_ = v;
  saved_ = true;
  return true;
}
}
