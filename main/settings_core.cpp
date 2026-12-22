// settings_core.cpp: see settings_core.h.
#include "settings_core.h"
#include <string.h>

namespace settings {
namespace {

bool digit(char c)  { return c >= '0' && c <= '9'; }
bool letter(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }

// true when s ends within cap bytes, the end included
bool ends(const char* s, size_t cap) { return memchr(s, 0, cap) != nullptr; }

uint32_t checksum(const Record& r) {          // as the WiFi and place records
  uint32_t h = 2166136261u;
  const uint8_t* p = (const uint8_t*)&r;
  for (size_t i = 0; i < offsetof(Record, check); i++) h = (h ^ p[i]) * 16777619u;
  return h;
}

// ---------- the parts of a POSIX rule. Each moves s behind what it read ----------
bool number(const char*& s, int maxDigits, int lo, int hi) {
  int n = 0, v = 0;
  while (n < maxDigits && digit(*s)) { v = v * 10 + (*s++ - '0'); n++; }
  return n > 0 && !digit(*s) && v >= lo && v <= hi;
}
bool name(const char*& s) {                   // CET, or <+03>
  int n = 0;
  if (*s == '<') {
    s++;
    while (letter(*s) || digit(*s) || *s == '+' || *s == '-') { s++; n++; }
    if (*s != '>') return false;
    s++;
  } else {
    while (letter(*s)) { s++; n++; }
  }
  return n >= 3 && n <= 10;
}
bool clockTime(const char*& s, int maxHours) {   // [+-]h[:mm[:ss]]
  if (*s == '+' || *s == '-') s++;
  if (!number(s, 3, 0, maxHours)) return false;
  for (int i = 0; i < 2 && *s == ':'; i++) { s++; if (!number(s, 2, 0, 59)) return false; }
  return true;
}
bool changeDay(const char*& s) {              // M3.5.0/3, J60, 59
  if (*s == 'M') {
    s++;
    if (!number(s, 2, 1, 12) || *s != '.') return false;
    s++;
    if (!number(s, 1, 1, 5) || *s != '.') return false;
    s++;
    if (!number(s, 1, 0, 6)) return false;
  } else if (*s == 'J') {
    s++;
    if (!number(s, 3, 1, 365)) return false;
  } else if (!number(s, 3, 0, 365)) {
    return false;
  }
  if (*s == '/') { s++; return clockTime(s, 167); }
  return true;
}
}

bool parseTime(const char* s, uint16_t& minutes) {
  if (!s || strnlen(s, 6) != 5) return false;
  if (!digit(s[0]) || !digit(s[1]) || s[2] != ':' || !digit(s[3]) || !digit(s[4])) return false;
  int h = (s[0] - '0') * 10 + (s[1] - '0'), m = (s[3] - '0') * 10 + (s[4] - '0');
  if (h > 23 || m > 59) return false;
  minutes = (uint16_t)(h * 60 + m);
  return true;
}

void formatTime(uint16_t minutes, char out[6]) {
  unsigned h = (minutes / 60) % 24, m = minutes % 60;
  out[0] = (char)('0' + h / 10); out[1] = (char)('0' + h % 10); out[2] = ':';
  out[3] = (char)('0' + m / 10); out[4] = (char)('0' + m % 10); out[5] = 0;
}

bool validZone(const char* s) {
  if (!s) return false;
  size_t n = strnlen(s, sizeof(Values::zone));
  if (n < 2 || n >= sizeof(Values::zone) || !letter(s[0])) return false;
  for (size_t i = 0; i < n; i++)
    if (!letter(s[i]) && !digit(s[i]) && !strchr("/_+-", s[i])) return false;
  return true;
}

bool validRule(const char* s) {
  if (!s) return false;
  size_t n = strnlen(s, sizeof(Values::rule));
  if (n < 4 || n >= sizeof(Values::rule)) return false;
  if (!name(s) || !clockTime(s, 24)) return false;
  if (!*s) return true;                       // no summer time
  if (!name(s)) return false;
  if (*s != ',' && !clockTime(s, 24)) return false;
  if (*s++ != ',' || !changeDay(s)) return false;
  if (*s++ != ',' || !changeDay(s)) return false;
  return *s == 0;
}

const char* firstWrong(const Values& v) {
  if (v.startMin >= 24 * 60) return "start";
  if (v.offMin >= 24 * 60)   return "off";
  if (!ends(v.zone, sizeof v.zone) || (v.zone[0] && !validZone(v.zone))) return "zone";
  if (!ends(v.rule, sizeof v.rule) || !validRule(v.rule)) return "rule";
  return nullptr;
}

Record pack(const Values& v) {
  Record r;
  memset(&r, 0, sizeof r);
  r.magic = REC_MAGIC;
  r.startMin = v.startMin;
  r.offMin = v.offMin;
  r.skipWeekends = v.skipWeekends ? 1 : 0;
  memcpy(r.zone, v.zone, strnlen(v.zone, sizeof(r.zone) - 1));
  memcpy(r.rule, v.rule, strnlen(v.rule, sizeof(r.rule) - 1));
  r.check = checksum(r);
  return r;
}

bool unpack(const Record& r, Values& v) {
  if (r.magic != REC_MAGIC || r.check != checksum(r)) return false;
  Values t;
  memset(&t, 0, sizeof t);
  t.startMin = r.startMin;
  t.offMin = r.offMin;
  t.skipWeekends = r.skipWeekends != 0;
  memcpy(t.zone, r.zone, sizeof t.zone);
  memcpy(t.rule, r.rule, sizeof t.rule);
  if (firstWrong(t)) return false;
  v = t;
  return true;
}
}
