// Host tests for main/portal_core.{h,cpp}. Build + run:
//   cd tests/portal_host && ./run.sh
// No hardware, no Arduino. Argument: a file for the /state answers, check_state.py
// reads them back with python3's json module.
#include "../../main/portal_core.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

static int fails = 0, checks = 0;
#define CHECK(cond, ...) do { checks++; if (!(cond)) { fails++; printf("  FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

using namespace portal;

// ---------- the form of a save ----------
struct Form {
  std::map<std::string, std::string> v;
  SaveIn in() const {
    SaveIn s;
    for (int i = 0; i < F_COUNT; i++) {
      auto it = v.find(FIELD_NAMES[i]);
      s.f[i] = it == v.end() ? Field{ nullptr, 0 } : Field{ it->second.c_str(), it->second.size() };
    }
    return s;
  }
};
static Form good() {            // everything on the page, a new WiFi and a city
  Form f;
  f.v = { { "wifi", "set" }, { "ssid", "HomeWiFi" }, { "pass", "secret123" }, { "start", "16:00" }, { "off", "21:00" },
          { "weekends", "1" }, { "zone", "Europe/Berlin" }, { "rule", "CET-1CEST,M3.5.0,M10.5.0/3" },
          { "place", "set" }, { "name", "Beijing" }, { "cc", "CN" }, { "lat", "39.9042" }, { "lon", "116.4074" } };
  return f;
}
static const char* SAVED = "OldWiFi";
static const char* SAVED_PASS = "oldpass12";
// The wrong field of a form, "" when it is fine. out stays as it was when a field is wrong.
static std::string wrongOf(const Form& f, SaveOut* out = nullptr, const char* saved = SAVED, const char* savedPass = SAVED_PASS) {
  SaveOut o;
  memset(&o, 0x5A, sizeof o);
  SaveOut before = o;
  const char* w = checkSave(f.in(), saved, savedPass, o);
  if (w) CHECK(memcmp(&o, &before, sizeof o) == 0, "field %s is wrong, but the result was written", w);
  if (out) *out = o;
  return w ? w : "";
}
static Form with(const char* field, const std::string& value) { Form f = good(); f.v[field] = value; return f; }
static Form without(const char* field) { Form f = good(); f.v.erase(field); return f; }

// ---------- /state ----------
static FILE* dump = nullptr;
static std::string hex(const std::string& s) {
  static const char H[] = "0123456789abcdef";
  std::string o;
  for (unsigned char c : s) { o += H[c >> 4]; o += H[c & 15]; }
  return o;
}
// One answer with the name everywhere a name can stand. Line in the file:
// the name in hex, a tab, the JSON.
static std::string stateWith(const std::string& name) {
  Nets nets;
  netsClear(nets, name.c_str());
  netsAdd(nets, name.data(), name.size(), -40, false);
  netsAdd(nets, "plain", 5, -70, true);
  std::string place = name.substr(0, 31);
  State s = { name.c_str(), name.c_str(), &nets, 16 * 60, 21 * 60 + 5, true, "Europe/Berlin", true, place.c_str(), "CN", 39.9042f, -116.4074f };
  std::vector<char> buf(STATE_JSON_MAX);
  size_t n = stateJson(s, buf.data(), buf.size());
  CHECK(n > 0 && n == strlen(buf.data()), "no answer for a name of %zu bytes", name.size());
  for (size_t i = 0; i < n; i++) CHECK((unsigned char)buf[i] >= 0x20, "a raw control byte in the answer at %zu", i);
  std::string json(buf.data(), n);
  if (dump) fprintf(dump, "%s\t%s\n", hex(name).c_str(), json.c_str());
  return json;
}

// The checksum as wifi_portal.cpp wrote it before this step, on its own struct.
struct OldCreds { uint32_t magic; char ssid[33]; char pass[65]; uint32_t check; };
static uint32_t oldChecksum(const OldCreds& c) {
  uint32_t h = 2166136261u;
  const uint8_t* p = (const uint8_t*)&c;
  for (size_t i = 0; i < offsetof(OldCreds, check); i++) h = (h ^ p[i]) * 16777619u;
  return h;
}

int main(int argc, char** argv) {
  if (argc > 1) dump = fopen(argv[1], "w");

  printf("the WiFi record\n");
  {
    CHECK(offsetof(WifiRec, ssid) == 4 && offsetof(WifiRec, pass) == 37 && offsetof(WifiRec, check) == 104, "the record's layout moved");
    OldCreds old;                                  // as a unit in use has it in flash
    memset(&old, 0, sizeof old);
    old.magic = 0x4B4F4D31;
    strncpy(old.ssid, "HomeWiFi", 32);
    strncpy(old.pass, "secret123", 64);
    old.check = oldChecksum(old);
    WifiRec r;
    memcpy(&r, &old, sizeof r);
    CHECK(wifiRecRead(r, WIFI_MAGIC) && !strcmp(r.ssid, "HomeWiFi") && !strcmp(r.pass, "secret123"), "a record of the old firmware is not read");
    WifiRec made = wifiRec(WIFI_MAGIC, "HomeWiFi", "secret123");
    CHECK(memcmp(&made, &old, sizeof made) == 0, "the new record differs from the old firmware's, byte by byte");

    r = wifiRec(TRY_MAGIC, "HomeWiFi", "secret123");
    CHECK(wifiRecRead(r, TRY_MAGIC), "a record to try is not read");
    CHECK(!wifiRecRead(r, WIFI_MAGIC), "a record to try was taken as the saved WiFi");
    r = wifiRec(WIFI_MAGIC, "HomeWiFi", "secret123");
    CHECK(!wifiRecRead(r, TRY_MAGIC), "the saved WiFi was taken as a record to try");
    r = wifiRec(WIFI_MAGIC, "", "secret123");
    CHECK(!wifiRecRead(r, WIFI_MAGIC), "a record without a name was taken");
    r = wifiRec(WIFI_MAGIC, "Cafe", "");
    CHECK(wifiRecRead(r, WIFI_MAGIC) && r.pass[0] == 0, "an open network is not read");
    std::string s32(32, 'n'), p63(63, 'p'), s40(40, 'n'), p70(70, 'p');
    r = wifiRec(WIFI_MAGIC, s32.c_str(), p63.c_str());
    CHECK(wifiRecRead(r, WIFI_MAGIC) && s32 == r.ssid && p63 == r.pass, "32 and 63 bytes did not come back");
    r = wifiRec(WIFI_MAGIC, s40.c_str(), p70.c_str());
    CHECK(wifiRecRead(r, WIFI_MAGIC) && strlen(r.ssid) == 32 && strlen(r.pass) == 64, "too long texts were not cut at the record's size");
    memset(&r, 0xFF, sizeof r); CHECK(!wifiRecRead(r, WIFI_MAGIC), "erased flash was taken as a record");
    memset(&r, 0, sizeof r);    CHECK(!wifiRecRead(r, WIFI_MAGIC) && !wifiRecRead(r, TRY_MAGIC), "zeros were taken as a record");
    for (size_t i = 0; i < sizeof(WifiRec); i++)
      for (int bit = 0; bit < 8; bit++) {
        r = wifiRec(TRY_MAGIC, "HomeWiFi", "secret123");
        ((uint8_t*)&r)[i] ^= (uint8_t)(1 << bit);
        CHECK(!wifiRecRead(r, TRY_MAGIC), "a wrong bit %d in byte %zu was not seen", bit, i);
      }
  }

  printf("what a start does: every row of the table\n");
  {
    struct Row { bool asked, waits, saved, fresh; Join join; bool hotspot, restart, retry; const char* what; };
    const Row rows[] = {
      // asked  new    saved  fresh   join         hotspot restart retry
      { true,  false, false, false, Join::None,  true,  true,  false, "hold or s, nothing saved" },
      { true,  false, false, true,  Join::None,  true,  true,  false, "hold or s, nothing saved, fresh start" },
      { true,  false, true,  false, Join::None,  true,  true,  false, "hold or s, WiFi saved" },
      { true,  false, true,  true,  Join::None,  true,  true,  false, "hold or s, WiFi saved, fresh start" },
      { true,  true,  false, false, Join::None,  true,  true,  false, "hold or s wins over a WiFi to try" },
      { true,  true,  false, true,  Join::None,  true,  true,  false, "hold or s wins over a WiFi to try, fresh start" },
      { true,  true,  true,  false, Join::None,  true,  true,  false, "hold or s wins, WiFi saved" },
      { true,  true,  true,  true,  Join::None,  true,  true,  false, "hold or s wins, WiFi saved, fresh start" },
      { false, true,  false, false, Join::New,   true,  true,  false, "after a save, first WiFi" },
      { false, true,  false, true,  Join::New,   true,  true,  false, "after a save, first WiFi, power was cut" },
      { false, true,  true,  false, Join::New,   true,  true,  false, "after a save, an old WiFi stays behind it" },
      { false, true,  true,  true,  Join::New,   true,  true,  false, "after a save, an old WiFi, power was cut" },
      { false, false, true,  true,  Join::Saved, true,  false, true,  "fresh start, WiFi saved" },
      { false, false, true,  false, Join::Saved, false, false, false, "any other restart, WiFi saved: no hotspot" },
      { false, false, false, true,  Join::None,  true,  false, false, "fresh start, none saved: first setup" },
      { false, false, false, false, Join::None,  false, false, false, "any other restart, none saved: no hotspot" },
    };
    CHECK(sizeof rows / sizeof rows[0] == 16, "not every combination is in the table");
    bool seen[16] = {};
    for (const Row& w : rows) {
      Plan p = plan(w.asked, w.waits, w.saved, w.fresh);
      seen[w.asked * 8 + w.waits * 4 + w.saved * 2 + w.fresh] = true;
      CHECK(p.join == w.join && p.hotspot == w.hotspot && p.restartAfter == w.restart && p.retrySaved == w.retry,
            "%s: join %d hotspot %d restart %d retry %d", w.what, (int)p.join, p.hotspot, p.restartAfter, p.retrySaved);
      CHECK(!p.retrySaved || (p.hotspot && w.saved), "%s: a retry without a hotspot or without a WiFi", w.what);
      CHECK(!p.restartAfter || p.hotspot, "%s: a restart without a hotspot", w.what);
    }
    for (int i = 0; i < 16; i++) CHECK(seen[i], "combination %d is missing", i);
  }

  printf("what a start does: a lamp that has its clock\n");
  {
    // Only the first setup changes: a fresh start with no WiFi saved opens no hotspot when the clock is known.
    Plan p = plan(false, false, false, true, true);
    CHECK(p.join == Join::None && !p.hotspot && !p.restartAfter && !p.retrySaved, "fresh start, none saved, clock known: a hotspot opened");
    for (int i = 0; i < 16; i++) {
      bool asked = i & 8, waits = i & 4, saved = i & 2, fresh = i & 1;
      if (!asked && !waits && !saved && fresh) continue;
      Plan a = plan(asked, waits, saved, fresh, false), b = plan(asked, waits, saved, fresh, true);
      CHECK(a.join == b.join && a.hotspot == b.hotspot && a.restartAfter == b.restartAfter && a.retrySaved == b.retrySaved,
            "combination %d changes with the clock", i);
    }
  }

  printf("names: UTF-8 or not\n");
  {
    for (const char* s : { "", "plain", "Caf\xC3\xA9", "\xE6\x97\xA5\xE6\x9C\xAC", "\xF0\x9F\x8C\xB3 tree", "\xF4\x8F\xBF\xBF", "tab\there" })
      CHECK(validUtf8(s, strlen(s)), "'%s' refused", s);
    for (const char* s : { "\xFF", "\xC3", "\xC3(", "\xE2\x82", "\xC0\xAF", "\xE0\x80\xAF", "\xED\xA0\x80", "\xF4\x90\x80\x80", "\xF8\x88\x80\x80\x80", "\x80", "ok\xA9" })
      CHECK(!validUtf8(s, strlen(s)), "bytes that are not UTF-8 were taken (%s)", hex(s).c_str());
    CHECK(validUtf8("a\0b", 3), "a zero byte is a character too");
  }

  printf("the networks of a scan\n");
  {
    Nets l;
    netsClear(l, "");
    netsAdd(l, "weak", 4, -80, false);
    netsAdd(l, "strong", 6, -40, false);
    netsAdd(l, "middle", 6, -60, true);
    netsAdd(l, "strong", 6, -55, true);       // a second access point, weaker
    netsAdd(l, "weak", 4, -50, true);         // a second one, stronger: it counts, with its own lock
    netsAdd(l, "", 0, -10, false);
    netsAdd(l, "\xFF\xFE", 2, -10, false);
    netsAdd(l, "nul\0in", 6, -10, false);
    netsAdd(l, nullptr, 3, -10, false);
    CHECK(l.n == 3, "%d names instead of 3", l.n);
    CHECK(!strcmp(l.at[0].ssid, "strong") && l.at[0].rssi == -40 && !l.at[0].open, "first is %s %d", l.at[0].ssid, l.at[0].rssi);
    CHECK(!strcmp(l.at[1].ssid, "weak") && l.at[1].rssi == -50 && l.at[1].open, "second is %s %d", l.at[1].ssid, l.at[1].rssi);
    CHECK(!strcmp(l.at[2].ssid, "middle") && l.at[2].rssi == -60 && l.at[2].open, "third is %s %d", l.at[2].ssid, l.at[2].rssi);
    CHECK(netsHas(l, "weak") && !netsHas(l, "nobody") && !netsHas(l, "") && !netsHas(l, nullptr), "netsHas");

    std::string s32(32, 'x'), s33(33, 'y');
    netsAdd(l, s32.data(), 32, -30, false);
    netsAdd(l, s33.data(), 33, -20, false);
    CHECK(l.n == 4 && s32 == l.at[0].ssid, "32 bytes are a name, 33 are not");
    // The radio gives 32 bytes without an end: only len bytes are read (ASan sees one more).
    char* exact = (char*)malloc(32);
    memset(exact, 'z', 32);
    netsAdd(l, exact, 32, -10, false);
    CHECK(l.n == 5 && strlen(l.at[0].ssid) == 32 && l.at[0].ssid[0] == 'z', "a name without an end");
    free(exact);

    netsClear(l, "");
    netsAdd(l, "a", 1, -50, false); netsAdd(l, "b", 1, -50, false); netsAdd(l, "c", 1, -50, false);
    CHECK(!strcmp(l.at[0].ssid, "a") && !strcmp(l.at[1].ssid, "b") && !strcmp(l.at[2].ssid, "c"), "same strength: the order of the scan");

    netsClear(l, "");                              // 60 names: the strongest 24 stay, strongest first
    for (int i = 0; i < 60; i++) {
      char name[16];
      int rssi = -30 - ((i * 37) % 60);            // every strength from -30 to -89 once, mixed up
      snprintf(name, sizeof name, "net%02d", -rssi);
      netsAdd(l, name, strlen(name), rssi, false);
    }
    CHECK(l.n == NETS_MAX, "%d names in a full list", l.n);
    for (int i = 0; i < l.n; i++) CHECK(l.at[i].rssi == -30 - i, "place %d has %d dBm", i, l.at[i].rssi);

    netsClear(l, "home");                          // the saved WiFi is the weakest of 61: it stays, at the end
    netsAdd(l, "home", 4, -95, false);
    for (int i = 0; i < 60; i++) {
      char name[16];
      int rssi = -30 - ((i * 37) % 60);
      snprintf(name, sizeof name, "net%02d", -rssi);
      netsAdd(l, name, strlen(name), rssi, false);
    }
    CHECK(l.n == NETS_MAX && netsHas(l, "home") && !strcmp(l.at[NETS_MAX - 1].ssid, "home"), "the saved WiFi fell out of a full list");
    for (int i = 0; i < NETS_MAX - 1; i++) CHECK(l.at[i].rssi == -30 - i, "with the saved WiFi: place %d has %d dBm", i, l.at[i].rssi);
    netsClear(l, "home");                          // the other way round: it comes last
    for (int i = 0; i < 60; i++) {
      char name[16];
      snprintf(name, sizeof name, "net%02d", 30 + i);
      netsAdd(l, name, strlen(name), -30 - i, false);
    }
    netsAdd(l, "home", 4, -95, false);
    CHECK(l.n == NETS_MAX && !strcmp(l.at[NETS_MAX - 1].ssid, "home") && l.at[NETS_MAX - 2].rssi == -52, "the saved WiFi, found last, is not in a full list");
    netsAdd(l, "late", 4, -94, false);
    CHECK(!netsHas(l, "late") && netsHas(l, "home"), "a weak name pushed its way into a full list");
    netsAdd(l, "loud", 4, -10, false);
    CHECK(l.n == NETS_MAX && !strcmp(l.at[0].ssid, "loud") && netsHas(l, "home") && l.at[NETS_MAX - 2].rssi == -51, "a strong name into a full list");
  }

  printf("the /state answer\n");
  {
    std::string s32;                               // 32 bytes of umlauts
    for (int i = 0; i < 16; i++) s32 += "\xC3\xBC";
    const std::string names[] = {
      "HomeWiFi", "say \"hi\"", "back\\slash", "\\\"", "M\xC3\xBCller's WLAN", "\xF0\x9F\x8C\xB3\xF0\x9F\x92\xA1 lamp", s32,
      "tab\tnew\nline\rret", "\x01\x02\x1F\x7F", "</script><b>&amp;", "{\"ssid\":1}", "'; DROP", "%22%5C+%00", " lead and trail ",
      "\xE6\x97\xA5\xE6\x9C\xAC\xE8\xAA\x9E", std::string(32, '"'), std::string(32, '\\'), std::string(32, '\x01'),
      "\xFF\xFE not UTF-8", "half \xE2\x82", "\xC0\xAF", "",
    };
    for (const std::string& n : names) stateWith(n);

    std::string json = stateWith("HomeWiFi");
    CHECK(json.find("secret") == std::string::npos && json.find("pass") == std::string::npos, "a password in the answer");
    printf("  example: %s\n", json.c_str());

    Nets none;
    netsClear(none, "");
    State empty = { "", "", &none, 0, 0, false, "", false, nullptr, nullptr, 0, 0 };
    char small[256];
    size_t n = stateJson(empty, small, sizeof small);
    CHECK(n && !strcmp(small, "{\"wifi\":{\"saved\":\"\",\"saved_found\":false,\"failed\":\"\",\"networks\":[]},"
                              "\"start\":\"00:00\",\"off\":\"00:00\",\"weekends\":false,\"zone\":\"\",\"place\":null}"), "nothing saved: %s", small);
    if (dump) fprintf(dump, "\t%s\n", small);
    State nulls = { nullptr, nullptr, nullptr, 1439, 1, true, nullptr, true, nullptr, nullptr, -90.0f, 180.0f };
    n = stateJson(nulls, small, sizeof small);
    CHECK(n && strstr(small, "\"place\":{\"name\":\"\",\"cc\":\"\",\"lat\":-90.0000,\"lon\":180.0000}") && strstr(small, "\"start\":\"23:59\""), "no texts at all: %s", small);
    if (dump) fprintf(dump, "\t%s\n", small);
    for (float bad : { NAN, INFINITY, -INFINITY }) {
      State s = { "", "", &none, 0, 0, false, "", true, "x", "CN", bad, 1.0f };
      n = stateJson(s, small, sizeof small);
      CHECK(n && strstr(small, "\"place\":null"), "a latitude that is no number went out: %s", small);
      State t = { "", "", &none, 0, 0, false, "", true, "x", "CN", 1.0f, bad };
      n = stateJson(t, small, sizeof small);
      CHECK(n && strstr(small, "\"place\":null"), "a longitude that is no number went out: %s", small);
    }
    struct { float v; const char* text; } coords[] = { { 0.0f, "0.0000" }, { -0.00001f, "0.0000" }, { 52.52f, "52.5200" }, { -33.8688f, "-33.8688" },
                                                       { 0.5f, "0.5000" }, { -0.5f, "-0.5000" }, { 179.99996f, "180.0000" }, { 9.00006f, "9.0001" }, { 9.00004f, "9.0000" } };
    for (auto& c : coords) {
      State s = { "", "", &none, 0, 0, false, "", true, "x", "CN", 1.0f, c.v };
      stateJson(s, small, sizeof small);
      std::string want = std::string("\"lon\":") + c.text + "}";
      CHECK(strstr(small, want.c_str()), "%f went out as %s", c.v, small);
    }

    // The longest answer there can be: every text full of bytes that take six characters each.
    Nets full;
    std::string worst(32, '\x01');
    netsClear(full, worst.c_str());
    for (int i = 0; i < NETS_MAX; i++) {
      std::string name(32, '\x01');
      name[31] = (char)(0x02 + i);                 // 24 different names
      netsAdd(full, name.data(), 32, -32768, false);
    }
    std::string zone(39, 'z'), place(31, '\x01'), cc(3, '\x01');
    State big = { worst.c_str(), worst.c_str(), &full, 1439, 1439, false, zone.c_str(), true, place.c_str(), cc.c_str(), -89.9999f, -179.9999f };
    std::vector<char> buf(STATE_JSON_MAX);
    size_t longest = stateJson(big, buf.data(), buf.size());
    CHECK(full.n == NETS_MAX && longest > 0, "the longest answer does not fit into STATE_JSON_MAX");
    printf("  longest answer: %zu of %zu bytes\n", longest, STATE_JSON_MAX);
    if (dump && longest) fprintf(dump, "\t%s\n", buf.data());
    // Every buffer that is too small: 0, and not a byte behind it (ASan watches the exact size).
    for (size_t cap = 0; cap <= longest + 1; cap += (cap < 300 || cap + 300 > longest) ? 1 : 97) {
      char* exact = (char*)malloc(cap ? cap : 1);
      size_t got = stateJson(big, exact, cap);
      CHECK(cap > longest ? got == longest : got == 0, "a buffer of %zu bytes gave %zu", cap, got);
      free(exact);
    }
    CHECK(stateJson(big, nullptr, 100) == 0, "no buffer at all");
  }

  printf("a save: the good ones\n");
  {
    SaveOut o;
    Form f = good();
    CHECK(wrongOf(f, &o) == "", "the full form was refused: %s", wrongOf(f).c_str());
    CHECK(o.newWifi && !strcmp(o.ssid, "HomeWiFi") && !strcmp(o.pass, "secret123"), "the new WiFi");
    CHECK(o.values.startMin == 960 && o.values.offMin == 1260 && !o.values.skipWeekends
          && !strcmp(o.values.zone, "Europe/Berlin") && !strcmp(o.values.rule, "CET-1CEST,M3.5.0,M10.5.0/3"), "the times and the zone");
    CHECK(o.place == PlaceDo::Set && !strcmp(o.name, "Beijing") && !strcmp(o.cc, "CN")
          && fabsf(o.lat - 39.9042f) < 1e-4f && fabsf(o.lon - 116.4074f) < 1e-4f, "the place");
    CHECK(settings::firstWrong(o.values) == nullptr, "settings would refuse what the check let through");

    f = good(); f.v["wifi"] = "keep"; f.v.erase("ssid"); f.v.erase("pass");
    f.v["place"] = "keep"; f.v.erase("name"); f.v.erase("cc"); f.v.erase("lat"); f.v.erase("lon");
    f.v["weekends"] = "0"; f.v["start"] = "22:30"; f.v["off"] = "02:15";
    CHECK(wrongOf(f, &o) == "", "times only: %s", wrongOf(f).c_str());
    CHECK(!o.newWifi && !o.ssid[0] && !o.pass[0] && o.place == PlaceDo::Keep && o.values.skipWeekends
          && o.values.startMin == 1350 && o.values.offMin == 135, "times only changed more than the times");
    f.v["ssid"] = std::string(200, 'x'); f.v["pass"] = "short"; f.v["lat"] = "nan"; f.v["name"] = "";
    CHECK(wrongOf(f, &o) == "" && !o.newWifi, "with wifi=keep and place=keep their other fields do not count");
    f = good(); f.v["place"] = "auto"; f.v.erase("name"); f.v.erase("cc"); f.v.erase("lat"); f.v.erase("lon");
    CHECK(wrongOf(f, &o) == "" && o.place == PlaceDo::Auto, "place=auto");
    f = good(); f.v["start"] = "07:00"; f.v["off"] = "07:00";
    CHECK(wrongOf(f, &o) == "" && o.values.startMin == o.values.offMin, "on all day");
    f = with("cc", "cn");
    CHECK(wrongOf(f, &o) == "" && !strcmp(o.cc, "CN"), "small letters for the country");
    f = good(); f.v["extra"] = "ignored";
    CHECK(wrongOf(f) == "", "a field nobody knows");
  }

  printf("a save: the WiFi rules\n");
  {
    SaveOut o;
    Form f = with("ssid", SAVED); f.v["keep_pass"] = "1"; f.v.erase("pass");
    CHECK(wrongOf(f, &o) == "" && !o.newWifi && !o.ssid[0], "the saved WiFi with its saved password changes nothing");
    f.v["pass"] = "whatever";                      // sent along: the saved one counts
    CHECK(wrongOf(f, &o) == "" && !o.newWifi && !o.pass[0], "keep_pass=1 with a password sent too");
    f = with("ssid", "Another"); f.v["keep_pass"] = "1";
    CHECK(wrongOf(f) == "keep_pass", "keep_pass=1 with a name that is not the saved one: %s", wrongOf(f).c_str());
    f = with("ssid", SAVED); f.v["keep_pass"] = "1";
    CHECK(wrongOf(f, nullptr, "", "") == "keep_pass", "keep_pass=1 with no WiFi saved");
    f = with("ssid", SAVED); f.v["pass"] = "brandnew99";
    CHECK(wrongOf(f, &o) == "" && o.newWifi && !strcmp(o.ssid, SAVED) && !strcmp(o.pass, "brandnew99"), "a new password for the saved name is tried");
    f = with("ssid", SAVED); f.v["pass"] = SAVED_PASS;
    CHECK(wrongOf(f, &o) == "" && !o.newWifi, "the saved name with the saved password, typed again: nothing to try");
    f = with("ssid", SAVED); f.v["pass"] = "";
    CHECK(wrongOf(f, &o) == "" && o.newWifi && !o.pass[0], "the saved name, now open: tried");
    CHECK(wrongOf(f, &o, SAVED, "") == "" && !o.newWifi, "the saved open network, chosen again: nothing to try");
    for (const char* k : { "0", "" }) {
      f = good(); f.v["keep_pass"] = k;
      CHECK(wrongOf(f, &o) == "" && o.newWifi, "keep_pass='%s' with a new WiFi", k);
    }
    for (const char* k : { "2", "true", "yes", "11", " 1" }) {
      f = good(); f.v["keep_pass"] = k;
      CHECK(wrongOf(f) == "keep_pass", "keep_pass='%s' was taken", k);
    }
    for (const char* w : { "", "SET", "forget", "keep ", "1" }) CHECK(wrongOf(with("wifi", w)) == "wifi", "wifi='%s' was taken", w);
    CHECK(wrongOf(without("wifi")) == "wifi", "no wifi field");

    // names
    std::string u32, e32;
    for (int i = 0; i < 16; i++) u32 += "\xC3\xA4";               // 16 umlauts, 32 bytes
    for (int i = 0; i < 8; i++) e32 += "\xF0\x9F\x8C\xB3";        // 8 trees, 32 bytes
    for (const std::string& n : { std::string("a"), std::string("say \"hi\""), std::string("back\\slash"), std::string("M\xC3\xBCller's WLAN"),
                                  std::string("\xF0\x9F\x8C\xB3 lamp"), std::string(32, 'x'), u32, e32, std::string(" space "), std::string("a&b=c+d%20") }) {
      CHECK(wrongOf(with("ssid", n), &o) == "" && n == o.ssid, "the name '%s' (%zu bytes) did not come through", n.c_str(), n.size());
    }
    CHECK(wrongOf(with("ssid", std::string(33, 'x'))) == "ssid", "33 bytes");
    CHECK(wrongOf(with("ssid", u32 + "a")) == "ssid", "16 umlauts and a letter are 33 bytes");
    CHECK(wrongOf(with("ssid", e32.substr(0, 31))) == "ssid", "half an emoji");
    CHECK(wrongOf(with("ssid", "")) == "ssid", "an empty name");
    CHECK(wrongOf(with("ssid", "\xFF\xFE")) == "ssid", "a name that is not UTF-8");
    CHECK(wrongOf(with("ssid", std::string("nul\0in", 6))) == "ssid", "a zero byte in the name");
    CHECK(wrongOf(with("ssid", std::string(5000, 'x'))) == "ssid", "5000 bytes");
    CHECK(wrongOf(without("ssid")) == "ssid", "no name with wifi=set");

    // passwords: empty (open) or 8 to 63
    for (size_t n : { 0u, 8u, 9u, 62u, 63u }) {
      std::string p(n, 'p');
      CHECK(wrongOf(with("pass", p), &o) == "" && p == o.pass, "a password of %zu was refused", n);
    }
    for (size_t n : { 1u, 7u, 64u, 65u, 100u, 5000u }) CHECK(wrongOf(with("pass", std::string(n, 'p'))) == "pass", "a password of %zu was taken", n);
    CHECK(wrongOf(with("pass", "p\xC3\xA4ssw\xC3\xB6rt \"\\'&=+%"), &o) == "" && !strcmp(o.pass, "p\xC3\xA4ssw\xC3\xB6rt \"\\'&=+%"), "a password with umlauts and signs");
    CHECK(wrongOf(with("pass", std::string("12345678\0abc", 12))) == "pass", "a zero byte in the password");
    CHECK(wrongOf(without("pass")) == "pass", "no password field with a new WiFi");
  }

  printf("a save: every field missing, empty, too long, wrong\n");
  {
    const char* needed[] = { "wifi", "ssid", "pass", "start", "off", "weekends", "zone", "rule", "place", "name", "cc", "lat", "lon" };
    for (const char* k : needed) {
      CHECK(wrongOf(without(k)) == k, "without %s: '%s'", k, wrongOf(without(k)).c_str());
      if (strcmp(k, "pass") != 0) CHECK(wrongOf(with(k, "")) == k, "%s empty: '%s'", k, wrongOf(with(k, "")).c_str());
      CHECK(wrongOf(with(k, std::string(100, '1'))) == k, "%s with 100 characters: '%s'", k, wrongOf(with(k, std::string(100, '1'))).c_str());
      CHECK(wrongOf(with(k, std::string(100000, 'A'))) == k, "%s with 100000 characters", k);
      CHECK(wrongOf(with(k, std::string("\0", 1))) == k, "%s as one zero byte", k);
      std::string tail = good().v[k] + std::string("\0x", 2);
      CHECK(wrongOf(with(k, tail)) == k, "%s with a zero byte behind the value", k);
    }
    for (const char* t : { "24:00", "16:60", "1:00", "16:0", "16-00", "16:000", "ab:cd", " 6:00", "16:00 ", "1600", "16.00", "-1:00" }) {
      CHECK(wrongOf(with("start", t)) == "start", "start='%s' was taken", t);
      CHECK(wrongOf(with("off", t)) == "off", "off='%s' was taken", t);
    }
    for (const char* w : { "2", "on", "true", "01", "-1", " 1" }) CHECK(wrongOf(with("weekends", w)) == "weekends", "weekends='%s' was taken", w);
    for (const char* z : { "/x/y", "Europe Berlin", "<b>", "Europe/Z\xC3\xBCrich", "a", "a234567890123456789012345678901234567890", "Europe/Berlin\n" })
      CHECK(wrongOf(with("zone", z)) == "zone", "zone='%s' was taken", z);
    CHECK(wrongOf(with("zone", "America/Argentina/ComodRivadavia")) == "", "the longest zone name");
    for (const char* r : { "CET", "CE-1", "CET-1CEST", "CET-1CEST,M3.5.0", "CET-1CEST,M13.5.0,M10.5.0", "CET-1CEST,M3.5.0,M10.5.0/3 ", "CET-25", "<CET-1",
                           "CET-1CEST,M3.5.0/2:00:00,M10.5.0/3:00:00xxxxxxxxx", "CET-1;reboot", "Europe/Berlin" })
      CHECK(wrongOf(with("rule", r)) == "rule", "rule='%s' was taken", r);
    for (const char* r : { "CST-8", "IST-5:30", "<-03>3", "<+1030>-10:30<+11>-11,M10.1.0,M4.1.0", "UTC0" })
      CHECK(wrongOf(with("rule", r)) == "", "rule='%s' was refused", r);
    for (const char* p : { "SET", "none", "keep ", "0" }) CHECK(wrongOf(with("place", p)) == "place", "place='%s' was taken", p);

    // the place
    SaveOut o;
    CHECK(wrongOf(with("name", std::string(31, 'n')), &o) == "" && strlen(o.name) == 31, "a name of 31 bytes");
    CHECK(wrongOf(with("name", std::string(32, 'n'))) == "name", "a name of 32 bytes");
    CHECK(wrongOf(with("name", "S\xC3\xA3o Paulo"), &o) == "" && !strcmp(o.name, "S\xC3\xA3o Paulo"), "a name with a tilde");
    CHECK(wrongOf(with("name", "Xi'an \"west\""), &o) == "" && !strcmp(o.name, "Xi'an \"west\""), "a name with quotes");
    CHECK(wrongOf(with("name", "bad\xFFname")) == "name", "a place name that is not UTF-8");
    CHECK(wrongOf(with("name", "two\nlines")) == "name", "a place name with a line break");
    for (const char* c : { "C", "CHN", "C1", "12", "C ", " C", "\xC3\xA4" }) CHECK(wrongOf(with("cc", c)) == "cc", "cc='%s' was taken", c);

    struct { const char* text; float value; } fine[] = { { "0", 0 }, { "-0", 0 }, { "90", 90 }, { "-90", -90 }, { "39.9042", 39.9042f }, { "-33.8688", -33.8688f },
                                                         { "1e1", 10 }, { "1E-7", 1e-7f }, { "8.9e+1", 89 }, { "00012.50", 12.5f }, { "89.99999999999", 90 } };
    for (auto& c : fine) {
      CHECK(wrongOf(with("lat", c.text), &o) == "" && fabsf(o.lat - c.value) < 1e-4f, "lat=%s: %f", c.text, o.lat);
      CHECK(wrongOf(with("lon", c.text), &o) == "" && fabsf(o.lon - c.value) < 1e-4f, "lon=%s: %f", c.text, o.lon);
    }
    for (const char* t : { "nan", "NaN", "-nan", "nan(1)", "inf", "-inf", "Infinity", "1e999", "-1e999", "1e39", "0x10", "0x1p3", "1,5", "1.", ".5", "+1", "--1", "1e", "1e+",
                           " 1", "1 ", "1\n", "1;2", "one", "12abc", "1.2.3", "1e2e3", "\xD9\xA1", "123456789012345678901234567890123" }) {
      CHECK(wrongOf(with("lat", t)) == "lat", "lat='%s' was taken", t);
      CHECK(wrongOf(with("lon", t)) == "lon", "lon='%s' was taken", t);
    }
    for (const char* t : { "90.0001", "-90.0001", "91", "180", "1e3", "100000000000000000000" }) CHECK(wrongOf(with("lat", t)) == "lat", "lat=%s is out of range", t);
    for (const char* t : { "180.0001", "-180.0001", "181", "360", "1e3" }) CHECK(wrongOf(with("lon", t)) == "lon", "lon=%s is out of range", t);
    CHECK(wrongOf(with("lon", "180"), &o) == "" && o.lon == 180.0f, "lon=180");
    CHECK(wrongOf(with("lon", "-180"), &o) == "" && o.lon == -180.0f, "lon=-180");
    for (const char* t : { "39.9042", "-90", "90", "0" }) {
      wrongOf(with("lat", t), &o);
      CHECK(std::isfinite(o.lat) && o.lat >= -90.0f && o.lat <= 90.0f, "lat=%s left the range as a float", t);
    }

    // Several wrong at once: the first in the order of the form is named.
    Form f = good(); f.v["start"] = "x"; f.v["lon"] = "x"; f.v["pass"] = "short";
    CHECK(wrongOf(f) == "pass", "several wrong: '%s'", wrongOf(f).c_str());
    f.v["pass"] = "longenough";
    CHECK(wrongOf(f) == "start", "several wrong: '%s'", wrongOf(f).c_str());
    f.v["start"] = "10:00";
    CHECK(wrongOf(f) == "lon", "several wrong: '%s'", wrongOf(f).c_str());
    Form nothing;
    CHECK(wrongOf(nothing) == "wifi", "an empty form: '%s'", wrongOf(nothing).c_str());
  }

  printf("a save: the device's clock\n");
  {
    SaveOut o;
    CHECK(wrongOf(good(), &o) == "" && o.now == 0, "no clock sent, but one was taken: %u", o.now);
    CHECK(wrongOf(with("now", "1798000000"), &o) == "" && o.now == 1798000000u, "a real time: %u", o.now);
    for (const char* v : { "", "0", "1700000000", "1699999999", "4102444800", "99999999999", "17980000001", "-1798000000",
                           "1798000000.5", " 1798000000", "1798000000 ", "abc", "0x6B2B4B80", "1e9" }) {
      std::string w = wrongOf(with("now", v), &o);
      CHECK(w == "" && o.now == 0, "now='%s': the save must pass and no clock be taken, got '%s' and %u", v, w.c_str(), o.now);
    }
    CHECK(wrongOf(with("now", "1700000001"), &o) == "" && o.now == 1700000001u, "the first second that counts");
    CHECK(wrongOf(with("now", "4102444799"), &o) == "" && o.now == 4102444799u, "the last second that counts");
    CHECK(wrongOf(with("now", std::string(100000, '1')), &o) == "" && o.now == 0, "a very long value");
    std::string z = std::string("1798000000") + std::string("\0x", 2);
    CHECK(wrongOf(with("now", z), &o) == "" && o.now == 0, "a zero byte behind the value");
    Form f = with("now", "1798000000");
    f.v["start"] = "25:00";
    CHECK(wrongOf(f) == "start", "a wrong start time passed because a clock came with it");
  }

  printf("when the hotspot closes\n");
  {
    const uint32_t NOBODY = 180000, FORGOTTEN = 900000;
    typedef Closer::Why Why;
    for (uint32_t t0 : { 0u, 1000u, 0x7FFFFFF0u, 0xFFFFFFFFu - 1000u, 0xFFFFFFFFu - 179999u, 0xFFFFFFFFu - 180000u, 0xFFFFFFFFu - 500000u, 0xFFFFFFFFu }) {
      Closer c;
      c.begin(t0, NOBODY, FORGOTTEN);              // nobody ever comes
      CHECK(c.due(t0) == Why::Open && c.due(t0 + 1) == Why::Open && c.due(t0 + NOBODY - 1) == Why::Open, "start %u: closed too early", t0);
      CHECK(c.due(t0 + NOBODY) == Why::Nobody && c.due(t0 + NOBODY + 5000) == Why::Nobody, "start %u: not closed after 3 minutes", t0);

      c.begin(t0, NOBODY, FORGOTTEN);              // the page is loaded after 2 minutes, then the phone leaves
      c.sign(t0 + 120000);
      CHECK(c.due(t0 + NOBODY) == Why::Open && c.due(t0 + 120000 + NOBODY - 1) == Why::Open, "start %u: a sign did not start the 3 minutes again", t0);
      CHECK(c.due(t0 + 120000 + NOBODY) == Why::Nobody, "start %u: the phone left, not closed", t0);

      c.begin(t0, NOBODY, FORGOTTEN);              // a page left open, alive every 10 s, never touched
      uint32_t t = t0 + 5000;
      c.sign(t);                                   // first loaded here
      bool early = false;
      for (uint32_t k = 1; k * 10000 < FORGOTTEN; k++) {   // time only runs forward in here, as on the unit
        if (c.due(t + k * 10000 - 1) != Why::Open) early = true;
        c.sign(t + k * 10000);
        if (c.due(t + k * 10000) != Why::Open) early = true;
      }
      CHECK(!early, "start %u: an open page was closed before the 15 minutes", t0);
      CHECK(c.due(t + FORGOTTEN - 1) == Why::Open && c.due(t + FORGOTTEN) == Why::Forgotten, "start %u: a forgotten page is not closed at 15 minutes after it was loaded", t0);

      c.begin(t0, NOBODY, FORGOTTEN);              // touched after 10 minutes: 15 more from there
      c.sign(t);
      for (uint32_t k = 1; k <= 60; k++) c.sign(t + k * 10000);
      c.touch(t + 600000);
      early = false;
      for (uint32_t k = 61; k * 10000 < 600000 + FORGOTTEN; k++) {
        c.sign(t + k * 10000);
        if (c.due(t + k * 10000) != Why::Open) early = true;    // k from 90 on is past the first 15 minutes
      }
      CHECK(!early, "start %u: a change did not start the 15 minutes again", t0);
      CHECK(c.due(t + 600000 + FORGOTTEN - 1) == Why::Open && c.due(t + 600000 + FORGOTTEN) == Why::Forgotten, "start %u: 15 minutes after the last change", t0);

      c.begin(t0, NOBODY, FORGOTTEN);              // a touch is a sign too, and counts as the first load
      c.touch(t0 + 100000);
      CHECK(c.due(t0 + 100000 + NOBODY - 1) == Why::Open && c.due(t0 + 100000 + NOBODY) == Why::Nobody, "start %u: a touch is a sign", t0);

      c.begin(t0, NOBODY, FORGOTTEN);              // signs do not move the long clock
      c.sign(t0);
      for (uint32_t k = 1; k <= 89; k++) c.sign(t0 + k * 10000);
      CHECK(c.due(t0 + 899999) == Why::Open && c.due(t0 + 900000) == Why::Forgotten, "start %u: signs moved the 15 minutes", t0);
    }
    Closer c;                                      // the limits from config.h can be anything
    c.begin(100, 0, 10);
    CHECK(c.due(100) == Why::Nobody, "a limit of 0 closes at once");
  }

  printf("a POST before its body is read\n");
  {
    auto judge = [](const std::string& h, size_t max = BODY_MAX) { return judgeHead(h.data(), h.size(), max); };
    const std::string usual = "Host: 192.168.42.1\r\nConnection: keep-alive\r\nContent-Length: 211\r\nUser-Agent: Mozilla/5.0 (Linux; Android 14)\r\n"
                              "Content-Type: application/x-www-form-urlencoded\r\nAccept: */*\r\nOrigin: http://192.168.42.1\r\n\r\nwifi=keep&start=16%3A00";
    CHECK(judge(usual) == Head::Fine, "a usual POST was refused");
    CHECK(judge("") == Head::Fine && judgeHead(nullptr, 0, BODY_MAX) == Head::Fine && judgeHead(nullptr, 50, BODY_MAX) == Head::Fine, "nothing arrived yet");
    CHECK(judge("\r\n") == Head::Fine && judge("Host: x\r\n\r\n") == Head::Fine, "no body at all");
    CHECK(judge("Content-Length: 0\r\n\r\n") == Head::Fine, "length 0");
    CHECK(judge("Content-Length: 2048\r\n\r\n") == Head::Fine && judge("Content-Length: 2049\r\n\r\n") == Head::TooLong, "the limit itself");
    CHECK(judge("content-length:99999\r\n\r\n") == Head::TooLong && judge("CONTENT-LENGTH:   99999  \r\n") == Head::TooLong, "small and big letters");
    CHECK(judge("Content-Length: 12\n\n") == Head::Fine && judge("Content-Length: 99999\n") == Head::TooLong, "lines without a return");
    for (const char* v : { "-1", "-5", "+5", "abc", "", " ", "12abc", "1 2", "0x10", "4294967296", "99999999999999999999", "18446744073709551617", "1e3" })
      CHECK(judge(std::string("Content-Length: ") + v + "\r\n\r\n") == Head::TooLong, "length '%s' was let through", v);
    CHECK(judge("Content-Length: 10\r\nContent-Length: 99999\r\n\r\n") == Head::TooLong, "two lengths, the second too long");
    CHECK(judge("Content-Length: 9999") == Head::Fine, "half a line is not judged: its end is not there yet");
    CHECK(judge("Host: x\r\n\r\nContent-Length: 99999\r\n") == Head::Fine, "a line in the body is not a header");
    CHECK(judge("X-Content-Length: 99999\r\nContent-Length-X: 99999\r\n\r\n") == Head::Fine, "other names that look alike");
    CHECK(judge("Content-Type: multipart/form-data; boundary=x\r\n\r\n") == Head::NotAForm, "multipart was let through");
    CHECK(judge("content-type:MULTIPART/mixed\r\n") == Head::NotAForm, "multipart in big letters");
    CHECK(judge("Content-Type: text/plain\r\nContent-Length: 5\r\n\r\nhello") == Head::Fine, "plain text");
    CHECK(judge("Content-Type: application/json; x=multipart/\r\n\r\n") == Head::Fine, "multipart somewhere behind");
    std::string junk(4096, '\n');
    CHECK(judge(junk) == Head::Fine, "empty lines only");
    junk.assign(4096, 'A');
    CHECK(judge(junk) == Head::Fine, "one line without an end");
    for (size_t cut = 0; cut <= usual.size(); cut++) {       // any piece of it, in a buffer of exactly that size
      char* exact = (char*)malloc(cut ? cut : 1);
      memcpy(exact, usual.data(), cut);
      CHECK(judgeHead(exact, cut, BODY_MAX) == Head::Fine, "the usual POST, cut at %zu", cut);
      CHECK(judgeHead(exact, cut, 100) == (cut >= 65 ? Head::TooLong : Head::Fine), "the usual POST against a limit of 100, cut at %zu", cut);
      free(exact);
    }
  }

  if (dump) fclose(dump);
  printf("%d checks, %d failed\n", checks, fails);
  return fails ? 1 : 0;
}
