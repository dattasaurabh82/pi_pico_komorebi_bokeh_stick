// portal_core.h: what the hotspot decides, without the hardware
// (settings_page.md). wifi_portal.cpp does the radio, the server and the
// flash and asks here for everything else.
// No Arduino in here: tests/portal_host runs it on the Mac.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include "settings_core.h"

namespace portal {

// ---------- the WiFi record in flash (storage.h) ----------
// The same shape at two places: AT_WIFI is the WiFi the unit uses, AT_WIFI_TRY
// a new one from the page until it has been joined once.
constexpr uint32_t WIFI_MAGIC = 0x4B4F4D31;   // "KOM1"
constexpr uint32_t TRY_MAGIC  = 0x54525931;   // "TRY1"
struct WifiRec { uint32_t magic; char ssid[33]; char pass[65]; uint32_t check; };
static_assert(sizeof(WifiRec) == 108, "the record's size is part of the flash layout");

WifiRec wifiRec(uint32_t magic, const char* ssid, const char* pass);
// false: no record, a broken one, or one without a name. Ends both texts.
bool wifiRecRead(WifiRec& r, uint32_t magic);

// ---------- what a start does about WiFi ("When the hotspot opens") ----------
enum class Join : uint8_t { None, New, Saved };
struct Plan {
  Join join;           // the WiFi that is tried first
  bool hotspot;        // not joined (or nothing to try): open the hotspot
  bool restartAfter;   // the hotspot ends in a restart, whatever happened on it. false: only a save restarts
  bool retrySaved;     // closed without a save: the saved WiFi once more, then go on with or without it
};
// settingsAsked: the button was held, or s on serial. newWaits: a WiFi from the
// page that was not tried yet. saved: a WiFi is saved. freshStart: nothing ran
// before this start (power-on, first start after a flash). clock: the unit
// holds a time. A lamp without WiFi that got its clock from a device was set
// up already: the first setup does not open again for it.
Plan plan(bool settingsAsked, bool newWaits, bool saved, bool freshStart, bool clock = false);

// ---------- names ----------
bool validUtf8(const char* s, size_t len);

// ---------- the networks of a scan ----------
// Every name once (its strongest signal), strongest first, no empty names and
// none that is not UTF-8. The list is full at NETS_MAX: the weakest falls out,
// but never the saved WiFi, the page has to find it.
constexpr int NETS_MAX = 24;
struct Net  { char ssid[33]; int16_t rssi; bool open; };
struct Nets { Net at[NETS_MAX]; int n; char keep[33]; };
void netsClear(Nets& l, const char* savedSsid);   // "" when none is saved
void netsAdd(Nets& l, const char* ssid, size_t len, int rssi, bool open);
bool netsHas(const Nets& l, const char* ssid);

// ---------- GET /state ----------
struct State {
  const char* saved;       // name of the saved WiFi, "" when none. The password stays here
  const char* failed;      // name of a new WiFi that could not be joined, or ""
  const Nets* nets;
  uint16_t    startMin, offMin;
  bool        weekends;    // true: Saturday and Sunday too
  const char* zone;        // "" when never set on this unit
  bool        hasPlace;    // false: Automatic, the page gets null
  const char* placeName;
  const char* placeCc;
  float       lat, lon;
};
constexpr size_t STATE_JSON_MAX = 6656;   // the longest answer there can be fits (tests/portal_host)
// Writes the JSON and its end. Gives its length, or 0 when cap is too small.
size_t stateJson(const State& s, char* out, size_t cap);

// ---------- POST /save ----------
enum : uint8_t { F_WIFI, F_SSID, F_PASS, F_KEEP_PASS, F_START, F_OFF, F_WEEKENDS,
                 F_ZONE, F_RULE, F_PLACE, F_NAME, F_CC, F_LAT, F_LON, F_NOW, F_COUNT };
extern const char* const FIELD_NAMES[F_COUNT];    // as the page sends them: "wifi", "ssid", ...
struct Field  { const char* s; size_t len; };     // s is nullptr when the field was not sent
struct SaveIn { Field f[F_COUNT]; };              // decoded values, each with an end behind len

enum class PlaceDo : uint8_t { Keep, Auto, Set };
struct SaveOut {
  settings::Values values;
  bool    newWifi;         // true: ssid and pass go into the record to try. false: the WiFi stays
  char    ssid[33];
  char    pass[65];
  PlaceDo place;
  float   lat, lon;        // with PlaceDo::Set
  char    name[32];
  char    cc[4];
  uint32_t now;            // the saving device's clock, seconds since 1970 in UTC. 0: not sent, or not a real time
};
// The device's clock is taken between these two (Nov 2023 and the year 2100).
constexpr uint32_t NOW_MIN = 1700000000u, NOW_MAX = 4102444800u;
// Checks every field. The name of the first wrong one, or nullptr: then out is
// filled and may be stored. savedSsid, savedPass: the saved WiFi, "" when none.
const char* checkSave(const SaveIn& in, const char* savedSsid, const char* savedPass, SaveOut& out);

// ---------- when the hotspot closes ("Closing") ----------
// Nobody: no sign of the page for nobodyMs. Forgotten: a page is open, but
// nothing was changed on it for forgottenMs. millis() may wrap.
class Closer {
public:
  enum class Why : uint8_t { Open, Nobody, Forgotten };
  void begin(uint32_t now, uint32_t nobodyMs, uint32_t forgottenMs);
  void sign(uint32_t now);     // the page asked for something: it is open
  void touch(uint32_t now);    // somebody changed something on it
  Why  due(uint32_t now) const;
private:
  uint32_t nobodyMs_ = 0, forgottenMs_ = 0, lastSign_ = 0, lastTouch_ = 0;
  bool     seen_ = false;      // the page was loaded once
};

// ---------- a POST, before the server reads its body ----------
// The core's WebServer takes a body as long as Content-Length says, and never
// comes back from a multipart body that stops halfway. head: the header lines
// that have arrived (they need not be complete). Only what can be seen is judged.
constexpr size_t BODY_MAX = 2048;                 // a full /save is about 800 bytes
enum class Head : uint8_t { Fine, TooLong, NotAForm };
Head judgeHead(const char* head, size_t len, size_t maxBody);
}
