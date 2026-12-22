// storage.h: what a unit remembers, in the last 4 KB of flash (EEPROM).
//
// A commit erases the whole sector and writes back only the size EEPROM was
// opened with. So the size is set here, once, and nothing else calls
// EEPROM.begin(): a record behind a smaller size would be gone with the next
// WiFi or place that is stored.
//
// HARD RULE: commit only before display.begin(), never with the video running
// (README, "Two hard-won facts").
#pragma once
#include <EEPROM.h>

namespace storage {
constexpr int BYTES       = 512;
constexpr int AT_WIFI     = 0;     // WifiPortal::Creds, 108 bytes (wifi_portal.h)
constexpr int AT_PLACE    = 128;   // the sky's place, 52 bytes (place.cpp)
constexpr int AT_SETTINGS = 256;   // times, weekends, time zone, 104 bytes (settings_core.h)
constexpr int AT_WIFI_TRY = 384;   // a new WiFi until it has worked, 108 bytes

// Reads the sector into memory. Once per start: reading it again would drop
// what was put and not committed yet.
inline void begin() {
  static bool done = false;
  if (done) return;
  done = true;
  EEPROM.begin(BYTES);
}
template <class T> void get(int at, T& t)       { begin(); EEPROM.get(at, t); }
template <class T> void put(int at, const T& t) { begin(); EEPROM.put(at, t); }   // memory only
inline bool commit() { begin(); return EEPROM.commit(); }                         // one write for all puts
}
