// place.cpp: see place.h.
#include "place.h"
#include <WiFi.h>
#include "hardware/powman.h"
#include "config.h"
#include "log.h"
#include "sky.h"
#include "sky_core.h"
#include "storage.h"

namespace {
// ---------- the place stored on the unit ----------
// One of the records in storage.h. Written only before the video starts.
constexpr uint32_t REC_MAGIC = 0x504C4331;      // "PLC1"
struct Rec { uint32_t magic; float lat; float lon; char name[32]; char cc[4]; uint32_t check; };
static_assert(storage::AT_PLACE + sizeof(Rec) <= storage::AT_SETTINGS, "the place runs into the settings");

uint32_t checksum(const Rec& r) {
  uint32_t h = 2166136261u;
  const uint8_t* p = (const uint8_t*)&r;
  for (size_t i = 0; i < offsetof(Rec, check); i++) h = (h ^ p[i]) * 16777619u;
  return h;
}
bool load(Rec& r) {
  storage::get(storage::AT_PLACE, r);
  if (r.magic != REC_MAGIC || r.check != checksum(r)) return false;
  r.name[sizeof(r.name) - 1] = 0; r.cc[sizeof(r.cc) - 1] = 0;
  return r.lat >= -90 && r.lat <= 90 && r.lon >= -180 && r.lon <= 180;
}
void save(const Rec& in) {                      // flash write: before the video only
  Rec r = in;
  r.magic = REC_MAGIC;
  r.check = checksum(r);
  storage::put(storage::AT_PLACE, r);
  storage::commit();
}
void forget() {
  Rec r; memset(&r, 0, sizeof r);
  storage::put(storage::AT_PLACE, r);
  storage::commit();
}

// ---------- a request waiting for the next start ----------
// Power manager scratch registers 1 to 5 (schedule.cpp has 0). They keep
// their content across a restart and touch no flash.
//   [1]     tag | kind | two country letters
//   name:   [2..5] up to 16 letters
//   coords: [2] latitude, [3] longitude (float bits), [4..5] up to 8 letters of label
constexpr uint32_t TAG = 0x5A000000u;
enum : uint8_t { K_NAME = 1, K_COORDS = 2, K_AUTO = 3 };
constexpr size_t NAME_MAX = 16, LABEL_MAX = 8;

// Registers are written as whole 32-bit words: a narrower write to a
// peripheral register gets repeated across the word.
void putText(int firstReg, size_t cap, const char* s) {
  char b[16]; memset(b, 0, sizeof b);
  strncpy(b, s, cap);
  for (size_t i = 0; i < cap / 4; i++) { uint32_t v; memcpy(&v, b + i * 4, 4); powman_hw->scratch[firstReg + i] = v; }
}
void getText(int firstReg, size_t cap, char* out) {
  for (size_t i = 0; i < cap / 4; i++) { uint32_t v = powman_hw->scratch[firstReg + i]; memcpy(out + i * 4, &v, 4); }
  out[cap] = 0;
}
void clearRequest() { for (int i = 1; i <= 5; i++) powman_hw->scratch[i] = 0; }

char* trim(char* s) {
  while (*s == ' ' || *s == '\t') s++;
  size_t n = strlen(s);
  while (n && (s[n - 1] == ' ' || s[n - 1] == '\t' || s[n - 1] == '\r' || s[n - 1] == '\n')) s[--n] = 0;
  return s;
}

// ---------- the city lookup (Open-Meteo geocoding, no key, plain HTTP) ----------
char buf_[2048];

bool httpGet(const char* host, const char* path, size_t* len, uint32_t timeoutMs) {
  WiFiClient c;
  *len = 0;
  if (!c.connect(host, 80)) return false;
  c.printf("GET %s HTTP/1.0\r\nHost: %s\r\nUser-Agent: pi_pico_komorebi\r\nConnection: close\r\n\r\n", path, host);
  uint32_t t0 = millis();
  size_t n = 0;
  while (millis() - t0 < timeoutMs && n < sizeof(buf_) - 1) {
    int a = c.available();
    if (a > 0) {
      int r = c.read((uint8_t*)buf_ + n, min((size_t)a, sizeof(buf_) - 1 - n));
      if (r > 0) n += r;
    } else if (!c.connected()) break;
    else delay(5);
  }
  c.stop();
  buf_[n] = 0;
  *len = n;
  return n > 0;
}

// name: as typed. cc: two letters or empty. Fills lat, lon, name, cc of r.
bool lookup(const char* name, const char* cc, Rec& r) {
  char path[200];
  size_t p = snprintf(path, sizeof path, "%s?count=1&language=en&format=json", SKY_GEOCODE_PATH);
  if (cc[0]) p += snprintf(path + p, sizeof path - p, "&countryCode=%s", cc);
  p += snprintf(path + p, sizeof path - p, "&name=");
  for (const uint8_t* s = (const uint8_t*)name; *s && p < sizeof path - 4; s++) {   // percent-encode
    if (isalnum(*s)) path[p++] = (char)*s;
    else p += snprintf(path + p, sizeof path - p, "%%%02X", *s);
  }
  path[p] = 0;
  size_t len = 0;
  if (!httpGet(SKY_GEOCODE_HOST, path, &len, 8000)) { LOGE("[place] lookup: no answer from %s\n", SKY_GEOCODE_HOST); return false; }
  char* body = strstr(buf_, "\r\n\r\n");
  if (!body || strncmp(buf_, "HTTP/1.", 7) != 0 || !strstr(buf_, " 200 ") || strstr(buf_, " 200 ") > body) {
    LOGE("[place] lookup: the answer was not a 200\n");
    return false;
  }
  body += 4;
  size_t blen = len - (size_t)(body - buf_);
  const char* res = strstr(body, "\"results\"");
  if (!res) return false;                         // no such place
  blen -= (size_t)(res - body);
  float lat, lon;
  if (!sky::jsonNumber(res, blen, "latitude", &lat) || !sky::jsonNumber(res, blen, "longitude", &lon)) return false;
  if (lat < -90 || lat > 90 || lon < -180 || lon > 180) return false;
  memset(&r, 0, sizeof r);
  r.lat = lat; r.lon = lon;
  if (!sky::jsonString(res, blen, "name", r.name, sizeof r.name)) strncpy(r.name, name, sizeof(r.name) - 1);
  sky::jsonString(res, blen, "country_code", r.cc, sizeof r.cc);
  return true;
}

// ---------- what this boot uses, for the status line ----------
enum class Source : uint8_t { Unknown, Network, Config, Unit };
Source src_ = Source::Unknown;
float lat_ = 0, lon_ = 0;
char  name_[40] = {0};

void logPlace(const char* what, const char* name, const char* cc, float lat, float lon, const char* from) {
  LOGE("[place] %s: %s%s%s  %.3f, %.3f (%s)\n", what, name, cc && cc[0] ? ", " : "", cc ? cc : "", lat, lon, from);
}
}

namespace place {

bool request(const char* text) {
  char a[64];
  strncpy(a, text ? text : "", sizeof(a) - 1); a[sizeof(a) - 1] = 0;
  char* s = trim(a);
  if (!*s) {
    LOGE("[place] p needs a place: p Beijing | p Portland, US | p 39.9042 116.4074 Beijing | p auto\n");
    return false;
  }
  if (strcasecmp(s, "auto") == 0) {
    clearRequest();
    powman_hw->scratch[1] = TAG | ((uint32_t)K_AUTO << 16);
    LOGE("[place] asked: forget the place of this unit\n");
    return true;
  }
  // two numbers first: coordinates and a label
  char* e1; float lat = strtof(s, &e1);
  if (e1 != s && (*e1 == ' ' || *e1 == ',' || *e1 == '\t')) {
    char* q = e1; while (*q == ' ' || *q == ',' || *q == '\t') q++;
    char* e2; float lon = strtof(q, &e2);
    if (e2 != q && (*e2 == 0 || *e2 == ' ' || *e2 == ',' || *e2 == '\t')) {
      if (lat < -90 || lat > 90 || lon < -180 || lon > 180) {
        LOGE("[place] refused: latitude is -90 to 90, longitude -180 to 180\n");
        return false;
      }
      char* label = e2; while (*label == ' ' || *label == ',' || *label == '\t') label++;
      label = trim(label);
      if (strlen(label) > LABEL_MAX) LOGE("[place] the label is cut to %u letters\n", (unsigned)LABEL_MAX);
      clearRequest();
      uint32_t la, lo;
      memcpy(&la, &lat, 4); memcpy(&lo, &lon, 4);
      powman_hw->scratch[2] = la;
      powman_hw->scratch[3] = lo;
      putText(4, LABEL_MAX, *label ? label : "by hand");
      powman_hw->scratch[1] = TAG | ((uint32_t)K_COORDS << 16);
      LOGE("[place] asked: %.4f, %.4f\n", lat, lon);
      return true;
    }
  }
  // a city, with or without ", CC"
  char cc[3] = {0, 0, 0};
  char* comma = strrchr(s, ',');
  if (comma) {
    char* c = trim(comma + 1);
    if (strlen(c) == 2 && isalpha((uint8_t)c[0]) && isalpha((uint8_t)c[1])) {
      cc[0] = (char)toupper((uint8_t)c[0]); cc[1] = (char)toupper((uint8_t)c[1]);
      *comma = 0;
      s = trim(s);
    } else {
      LOGE("[place] refused: after the comma a country as two letters, like p Portland, US\n");
      return false;
    }
  }
  if (strlen(s) < 2) { LOGE("[place] refused: the name is too short\n"); return false; }
  if (strlen(s) > NAME_MAX) {
    LOGE("[place] refused: the name is longer than %u letters. Use coordinates: p <latitude> <longitude> <label>\n", (unsigned)NAME_MAX);
    return false;
  }
  clearRequest();
  putText(2, NAME_MAX, s);
  powman_hw->scratch[1] = TAG | ((uint32_t)K_NAME << 16) | ((uint32_t)(uint8_t)cc[0] << 8) | (uint8_t)cc[1];
  LOGE("[place] asked: %s%s%s. Looked up at the next start\n", s, cc[0] ? ", " : "", cc);
  return true;
}

bool pending() { return (powman_hw->scratch[1] & 0xFF000000u) == TAG; }

void boot(SkyClient& sky, bool wifiConnected) {
  if (pending()) {
    uint32_t h = powman_hw->scratch[1];
    uint8_t kind = (h >> 16) & 0xFF;
    if (kind == K_AUTO) {
      forget();
      LOGE("[place] forgotten: no place stored on this unit\n");
    } else if (kind == K_COORDS) {
      Rec r; memset(&r, 0, sizeof r);
      uint32_t a = powman_hw->scratch[2], b = powman_hw->scratch[3];
      memcpy(&r.lat, &a, 4); memcpy(&r.lon, &b, 4);
      getText(4, LABEL_MAX, r.name);
      save(r);
      logPlace("stored on this unit", r.name, "", r.lat, r.lon, "coordinates given");
    } else if (kind == K_NAME) {
      char name[NAME_MAX + 1]; getText(2, NAME_MAX, name);
      char cc[3] = { (char)((h >> 8) & 0xFF), (char)(h & 0xFF), 0 };
      Rec r;
      if (!wifiConnected) {
        LOGE("[place] no WiFi: '%s' cannot be looked up. The place stays as it was\n", name);
      } else if (lookup(name, cc, r)) {
        save(r);
        logPlace("found and stored on this unit", r.name, r.cc, r.lat, r.lon, "looked up");
      } else {
        LOGE("[place] '%s%s%s' was not found. The place stays as it was\n", name, cc[0] ? ", " : "", cc);
      }
    }
    clearRequest();
  }
  Rec r;
  if (load(r)) {
    sky.setPlace(r.lat, r.lon, r.name);
    src_ = Source::Unit; lat_ = r.lat; lon_ = r.lon;
    snprintf(name_, sizeof name_, "%s%s%s", r.name, r.cc[0] ? ", " : "", r.cc);
    logPlace("the sky of", r.name, r.cc, r.lat, r.lon, "stored on this unit");
  } else if (SKY_PLACE_FIXED) {
    sky.setPlace(SKY_PLACE_LAT, SKY_PLACE_LON, SKY_PLACE_NAME);
    src_ = Source::Config; lat_ = SKY_PLACE_LAT; lon_ = SKY_PLACE_LON;
    snprintf(name_, sizeof name_, "%s", SKY_PLACE_NAME);
    logPlace("the sky of", SKY_PLACE_NAME, "", SKY_PLACE_LAT, SKY_PLACE_LON, "fixed in config.h");
  } else {
    src_ = Source::Network;
    LOGE("[place] no place set: the network decides (ip-api)\n");
  }
}

bool stored(Info& out) {
  Rec r;
  if (!load(r)) return false;
  out.lat = r.lat; out.lon = r.lon;
  memcpy(out.name, r.name, sizeof out.name);
  memcpy(out.cc, r.cc, sizeof out.cc);
  return true;
}

bool put(const Info& in) {
  if (!(in.lat >= -90 && in.lat <= 90 && in.lon >= -180 && in.lon <= 180)) return false;
  if (!in.name[0] || !memchr(in.name, 0, sizeof in.name) || !memchr(in.cc, 0, sizeof in.cc)) return false;
  Rec r; memset(&r, 0, sizeof r);
  r.lat = in.lat; r.lon = in.lon;
  strcpy(r.name, in.name); strcpy(r.cc, in.cc);
  r.magic = REC_MAGIC;
  r.check = checksum(r);
  storage::put(storage::AT_PLACE, r);
  return true;
}

void putAuto() {
  Rec r; memset(&r, 0, sizeof r);
  storage::put(storage::AT_PLACE, r);
}

void noteNetwork(const SkyClient& sky) {
  if (src_ != Source::Network || !sky.haveLocation()) return;
  lat_ = sky.location().lat; lon_ = sky.location().lon;
  snprintf(name_, sizeof name_, "%s", sky.location().city);
}

void logStatus(bool resting) {
  if (pending()) LOGE("[place] a new place waits for the next start\n");
  if (resting) {                                  // no boot through the sky layer: read the unit
    Rec r;
    if (load(r))              logPlace("the sky of", r.name, r.cc, r.lat, r.lon, "stored on this unit");
    else if (SKY_PLACE_FIXED) logPlace("the sky of", SKY_PLACE_NAME, "", SKY_PLACE_LAT, SKY_PLACE_LON, "fixed in config.h");
    else                      LOGE("[place] no place set: the network decides at the next start\n");
    return;
  }
  if (src_ == Source::Network && !name_[0]) { LOGE("[place] no place set, and the network gave none: neutral light\n"); return; }
  LOGE("[place] the sky of: %s  %.3f, %.3f (%s)\n", name_, lat_, lon_,
       src_ == Source::Unit ? "stored on this unit" : src_ == Source::Config ? "fixed in config.h" : "from the network");
}

}
