// place.h: which sky the piece shows (sky_place.md).
// Not the same as where the unit stands: the on and off times go by the
// schedule's clock (schedule.h). The place decides the sun, the weather and
// the season the light answers to.
//
// Order: the place stored on this unit (set over serial, kept across
// reflashing) > the fixed place in config.h > the network (ip-api, as before).
//
// A place is set with p on serial (schedule.h reads the keys):
//   p Beijing                    a city, looked up at the next start
//   p Portland, US               with a country, two letters
//   p 39.9042 116.4074 Beijing   coordinates and a label, no lookup
//   p auto                       forget it: the config or the network again
// The lookup needs WiFi, and flash is only written before the video starts,
// so a request is kept in scratch registers and taken at the next start.
#pragma once
#include <Arduino.h>

class SkyClient;

namespace place {
// The text after p. Checks it and keeps it for the next start. False: it was
// refused, the log says why.
bool request(const char* text);

// A request waits for the next start.
bool pending();

// Call in setup() after wifi.boot() and before the video. Takes a waiting
// request (looks a city up when WiFi is there, stores the place on the
// unit), then gives the sky layer its place, or none: the network decides.
void boot(SkyClient& sky, bool wifiConnected);

// Call after skyc.bootSync(): what the network said, for the status line.
void noteNetwork(const SkyClient& sky);

// The settings page (wifi_portal.cpp). put() and putAuto() change the record in
// memory, storage::commit() writes it. put() is false when a value is wrong.
struct Info { float lat; float lon; char name[32]; char cc[4]; };
bool stored(Info& out);                 // false: none stored, Automatic
bool put(const Info& in);
void putAuto();

// For ?: the place and where it comes from. resting: read from the unit only.
void logStatus(bool resting);
}
