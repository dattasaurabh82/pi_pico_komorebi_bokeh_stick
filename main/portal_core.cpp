// portal_core.cpp: see portal_core.h.
#include "portal_core.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

namespace portal {
namespace {

bool digit(char c)  { return c >= '0' && c <= '9'; }
bool letter(char c) { return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'); }
char lower(char c)  { return (c >= 'A' && c <= 'Z') ? (char)(c + 32) : c; }

uint32_t checksum(const WifiRec& r) {          // as the place and settings records
  uint32_t h = 2166136261u;
  const uint8_t* p = (const uint8_t*)&r;
  for (size_t i = 0; i < offsetof(WifiRec, check); i++) h = (h ^ p[i]) * 16777619u;
  return h;
}

// Bytes of the UTF-8 character at s, 0 when what stands there is not one.
size_t utf8Char(const uint8_t* s, size_t left) {
  if (!left) return 0;
  uint8_t c = s[0];
  if (c < 0x80) return 1;
  size_t n;
  uint32_t cp, least;
  if      ((c & 0xE0) == 0xC0) { n = 2; cp = c & 0x1F; least = 0x80; }
  else if ((c & 0xF0) == 0xE0) { n = 3; cp = c & 0x0F; least = 0x800; }
  else if ((c & 0xF8) == 0xF0) { n = 4; cp = c & 0x07; least = 0x10000; }
  else return 0;
  if (left < n) return 0;
  for (size_t i = 1; i < n; i++) {
    if ((s[i] & 0xC0) != 0x80) return 0;
    cp = (cp << 6) | (s[i] & 0x3F);
  }
  if (cp < least || cp > 0x10FFFF || (cp >= 0xD800 && cp <= 0xDFFF)) return 0;   // too long a form, no character, half a pair
  return n;
}

const char* orEmpty(const char* s) { return s ? s : ""; }

// ---------- JSON into a buffer that cannot overflow ----------
struct Out {
  char*  p;
  size_t cap;
  size_t n;
  bool   full;
  void ch(char c) { if (n + 1 < cap) p[n++] = c; else full = true; }   // one byte stays for the end
  void raw(const char* s) { while (*s) ch(*s++); }
  void flag(bool b) { raw(b ? "true" : "false"); }
  void num(long v) {
    char b[12];
    int i = 0;
    unsigned long u = v < 0 ? 0UL - (unsigned long)v : (unsigned long)v;
    do { b[i++] = (char)('0' + u % 10); u /= 10; } while (u);
    if (v < 0) ch('-');
    while (i) ch(b[--i]);
  }
  // A coordinate with four decimals (11 m). No printf: no locale, no float formatting needed.
  void coord(float v) {
    long t = lroundf(v * 10000.0f);
    if (t < 0) { ch('-'); t = -t; }
    num(t / 10000);
    ch('.');
    long frac = t % 10000;
    ch((char)('0' + frac / 1000)); ch((char)('0' + frac / 100 % 10));
    ch((char)('0' + frac / 10 % 10)); ch((char)('0' + frac % 10));
  }
  // A text with its quotes. A byte that is not UTF-8 becomes the replacement
  // character, so the answer always parses.
  void text(const char* s) {
    static const char HEX_DIGITS[] = "0123456789abcdef";
    const uint8_t* u = (const uint8_t*)s;
    size_t left = strlen(s);
    ch('"');
    while (left) {
      size_t k = utf8Char(u, left);
      if (k == 0) { raw("\\ufffd"); u++; left--; continue; }
      if (k == 1) {
        uint8_t c = *u;
        if (c == '"' || c == '\\') { ch('\\'); ch((char)c); }
        else if (c < 0x20 || c == 0x7F) { raw("\\u00"); ch(HEX_DIGITS[c >> 4]); ch(HEX_DIGITS[c & 15]); }
        else ch((char)c);
      } else {
        for (size_t i = 0; i < k; i++) ch((char)u[i]);
      }
      u += k; left -= k;
    }
    ch('"');
  }
};

// ---------- the parts of a save ----------
bool is(const Field& f, const char* word) {
  size_t n = strlen(word);
  return f.s && f.len == n && memcmp(f.s, word, n) == 0;
}
// The field as a text with an end. False: not sent, too long for buf, or a zero byte in it.
bool text(const Field& f, char* buf, size_t cap) {
  if (!f.s || f.len >= cap || memchr(f.s, 0, f.len)) return false;
  memcpy(buf, f.s, f.len);
  buf[f.len] = 0;
  return true;
}
bool digits(const char*& p) {
  if (!digit(*p)) return false;
  while (digit(*p)) p++;
  return true;
}
// A plain decimal number within -limit to limit: -12.5, 39.9042, 1e-7.
// Not nan, not inf, no hex, no spaces: strtod alone would take those.
bool coordinate(const Field& f, double limit, float& out) {
  char b[32];
  if (!text(f, b, sizeof b)) return false;
  const char* p = b;
  if (*p == '-') p++;
  if (!digits(p)) return false;
  if (*p == '.') { p++; if (!digits(p)) return false; }
  if (*p == 'e' || *p == 'E') {
    p++;
    if (*p == '+' || *p == '-') p++;
    if (!digits(p)) return false;
  }
  if (*p) return false;
  double v = strtod(b, nullptr);
  if (!isfinite(v) || v < -limit || v > limit) return false;   // 1e999 ends here
  out = (float)v;
  return true;
}
bool hasControl(const char* s) {
  for (; *s; s++) if ((uint8_t)*s < 0x20 || *s == 0x7F) return true;
  return false;
}
bool startsNoCase(const char* s, size_t n, const char* word) {
  size_t w = strlen(word);
  if (n < w) return false;
  for (size_t i = 0; i < w; i++) if (lower(s[i]) != word[i]) return false;
  return true;
}
}

// ---------- the WiFi record ----------
WifiRec wifiRec(uint32_t magic, const char* ssid, const char* pass) {
  WifiRec r;
  memset(&r, 0, sizeof r);
  r.magic = magic;
  strncpy(r.ssid, orEmpty(ssid), sizeof(r.ssid) - 1);
  strncpy(r.pass, orEmpty(pass), sizeof(r.pass) - 1);
  r.check = checksum(r);
  return r;
}

bool wifiRecRead(WifiRec& r, uint32_t magic) {
  if (r.magic != magic || r.check != checksum(r)) return false;
  r.ssid[sizeof(r.ssid) - 1] = 0;
  r.pass[sizeof(r.pass) - 1] = 0;
  return r.ssid[0] != 0;
}

// ---------- what a start does ----------
Plan plan(bool settingsAsked, bool newWaits, bool saved, bool freshStart, bool clock) {
  if (settingsAsked) return { Join::None,  true,       true,  false };       // asked for: always, and never back into the light from here
  if (newWaits)      return { Join::New,   true,       true,  false };       // not joined: the hotspot says so
  if (saved)         return { Join::Saved, freshStart, false, freshStart };  // a router may start slower than the lamp
  return               { Join::None,  freshStart && !clock, false, false };  // first setup, on a fresh start only, and not for a lamp that has its clock
}

// ---------- names ----------
bool validUtf8(const char* s, size_t len) {
  const uint8_t* u = (const uint8_t*)s;
  while (len) {
    size_t k = utf8Char(u, len);
    if (!k) return false;
    u += k; len -= k;
  }
  return true;
}

// ---------- the networks of a scan ----------
void netsClear(Nets& l, const char* savedSsid) {
  memset(&l, 0, sizeof l);
  strncpy(l.keep, orEmpty(savedSsid), sizeof(l.keep) - 1);
}

static void netsRemove(Nets& l, int at) {
  for (int i = at; i + 1 < l.n; i++) l.at[i] = l.at[i + 1];
  l.n--;
}

void netsAdd(Nets& l, const char* ssid, size_t len, int rssi, bool open) {
  if (!ssid || len == 0 || len > 32 || memchr(ssid, 0, len) || !validUtf8(ssid, len)) return;
  Net nw;
  memset(&nw, 0, sizeof nw);
  memcpy(nw.ssid, ssid, len);
  nw.rssi = (int16_t)(rssi < -32768 ? -32768 : rssi > 32767 ? 32767 : rssi);
  nw.open = open;

  int same = -1;
  for (int i = 0; i < l.n; i++) if (strcmp(l.at[i].ssid, nw.ssid) == 0) { same = i; break; }
  if (same >= 0) {                              // a second access point of that name: the stronger one counts
    if (nw.rssi <= l.at[same].rssi) return;
    netsRemove(l, same);
  } else if (l.n == NETS_MAX) {                 // full: the weakest goes, but not the saved WiFi
    int out = l.n - 1;
    if (out > 0 && strcmp(l.at[out].ssid, l.keep) == 0) out--;
    bool isSaved = strcmp(nw.ssid, l.keep) == 0;
    if (!isSaved && nw.rssi <= l.at[out].rssi) return;
    netsRemove(l, out);
  }
  int pos = 0;
  while (pos < l.n && l.at[pos].rssi >= nw.rssi) pos++;   // behind those of the same strength: first found stays first
  for (int i = l.n; i > pos; i--) l.at[i] = l.at[i - 1];
  l.at[pos] = nw;
  l.n++;
}

bool netsHas(const Nets& l, const char* ssid) {
  if (!ssid || !ssid[0]) return false;
  for (int i = 0; i < l.n; i++) if (strcmp(l.at[i].ssid, ssid) == 0) return true;
  return false;
}

// ---------- GET /state ----------
size_t stateJson(const State& s, char* out, size_t cap) {
  if (!out || cap == 0) return 0;
  static const Nets NONE = {};
  const Nets& nets = s.nets ? *s.nets : NONE;
  const char* saved = orEmpty(s.saved);
  char t[6];
  Out o = { out, cap, 0, false };
  o.raw("{\"wifi\":{\"saved\":");    o.text(saved);
  o.raw(",\"saved_found\":");        o.flag(netsHas(nets, saved));
  o.raw(",\"failed\":");             o.text(orEmpty(s.failed));
  o.raw(",\"networks\":[");
  for (int i = 0; i < nets.n; i++) {
    if (i) o.ch(',');
    o.raw("{\"ssid\":");   o.text(nets.at[i].ssid);
    o.raw(",\"rssi\":");   o.num(nets.at[i].rssi);
    o.raw(",\"open\":");   o.flag(nets.at[i].open);
    o.ch('}');
  }
  o.raw("]},\"start\":");  settings::formatTime(s.startMin, t); o.text(t);
  o.raw(",\"off\":");      settings::formatTime(s.offMin, t);   o.text(t);
  o.raw(",\"weekends\":"); o.flag(s.weekends);
  o.raw(",\"zone\":");     o.text(orEmpty(s.zone));
  o.raw(",\"place\":");
  if (s.hasPlace && isfinite(s.lat) && isfinite(s.lon)) {
    o.raw("{\"name\":");   o.text(orEmpty(s.placeName));
    o.raw(",\"cc\":");     o.text(orEmpty(s.placeCc));
    o.raw(",\"lat\":");    o.coord(s.lat);
    o.raw(",\"lon\":");    o.coord(s.lon);
    o.ch('}');
  } else {
    o.raw("null");
  }
  o.ch('}');
  if (o.full) return 0;
  out[o.n] = 0;
  return o.n;
}

// ---------- POST /save ----------
const char* const FIELD_NAMES[F_COUNT] = { "wifi", "ssid", "pass", "keep_pass", "start", "off", "weekends",
                                           "zone", "rule", "place", "name", "cc", "lat", "lon", "now" };

const char* checkSave(const SaveIn& in, const char* savedSsid, const char* savedPass, SaveOut& out) {
  const Field* f = in.f;
  SaveOut o;
  memset(&o, 0, sizeof o);
  char b[8];

  // WiFi. keep: it stays. set: a name, and its password or "the saved one".
  if (is(f[F_WIFI], "set")) {
    if (!text(f[F_SSID], o.ssid, sizeof o.ssid) || !o.ssid[0] || !validUtf8(o.ssid, strlen(o.ssid)))
      return FIELD_NAMES[F_SSID];
    const Field& kp = f[F_KEEP_PASS];
    bool keepPass = is(kp, "1");
    if (!keepPass && kp.s && kp.len != 0 && !is(kp, "0")) return FIELD_NAMES[F_KEEP_PASS];
    bool isSaved = savedSsid && savedSsid[0] && strcmp(o.ssid, savedSsid) == 0;
    if (keepPass) {
      if (!isSaved) return FIELD_NAMES[F_KEEP_PASS];        // there is no saved password for that name
    } else {
      if (!text(f[F_PASS], o.pass, sizeof o.pass)) return FIELD_NAMES[F_PASS];
      size_t n = strlen(o.pass);                            // bytes, as the radio counts them
      if (n != 0 && (n < 8 || n > 63)) return FIELD_NAMES[F_PASS];
      o.newWifi = !(isSaved && strcmp(o.pass, orEmpty(savedPass)) == 0);
    }
    if (!o.newWifi) {                                       // the saved WiFi as it is: nothing to try
      memset(o.ssid, 0, sizeof o.ssid);
      memset(o.pass, 0, sizeof o.pass);
    }
  } else if (!is(f[F_WIFI], "keep")) {
    return FIELD_NAMES[F_WIFI];
  }

  // Times, weekends, time zone.
  if (!text(f[F_START], b, sizeof b) || !settings::parseTime(b, o.values.startMin)) return FIELD_NAMES[F_START];
  if (!text(f[F_OFF], b, sizeof b) || !settings::parseTime(b, o.values.offMin))     return FIELD_NAMES[F_OFF];
  if (is(f[F_WEEKENDS], "1"))      o.values.skipWeekends = false;
  else if (is(f[F_WEEKENDS], "0")) o.values.skipWeekends = true;
  else return FIELD_NAMES[F_WEEKENDS];
  if (!text(f[F_ZONE], o.values.zone, sizeof o.values.zone) || !settings::validZone(o.values.zone)) return FIELD_NAMES[F_ZONE];
  if (!text(f[F_RULE], o.values.rule, sizeof o.values.rule) || !settings::validRule(o.values.rule)) return FIELD_NAMES[F_RULE];
  if (const char* wrong = settings::firstWrong(o.values)) return wrong;   // what settings::put() will ask

  // Sky. keep: as it is. auto: where the lamp is. set: a city.
  if (is(f[F_PLACE], "set")) {
    o.place = PlaceDo::Set;
    if (!text(f[F_NAME], o.name, sizeof o.name) || !o.name[0] || !validUtf8(o.name, strlen(o.name)) || hasControl(o.name))
      return FIELD_NAMES[F_NAME];
    if (!text(f[F_CC], o.cc, sizeof o.cc) || strlen(o.cc) != 2 || !letter(o.cc[0]) || !letter(o.cc[1]))
      return FIELD_NAMES[F_CC];
    o.cc[0] = (char)(lower(o.cc[0]) - 32);
    o.cc[1] = (char)(lower(o.cc[1]) - 32);
    if (!coordinate(f[F_LAT], 90.0, o.lat))  return FIELD_NAMES[F_LAT];
    if (!coordinate(f[F_LON], 180.0, o.lon)) return FIELD_NAMES[F_LON];
  } else if (is(f[F_PLACE], "auto")) {
    o.place = PlaceDo::Auto;
  } else if (is(f[F_PLACE], "keep")) {
    o.place = PlaceDo::Keep;
  } else {
    return FIELD_NAMES[F_PLACE];
  }

  // The device's clock. Never a reason to refuse a save: a device with a wrong
  // clock must still be able to set the WiFi. What is not a real time counts as not sent.
  const Field& n = f[F_NOW];
  if (n.s && n.len >= 1 && n.len <= 10) {
    uint64_t v = 0;
    bool ok = true;
    for (size_t i = 0; i < n.len; i++) { if (!digit(n.s[i])) { ok = false; break; } v = v * 10 + (uint64_t)(n.s[i] - '0'); }
    if (ok && v > NOW_MIN && v < NOW_MAX) o.now = (uint32_t)v;
  }
  out = o;
  return nullptr;
}

// ---------- when the hotspot closes ----------
void Closer::begin(uint32_t now, uint32_t nobodyMs, uint32_t forgottenMs) {
  nobodyMs_ = nobodyMs;
  forgottenMs_ = forgottenMs;
  lastSign_ = lastTouch_ = now;
  seen_ = false;
}
void Closer::sign(uint32_t now) {
  lastSign_ = now;
  if (!seen_) { seen_ = true; lastTouch_ = now; }   // loaded for the first time: the long clock starts here
}
void Closer::touch(uint32_t now) {
  sign(now);
  lastTouch_ = now;
}
Closer::Why Closer::due(uint32_t now) const {
  if ((uint32_t)(now - lastSign_) >= nobodyMs_) return Why::Nobody;       // unsigned: right across the wrap
  if (seen_ && (uint32_t)(now - lastTouch_) >= forgottenMs_) return Why::Forgotten;
  return Why::Open;
}

// ---------- a POST, before the server reads its body ----------
Head judgeHead(const char* head, size_t len, size_t maxBody) {
  size_t i = 0;
  while (head && i < len) {
    const char* line = head + i;
    const char* nl = (const char*)memchr(line, '\n', len - i);
    if (!nl) break;                               // the rest of this line has not arrived
    size_t n = (size_t)(nl - line);
    i += n + 1;
    if (n && line[n - 1] == '\r') n--;
    if (n == 0) break;                            // the empty line: behind it is the body
    const char* p = line;
    const char* end = line + n;
    if (startsNoCase(line, n, "content-length:")) {
      p += 15;
      while (p < end && (*p == ' ' || *p == '\t')) p++;
      size_t v = 0;
      int count = 0;
      while (p < end && digit(*p) && count < 10) { v = v * 10 + (size_t)(*p++ - '0'); count++; }
      while (p < end && (*p == ' ' || *p == '\t')) p++;
      if (count == 0 || count > 9 || p != end || v > maxBody) return Head::TooLong;   // also: no number at all
    } else if (startsNoCase(line, n, "content-type:")) {
      p += 13;
      while (p < end && (*p == ' ' || *p == '\t')) p++;
      if (startsNoCase(p, (size_t)(end - p), "multipart/")) return Head::NotAForm;
    }
  }
  return Head::Fine;
}
}
