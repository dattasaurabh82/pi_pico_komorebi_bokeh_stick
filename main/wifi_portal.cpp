// wifi_portal.cpp: see wifi_portal.h for the one rule that shapes this file.
// What needs no hardware (what a start does, the check of a save, the JSON,
// when the hotspot closes) is in portal_core.cpp.
#include "wifi_portal.h"
#include <WiFi.h>
#include <WebServer.h>
#include <DNSServer.h>
#include <memory>
#include <new>
#include "hardware/watchdog.h"
#include "config.h"
#include "log.h"
#include "page_data.h"
#include "place.h"
#include "schedule.h"
#include "settings.h"
#include "storage.h"

using Creds = WifiPortal::Creds;

namespace {
// SDK uses watchdog scratch[4..7] for its own reboot magic; [0] is ours.
constexpr uint32_t PORTAL_FLAG = 0x504F5254;   // "PORT"
static_assert(storage::AT_WIFI + sizeof(Creds) <= storage::AT_PLACE, "the WiFi runs into the place");
static_assert(storage::AT_WIFI_TRY + sizeof(Creds) <= storage::BYTES, "the WiFi to try does not fit");

// ---------- the two WiFi records ----------
bool load(int at, uint32_t magic, Creds& c) {
  storage::get(at, c);
  return portal::wifiRecRead(c, magic);
}
void clearTry() {                              // memory only, storage::commit() writes it
  Creds none;
  memset(&none, 0, sizeof none);
  storage::put(storage::AT_WIFI_TRY, none);
}

[[noreturn]] void restart() {
  Serial.flush();
  delay(100);
  rp2040.reboot();
  for (;;) {}
}

bool join(const Creds& c) {
  LOGE("[wifi] joining '%s'\n", c.ssid);
  WiFi.mode(WIFI_STA);
  WiFi.setTimeout(WIFI_CONNECT_TIMEOUT_MS / 2); // begin() blocks up to 2x this
  WiFi.begin(c.ssid, c.pass[0] ? c.pass : nullptr);
  uint32_t t0 = millis();
  while (!WiFi.connected() && millis() - t0 < WIFI_CONNECT_TIMEOUT_MS) delay(50);
  if (WiFi.connected()) {
    LOGE("[wifi] connected to '%s', ip %s\n", c.ssid, WiFi.localIP().toString().c_str());
    return true;
  }
  LOGE("[wifi] could not join '%s' (status %d)\n", c.ssid, WiFi.status());
  return false;
}

// ---------- the hotspot and its page ----------
// The core's WebServer and DNSServer, as in the portal before the settings
// page: every name leads here, every unknown address is sent to the page, so
// phones open it by themselves.
enum class End : uint8_t { Open, Saved, Closed };

WebServer      server(80);
DNSServer      dns;
portal::Nets   nets;
portal::Closer closer;
End            end_ = End::Open;
bool           rescan_ = false;
bool           home_ = false;                  // SETTINGS_TEST_ON_HOME_WIFI: served on the saved WiFi
bool           routes_ = false;
const Creds*   saved_ = nullptr;               // the saved WiFi, its name empty when none
const char*    failed_ = "";                   // a new WiFi that could not be joined
bool           watching_ = false;              // the watchdog runs: the hotspot's loop feeds it

// The watchdog while the hotspot is open. A hang there (the server, a phone
// that sends without end) restarts the unit after 8 s, and it goes back to
// what it was doing. Off again when the hotspot ends: joining a WiFi after it
// blocks longer than the watchdog allows. main.ino starts it again for the light.
void watch(bool on) {
  if (on) rp2040.wdt_begin(WIFI_PORTAL_WATCHDOG_MS);
  else    watchdog_disable();
  watching_ = on;
}
void feed() { if (watching_) rp2040.wdt_reset(); }

IPAddress here() { return home_ ? WiFi.localIP() : WiFi.softAPIP(); }

void sendJson(int code, const char* body) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "application/json", body);
}
void sendOk() { sendJson(200, "{\"ok\":true}"); }

// Scan. Before the hotspot: in STA mode. With the hotspot up (hotspotUp): the radio
// scans beside it, so the phone stays on the hotspot and the page stays open.
// On the home WiFi the connection stays. False: nothing came back, the list is the old one.
bool scan(bool hotspotUp = false) {
  if (!home_ && !hotspotUp) WiFi.mode(WIFI_STA);
  int n = WiFi.scanNetworks(true);             // started, not waited for: the wait below feeds the watchdog
  for (uint32_t t0 = millis(); n < 0 && millis() - t0 < 10000;) { delay(10); feed(); n = WiFi.scanComplete(); }
  if (n < 0) n = 0;                            // still running after 10 s: nothing
  if (hotspotUp && n <= 0) { LOGE("[wifi] scan beside the hotspot: nothing (%d)\n", n); return false; }
  portal::netsClear(nets, saved_->ssid);
  for (int i = 0; i < n; i++) {
    const char* name = WiFi.SSID((uint8_t)i);
    if (!name) continue;
    portal::netsAdd(nets, name, strnlen(name, 32), WiFi.RSSI((uint8_t)i), WiFi.encryptionType((uint8_t)i) == ENC_TYPE_NONE);
  }
  LOGE("[wifi] scan: %d routers, %d networks%s\n", n, nets.n, hotspotUp ? ", the hotspot stayed up" : "");
  return true;
}

void handleRoot() {
  server.sendHeader("Content-Encoding", "gzip");
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html; charset=utf-8", (const char*)PAGE_GZ, PAGE_GZ_LEN);
}

void handleState() {
  closer.sign(millis());
  std::unique_ptr<char[]> json(new (std::nothrow) char[portal::STATE_JSON_MAX]);
  place::Info where;
  memset(&where, 0, sizeof where);
  const settings::Values& v = settings::get();
  portal::State s;
  s.saved = saved_->ssid;
  s.failed = failed_;
  s.nets = &nets;
  s.startMin = v.startMin;
  s.offMin = v.offMin;
  s.weekends = !v.skipWeekends;
  s.zone = v.zone;
  s.hasPlace = place::stored(where);
  s.placeName = where.name;
  s.placeCc = where.cc;
  s.lat = where.lat;
  s.lon = where.lon;
  size_t n = json ? portal::stateJson(s, json.get(), portal::STATE_JSON_MAX) : 0;
  if (!n) { sendJson(500, "{\"ok\":false}"); return; }
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", json.get(), n);
}

// Checks everything first: settings::put() changes what is in memory at once.
void handleSave() {
  closer.sign(millis());
  String value[portal::F_COUNT];
  portal::SaveIn in;
  for (int i = 0; i < portal::F_COUNT; i++) {
    in.f[i] = { nullptr, 0 };
    if (!server.hasArg(portal::FIELD_NAMES[i])) continue;
    value[i] = server.arg(portal::FIELD_NAMES[i]);
    in.f[i] = { value[i].c_str(), value[i].length() };
  }
  portal::SaveOut out;
  const char* wrong = portal::checkSave(in, saved_->ssid, saved_->pass, out);
  if (wrong) {
    LOGE("[wifi] not saved: %s is wrong\n", wrong);
    char answer[48];
    snprintf(answer, sizeof answer, "{\"ok\":false,\"field\":\"%s\"}", wrong);
    sendJson(400, answer);
    return;
  }
  bool ok = settings::put(out.values);
  if (ok && out.place == portal::PlaceDo::Set) {
    place::Info where;
    memset(&where, 0, sizeof where);
    where.lat = out.lat;
    where.lon = out.lon;
    strncpy(where.name, out.name, sizeof(where.name) - 1);
    strncpy(where.cc, out.cc, sizeof(where.cc) - 1);
    ok = place::put(where);
  } else if (ok && out.place == portal::PlaceDo::Auto) {
    place::putAuto();
  }
  if (ok && out.newWifi) storage::put(storage::AT_WIFI_TRY, portal::wifiRec(portal::TRY_MAGIC, out.ssid, out.pass));
  if (!ok || !storage::commit()) {             // memory and flash differ now: the restart makes them the same
    LOGE("[wifi] not saved: the flash could not be written\n");
    sendJson(500, "{\"ok\":false}");
    end_ = End::Saved;
    return;
  }
  if (out.now) schedule::clockFromDevice(out.now);   // the saving device's clock, for a lamp without WiFi
  if (out.newWifi) LOGE("[wifi] saved, '%s' is tried at the next start\n", out.ssid);
  else             LOGE("[wifi] saved, the WiFi stays\n");
  sendOk();
  end_ = End::Saved;
}

void handleScan() {
  closer.sign(millis());
  LOGE("[wifi] scan again\n");
  sendOk();
  rescan_ = true;
}

void handleAlive() {
  if (server.arg("touched") == "1") closer.touch(millis());
  else                              closer.sign(millis());
  sendOk();
}

void handleClose() {
  sendOk();
  end_ = End::Closed;
}

void handleNotFound() {                        // the phones' own questions land here: send them to the page
  server.sendHeader("Location", "http://" + here().toString() + "/", true);
  server.send(302, "text/plain", "");
}

bool open() {
  if (!home_) {
    if (!WiFi.softAP(WIFI_AP_SSID, WIFI_AP_PASS)) { LOGE("[wifi] the hotspot did not open\n"); return false; }
    dns.start(53, "*", WiFi.softAPIP());
    LOGE("[wifi] hotspot '%s' at http://%s/\n", WIFI_AP_SSID, here().toString().c_str());
  } else {
    LOGE("[wifi] test page at http://%s/\n", here().toString().c_str());
  }
  if (!routes_) {
    server.on("/", HTTP_GET, handleRoot);
    server.on("/state", HTTP_GET, handleState);
    server.on("/save", HTTP_POST, handleSave);
    server.on("/scan", HTTP_POST, handleScan);
    server.on("/alive", HTTP_POST, handleAlive);
    server.on("/close", HTTP_POST, handleClose);
    server.onNotFound(handleNotFound);
    routes_ = true;
  }
  server.begin();
  return true;
}

void drop() {
  server.stop();
  if (home_) return;
  dns.stop();
  WiFi.softAPdisconnect(true);
}

// The page, until it is saved, closed, or nobody is there any more.
End hotspot(const Creds& saved, const char* failed) {
  saved_ = &saved;
  failed_ = failed;
  end_ = End::Open;
  rescan_ = false;
  home_ = false;
#if SETTINGS_TEST_ON_HOME_WIFI
  if (saved.ssid[0]) {
    home_ = join(saved);
    if (!home_) LOGE("[wifi] test page: the saved WiFi could not be joined, the hotspot instead\n");
  }
#endif
  scan();
  if (!open()) return End::Closed;
  closer.begin(millis(), WIFI_PORTAL_TIMEOUT_MS, WIFI_PORTAL_IDLE_MS);
  watch(true);
  while (end_ == End::Open) {
    feed();
    if (!home_) dns.processNextRequest();
    server.handleClient();
    if (rescan_) {
      rescan_ = false;
      if (home_) {
        scan();
      } else if (!scan(true)) {                // beside the hotspot first: the phone stays on it
        delay(300);                            // nothing came back: drop the hotspot, scan in STA, bring it back
        drop();
        feed();
        scan();
        feed();
        if (!open()) { watch(false); return End::Closed; }
      }
      closer.sign(millis());                   // a person is clearly there
    }
    portal::Closer::Why why = closer.due(millis());
    if (why == portal::Closer::Why::Nobody)    { LOGE("[wifi] nobody on the page, closing\n"); end_ = End::Closed; }
    if (why == portal::Closer::Why::Forgotten) { LOGE("[wifi] the page was left open, closing\n"); end_ = End::Closed; }
    delay(2);
  }
  delay(500);                                  // let the last answer finish sending
  drop();
  watch(false);
  return end_;
}
}

// ---------- the start ----------
void WifiPortal::requestSettings()   { watchdog_hw->scratch[0] = PORTAL_FLAG; }
bool WifiPortal::settingsRequested() { return watchdog_hw->scratch[0] == PORTAL_FLAG; }
bool WifiPortal::newWifiWaits() {
  Creds c;
  return load(storage::AT_WIFI_TRY, portal::TRY_MAGIC, c);
}

bool WifiPortal::boot(bool freshStart) {
  Serial.begin(115200);
  for (uint32_t t = millis(); !Serial && millis() - t < 2000;) delay(10); // host attached? then log

  bool asked = settingsRequested();
  watchdog_hw->scratch[0] = 0;                 // taken: the next start is a normal one
  Creds fresh;
  bool newWaits = load(storage::AT_WIFI_TRY, portal::TRY_MAGIC, fresh);
  bool saved = load(storage::AT_WIFI, portal::WIFI_MAGIC, creds_);
  if (!saved) memset(&creds_, 0, sizeof creds_);
  LOGE("[wifi] boot: saved %s, to try %s, %s%s\n", saved ? creds_.ssid : "(none)", newWaits ? fresh.ssid : "(none)",
       freshStart ? "fresh start" : "restart", asked ? ", settings asked for" : "");

  portal::Plan p = portal::plan(asked, newWaits, saved, freshStart, schedule::clockKept());
  char failed[33] = "";
  bool joined = false;
  if (p.join == portal::Join::New) {
    joined = join(fresh);
    if (joined) {
      creds_ = portal::wifiRec(portal::WIFI_MAGIC, fresh.ssid, fresh.pass);
      storage::put(storage::AT_WIFI, creds_);
      LOGE("[wifi] '%s' is the saved WiFi now\n", creds_.ssid);
    } else {
      memcpy(failed, fresh.ssid, sizeof failed);
      LOGE("[wifi] '%s' is dropped, the WiFi stays as it was\n", fresh.ssid);
    }
    clearTry();
    if (!storage::commit()) LOGE("[wifi] the flash could not be written\n");   // both records in one write
  } else if (p.join == portal::Join::Saved) {
    joined = join(creds_);
  }
  if (joined) { connected_ = true; return true; }

  if (p.hotspot) {
    End e = hotspot(creds_, failed);
    if (e == End::Saved || p.restartAfter) {
      LOGE("[wifi] restarting\n");
      restart();
    }
    if (p.retrySaved && join(creds_)) { connected_ = true; return true; }
  }
  LOGE("[wifi] starting without WiFi\n");
  WiFi.disconnect();                           // the radio does not go on looking while the video runs
  WiFi.mode(WIFI_OFF);
  connected_ = false;
  return false;
}
