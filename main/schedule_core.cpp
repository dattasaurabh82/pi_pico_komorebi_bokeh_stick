// schedule_core.cpp: see schedule_core.h.
#include "schedule_core.h"
#include <string.h>

namespace schedule {
namespace {

constexpr int32_t DAY = 86400;

bool digit(char c)  { return c >= '0' && c <= '9'; }
bool letter(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
bool leap(int y)    { return (y % 4 == 0 && y % 100 != 0) || y % 400 == 0; }
int  weekdayOf(int32_t dayNumber) { return (int)(((dayNumber % 7) + 11) % 7); }   // 1970-01-01 was a Thursday

void civilFromDays(int32_t z, int& y, int& m, int& d) {
  z += 719468;
  const int era = (z >= 0 ? z : z - 146096) / 146097;
  const unsigned doe = (unsigned)(z - era * 146097);
  const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  const unsigned mp = (5 * doy + 2) / 153;
  d = (int)(doy - (153 * mp + 2) / 5 + 1);
  m = (int)(mp < 10 ? mp + 3 : mp - 9);
  y = (int)yoe + era * 400 + (m <= 2 ? 1 : 0);
}

// seconds to whole days, rounded down also before 1970
int32_t dayOf(int64_t seconds) {
  int64_t d = seconds / DAY;
  if (seconds % DAY < 0) d--;
  return (int32_t)d;
}

// ---------- the parts of a POSIX rule. Each moves s behind what it read ----------
bool readNumber(const char*& s, int maxDigits, int& v) {
  int n = 0;
  v = 0;
  while (n < maxDigits && digit(*s)) { v = v * 10 + (*s++ - '0'); n++; }
  return n > 0 && !digit(*s);
}
bool readName(const char*& s, char out[12]) {     // CET, or <+03>
  int n = 0;
  if (*s == '<') {
    s++;
    while (letter(*s) || digit(*s) || *s == '+' || *s == '-') { if (n >= 10) return false; out[n++] = *s++; }
    if (*s != '>') return false;
    s++;
  } else {
    while (letter(*s)) { if (n >= 10) return false; out[n++] = *s++; }
  }
  out[n] = 0;
  return n >= 3;
}
bool readClock(const char*& s, int maxHours, int32_t& seconds) {   // [+-]h[:mm[:ss]]
  int sign = 1;
  if (*s == '+') s++;
  else if (*s == '-') { sign = -1; s++; }
  int h;
  if (!readNumber(s, 3, h) || h > maxHours) return false;
  int32_t t = h * 3600;
  for (int i = 0; i < 2 && *s == ':'; i++) {
    s++;
    int v;
    if (!readNumber(s, 2, v) || v > 59) return false;
    t += v * (i == 0 ? 60 : 1);
  }
  seconds = sign * t;
  return true;
}
bool readChange(const char*& s, Change& c) {      // M3.5.0/3, J60, 59
  memset(&c, 0, sizeof c);
  c.at = 2 * 3600;                                // 02:00 when the rule names no time
  int a, b, d;
  if (*s == 'M') {
    s++;
    if (!readNumber(s, 2, a) || a < 1 || a > 12 || *s != '.') return false;
    s++;
    if (!readNumber(s, 1, b) || b < 1 || b > 5 || *s != '.') return false;
    s++;
    if (!readNumber(s, 1, d) || d > 6) return false;
    c.kind = 'M'; c.month = (uint8_t)a; c.week = (uint8_t)b; c.wday = (uint8_t)d;
  } else if (*s == 'J') {
    s++;
    if (!readNumber(s, 3, a) || a < 1 || a > 365) return false;
    c.kind = 'J'; c.day = (uint16_t)a;
  } else {
    if (!readNumber(s, 3, a) || a > 365) return false;
    c.kind = 'D'; c.day = (uint16_t)a;
  }
  if (*s == '/') { s++; return readClock(s, 167, c.at); }
  return true;
}

// ---------- the two clock changes of a year, as moments ----------
int32_t changeDay(const Change& c, int year) {
  int32_t jan1 = daysFromCivil(year, 1, 1);
  if (c.kind == 'J') return jan1 + (c.day - 1) + ((leap(year) && c.day >= 60) ? 1 : 0);
  if (c.kind == 'D') return jan1 + c.day;
  static const uint8_t DAYS[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
  int32_t first = daysFromCivil(year, c.month, 1);
  int inMonth = DAYS[c.month - 1] + ((c.month == 2 && leap(year)) ? 1 : 0);
  int d = 1 + (c.wday - weekdayOf(first) + 7) % 7 + (c.week - 1) * 7;
  while (d > inMonth) d -= 7;                     // week 5 is the last one
  return first + d - 1;
}
int64_t changeUtc(const Zone& z, bool toDst, int year) {
  const Change& c = toDst ? z.toDst : z.toStd;
  return (int64_t)changeDay(c, year) * DAY + c.at - (toDst ? z.stdOff : z.dstOff);
}
int yearOf(const Zone& z, int64_t utc) {
  int y, m, d;
  civilFromDays(dayOf(utc + z.stdOff), y, m, d);
  return y;
}

// Summer time at this moment: the last change before it decides. The year
// before and the year after are looked at too, for a rule whose change sits
// at the turn of the year. Two changes at the same moment: summer time wins
// (a zone that is in summer time all year is written that way).
bool dstAt(const Zone& z, int64_t utc) {
  if (!z.hasDst) return false;
  int y = yearOf(z, utc);
  bool found = false, dst = false;
  int64_t best = 0;
  for (int yy = y - 1; yy <= y + 1; yy++) {
    for (int k = 0; k < 2; k++) {                 // to winter time first, so summer time wins a tie
      int64_t t = changeUtc(z, k == 1, yy);
      if (t <= utc && (!found || t >= best)) { found = true; best = t; dst = (k == 1); }
    }
  }
  return dst;
}
// The first clock change after this moment.
int64_t nextChange(const Zone& z, int64_t utc) {
  int y = yearOf(z, utc);
  bool found = false;
  int64_t best = 0;
  for (int yy = y - 1; yy <= y + 1; yy++) {
    for (int k = 0; k < 2; k++) {
      int64_t t = changeUtc(z, k == 1, yy);
      if (t > utc && (!found || t < best)) { found = true; best = t; }
    }
  }
  return best;
}
int32_t offsetAt(const Zone& z, int64_t utc) { return dstAt(z, utc) ? z.dstOff : z.stdOff; }
}

int32_t daysFromCivil(int y, int m, int d) {
  y -= m <= 2 ? 1 : 0;
  const int era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = (unsigned)(y - era * 400);
  const unsigned doy = (unsigned)((153 * (m > 2 ? m - 3 : m + 9) + 2) / 5 + d - 1);
  const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
  return era * 146097 + (int32_t)doe - 719468;
}

bool parseZone(const char* rule, Zone& out) {
  if (!rule) return false;
  Zone z;
  memset(&z, 0, sizeof z);
  const char* s = rule;
  int32_t west;                                   // POSIX counts west of Greenwich as positive
  if (!readName(s, z.stdName) || !readClock(s, 24, west)) return false;
  z.stdOff = -west;
  z.dstOff = z.stdOff;
  if (*s) {
    if (!readName(s, z.dstName)) return false;
    z.dstOff = z.stdOff + 3600;                   // one hour ahead when the rule names no offset
    if (*s != ',') {
      if (!readClock(s, 24, west)) return false;
      z.dstOff = -west;
    }
    if (*s != ',') return false;
    s++;
    if (!readChange(s, z.toDst) || *s != ',') return false;
    s++;
    if (!readChange(s, z.toStd) || *s != 0) return false;
    z.hasDst = true;
  }
  out = z;
  return true;
}

Local toLocal(const Zone& z, int64_t utc) {
  Local l;
  l.dst = dstAt(z, utc);
  l.offset = l.dst ? z.dstOff : z.stdOff;
  l.name = l.dst ? z.dstName : z.stdName;
  int64_t t = utc + l.offset;
  l.dayNumber = dayOf(t);
  int32_t rest = (int32_t)(t - (int64_t)l.dayNumber * DAY);
  civilFromDays(l.dayNumber, l.year, l.month, l.day);
  l.hour = rest / 3600;
  l.minute = (rest / 60) % 60;
  l.second = rest % 60;
  l.wday = weekdayOf(l.dayNumber);
  return l;
}

int64_t wallToUtc(const Zone& z, int32_t dayNumber, int minuteOfDay) {
  int64_t wall = (int64_t)dayNumber * DAY + (int64_t)minuteOfDay * 60;
  if (!z.hasDst) return wall - z.stdOff;
  int64_t asDst = wall - z.dstOff, asStd = wall - z.stdOff;
  bool dstFits = offsetAt(z, asDst) == z.dstOff;
  bool stdFits = offsetAt(z, asStd) == z.stdOff;
  if (dstFits && stdFits) return asDst < asStd ? asDst : asStd;   // a repeated hour: the first time
  if (dstFits) return asDst;
  if (stdFits) return asStd;
  return nextChange(z, asDst < asStd ? asDst : asStd);            // a skipped hour: the jump
}

bool windowOf(const Zone& z, const Plan& p, int32_t dayNumber, int64_t& start, int64_t& off) {
  if (!hasWindow(p)) return false;
  int wd = weekdayOf(dayNumber);
  if (p.skipWeekends && (wd == 0 || wd == 6)) return false;
  start = wallToUtc(z, dayNumber, p.startMin);
  off = wallToUtc(z, p.startMin < p.offMin ? dayNumber : dayNumber + 1, p.offMin);
  return off > start;
}

bool inWindow(const Zone& z, const Plan& p, int64_t utc) {
  if (!hasWindow(p)) return true;                 // all the time
  int32_t today = toLocal(z, utc).dayNumber;
  for (int32_t d = today - 1; d <= today; d++) {  // yesterday's window may run past midnight
    int64_t start, off;
    if (windowOf(z, p, d, start, off) && utc >= start && utc < off) return true;
  }
  return false;
}

int64_t startAfter(const Zone& z, const Plan& p, int64_t utc) {
  if (!hasWindow(p)) return 0;
  int32_t today = toLocal(z, utc).dayNumber;
  for (int32_t d = today - 1; d <= today + 8; d++) {
    int64_t start, off;
    if (windowOf(z, p, d, start, off) && start > utc) return start;
  }
  return 0;
}

RestingGo decideResting(const RestingIn& in) {
  if (in.settingsAsked) return RestingGo::Pass;   // the hotspot first. It ends with a restart, the clock decides then
  if (!in.enabled) return RestingGo::Start;       // the schedule was switched off: on all the time
  if (in.clock && in.inside) return RestingGo::Start;   // the times changed, or start equals off now
  if (in.placeWaits) return RestingGo::Pass;      // WiFi for the lookup, then resting again
  if (!in.clock) return RestingGo::Start;         // no time to wait for
  return RestingGo::Rest;
}

Start decideStart(const StartIn& in) {
  Start s;
  bool allTheTime = !in.enabled || !in.window || !in.clock;
  bool inside = !allTheTime && in.inside;
  s.byHand = !allTheTime && !inside && in.hand;
  s.run = allTheTime || inside || s.byHand;
  s.why = !in.enabled ? Why::ScheduleOff : !in.window ? Why::AllDay : !in.clock ? Why::NoClock
        : inside ? Why::Inside : s.byHand ? Why::ByHand : Why::Outside;
  // The light starts. The projector is in standby after Resting and after a
  // power-on, and on after everything else (sigh, watchdog, place, settings
  // opened while running). After a flash nobody knows: no IR.
  s.power = s.run && (in.startFlag || in.owed || in.was == State::Resting);
  // Rest. A projector that is on goes off first: the unit was Running, or
  // this start sent Power already. After a power-on it is still in standby.
  s.offFirst = !s.run && !in.owed && (in.was == State::Running || in.startFlag);
  return s;
}

RestingGo restingStep(uint32_t& word, const RestingIn& in) {
  RestingGo go = decideResting(in);
  if (go == RestingGo::Start) word = mark::with(mark::withState(word, State::Running), mark::F_START);
  return go;
}

Start startStep(uint32_t& word, bool startFlag, const Clock& c) {
  StartIn in;
  in.was = mark::stateOf(word);
  in.owed = mark::has(word, mark::F_OWED);
  in.startFlag = startFlag;
  in.hand = mark::has(word, mark::F_HAND);
  in.enabled = c.enabled; in.window = c.window; in.clock = c.clock; in.inside = c.inside;
  Start s = decideStart(in);
  word = mark::without(word, mark::F_HAND | mark::F_OWED);
  word = mark::withState(word, s.run ? State::Running : State::Resting);
  return s;
}

}
