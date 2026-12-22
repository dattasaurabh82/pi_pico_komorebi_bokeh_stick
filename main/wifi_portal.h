// wifi_portal.h: WiFi at the start, and the unit's own hotspot with the
// settings page (settings_page.md).
//
// HARD RULE (spiked 2026-09-14, tests/core1reset_flash_spike): flash writes
// with PicoDVI running freeze the whole board, even with core1 stopped.
// So everything here runs in setup() BEFORE display.begin(), and the only
// way to change a setting later is a restart into the hotspot, asked for
// through a watchdog scratch register (survives rp2040.reboot(), touches no flash).
#pragma once
#include <Arduino.h>
#include "portal_core.h"

class WifiPortal {
public:
  // WiFi for this start (settings_page.md, "When the hotspot opens"):
  //   the settings were asked for      the hotspot. Saved, closed or left alone:
  //                                    it ends in a restart, never in a return
  //   a new WiFi from the page waits   joined: it becomes the saved WiFi, true.
  //                                    Not joined: the old WiFi stays, the hotspot
  //                                    says so, then a restart
  //   a WiFi is saved                  joined: true
  //   not joined, or none saved        fresh start: the hotspot. A save restarts.
  //                                    Closed without one: the saved WiFi once
  //                                    more, then true or false.
  //                                    Any other start: false at once, no hotspot
  // true: online. false: no WiFi, the radio is off.
  // freshStart: nothing ran before this start (power-on, first start after a flash).
  bool boot(bool freshStart);

  // The settings page was asked for (button held, s on serial). Kept in a
  // watchdog scratch register: set it, restart, boot() opens the hotspot.
  // boot() clears it when it takes it: a crash cannot loop into the hotspot.
  static void requestSettings();
  static bool settingsRequested();

  // A WiFi from the page waits to be tried. A resting unit starts for it at
  // once (schedule.cpp), so a wrong password shows while somebody is still there.
  static bool newWifiWaits();

  bool connected() const { return connected_; }
  const char* ssid() const { return creds_.ssid; }   // the saved WiFi (empty if none)
  const char* pass() const { return creds_.pass; }

  // The record in flash, at storage::AT_WIFI (portal_core.h).
  using Creds = portal::WifiRec;

private:
  bool connected_ = false;
  Creds creds_ = {};
};
