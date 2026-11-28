// config.h — every pin, limit, and tuning constant in one place.
// If you're adjusting the feel of the piece, this is the only file to touch.
#pragma once
#include <stdint.h>

// ---------- Display geometry ----------
constexpr int SCREEN_W = 320;
constexpr int SCREEN_H = 240;

// ---------- Pins (physical pin in parentheses) ----------
constexpr uint8_t PIN_BTN_SURPRISE = 7; // (10) momentary to GND, pull-up
constexpr uint8_t PIN_ENC_A        = 6; // (9)  KY-040 DT  — 3V3 module!
constexpr uint8_t PIN_ENC_B        = 8; // (11) KY-040 CLK
// NOTE: A/B vs CLK/DT assignment is arbitrary for the quadrature decoder —
// swapping them only inverts the rotation direction. If clockwise turns
// the values DOWN after wiring, negate the detents in main.ino
// (params.adjust(selected, -det)) instead of resoldering.
constexpr uint8_t PIN_ENC_SW       = 5; // (7)  encoder push, to GND (was GP9 on the RP2040 build)
// A0 (GP26) stays free-floating: entropy source. DVI Sock owns GP12-19.
// IR LED on GP21: see "Projector" below.

// ---------- Projector: wake it by IR at power-on, pick HDMI if needed ----------
// Our YG300s wait in standby after a power loss. The Pico presses the
// remote's Power key for them and, for projectors that do not find HDMI by
// themselves (the AliExpress YG300s start on their first input), also the
// keys that pick HDMI. IR LED (5 mm, 940 nm, generic): GP21 (pin 27) straight to
// the LED anode, cathode -> GND (pin 28), LED pointed at the projector's IR
// window. No resistor, no transistor (works on our build; the pin's own
// output resistance is all that limits the current).
// Runs only after a real power-on (Pico and projector switched on together),
// never after a sigh, watchdog, portal or flash reboot: Power is one toggle
// code, a second Power would turn the projector off. Not for projectors that
// switch themselves on after a power loss: Power would switch them off.
// Edge case: if the WiFi portal saves a new network, the Pico reboots before
// the sequence is done. Switch everything off and on once after WiFi setup.
// Codes captured with tests/ir_capture. tests/ir_dvi_spike: sending with
// the video running is safe (each key pauses the animation for one frame).
constexpr uint8_t  PIN_IR_LED     = 21;   // (27)
constexpr uint16_t IR_NEC_ADDRESS = 0x00; // all keys of the YG300 remote

// Remote keys, NEC command byte each.
constexpr uint8_t IR_KEY_POWER  = 0xA8;   // on/off, one toggle code
constexpr uint8_t IR_KEY_SOURCE = 0x97;
constexpr uint8_t IR_KEY_UP     = 0x95;
constexpr uint8_t IR_KEY_DOWN   = 0x9A;
constexpr uint8_t IR_KEY_LEFT   = 0x9B;
constexpr uint8_t IR_KEY_RIGHT  = 0x99;
constexpr uint8_t IR_KEY_OK     = 0x9E;
constexpr uint8_t IR_KEY_MENU   = 0x91;
constexpr uint8_t IR_KEY_EXIT   = 0xA4;

// One key and the wait before it: name (for the log), key, wait.
struct ProjectorStep { const char* name; uint8_t key; uint32_t waitMs; };

// Power: always sent, once, in setup() before WiFi. The wait counts from the
// Pico's start: the projector comes out of standby while the Pico joins WiFi.
constexpr ProjectorStep PROJECTOR_POWER = {"Power", IR_KEY_POWER, 3000};

// Input: only for projectors that do not find HDMI by themselves. false: the
// projector gets Power only. The keys go out from loop() with the video
// running; the first wait counts from Power, the others from the key before.
constexpr bool          PROJECTOR_SELECT_INPUT = true;
constexpr ProjectorStep PROJECTOR_INPUT_SEQUENCE[] = {
  {"Source", IR_KEY_SOURCE, 8000}, // projector boot: Source worked 7 s after Power
  {"Up",     IR_KEY_UP,     1500}, // list opens on the first input and wraps: Up = HDMI
  {"OK",     IR_KEY_OK,     1500},
};

// ---------- WiFi (boot-time portal, see wifi_portal.h) ----------
constexpr const char* WIFI_AP_SSID = "komorebi";
constexpr const char* WIFI_AP_PASS = "komorebi";  // WPA2, min 8 chars
constexpr uint32_t WIFI_CONNECT_TIMEOUT_MS = 15000;  // stored network
constexpr uint32_t WIFI_PORTAL_TIMEOUT_MS  = 180000; // then start offline

// ---------- Sky-driven light (see README "A lamp that answers the sky") ----------
// The sky pushes each parameter away from (complement) or toward (mirror)
// the encoder setting. Full swing per parameter when the sky is extreme:
constexpr float SKY_RANGE_WARMTH   = 25.0f;  // points on 0..100
constexpr float SKY_RANGE_BREEZE   = 25.0f;  // points on 0..100
constexpr float SKY_RANGE_DENSITY  = 5.0f;   // dapples
constexpr float SKY_RANGE_CONTRAST = 25.0f;  // points on 0..100 (from cloud/rain: crispness)
constexpr float SKY_RANGE_EXPOSURE = 0.30f;  // palette gain, +-30% mid-tones
constexpr float SKY_INFLUENCE      = 1.0f;   // 0 = off, 1 = full swing. Tuning: start visible.
constexpr float SKY_SLEW_S         = 180.0f; // seconds to travel a full swing (never pops)
constexpr uint32_t DOUBLE_CLICK_MS = 350;    // surprise button: 2nd click flips complement/mirror
constexpr bool     SKY_DEFAULT_COMPLEMENT = true;

// Live network while the video runs? PROVEN 15/16 Sept 2026: WiFi traffic
// under DVI kills the video core within hours; radio off = 16.5 h flawless.
// Keep 0. The weather is refreshed by the "sigh" below instead.
#define SKY_LIVE_NET 0
// The sigh: every SKY_SIGH_MINUTES the light breathes out, the board reboots
// (dials and mode preserved in watchdog scratch registers), fetches fresh
// sky data before the video starts, and breathes back in. ~6 s of dark.
// 0 = never. Sun and season stay live from the clock regardless.
constexpr uint32_t SKY_SIGH_MINUTES = 180;

// ---------- Sky sources (see README "A lamp that answers the sky") ----------
// Plain HTTP on port 80, no TLS. sky_core.cpp reads the fields asked for here.

// Location, once at boot: city-level, from the network's public IP.
constexpr const char* SKY_LOCATION_HOST   = "ip-api.com";
constexpr const char* SKY_LOCATION_PATH   = "/json/";
constexpr const char* SKY_LOCATION_FIELDS = "status,message,lat,lon,city,timezone,offset";

// Weather, at every boot and sigh: current conditions and today's sun times.
constexpr const char* SKY_WEATHER_HOST    = "api.open-meteo.com";
constexpr const char* SKY_WEATHER_PATH    = "/v1/forecast";
constexpr const char* SKY_WEATHER_CURRENT = "cloud_cover,wind_speed_10m,wind_direction_10m,wind_gusts_10m,"
                                            "precipitation,weather_code,is_day,temperature_2m";
constexpr const char* SKY_WEATHER_DAILY   = "sunrise,sunset,daylight_duration";

// Time.
constexpr const char* SKY_NTP_SERVER_1    = "pool.ntp.org";
constexpr const char* SKY_NTP_SERVER_2    = "time.nist.gov";

// ---------- Serial logging ----------
// 1: every interaction and step (clicks, detents, values, 60 s sky line).
// 0: essentials only (boot, fetches, mode flips, errors). Never per-frame.
#define LOG_VERBOSE 1

// ---------- Dapple field ----------
constexpr int N_MAX_DAPPLES = 28;   // hard ceiling (spiked: 36 saturates)
constexpr int DENSITY_MIN   = 8;    // spiked: below this feels empty
constexpr int DENSITY_MAX   = 28;
constexpr int DENSITY_DEFAULT = 16;
constexpr int SPRITE_SIZE   = 96;   // soft radial sprite, px

// ---------- User parameters (0..100 unless noted) ----------
constexpr int WARMTH_DEFAULT = 50;  // 0 = cool daylight, 100 = low amber
constexpr int BREEZE_DEFAULT = 40;  // 0 = near-still, 100 = lively
constexpr int CONTRAST_DEFAULT = 50;// 0 = overcast flat (big, soft, dim pools), 100 = crisp sun
constexpr int PARAM_STEP     = 4;   // warmth/breeze change per detent
// density moves 1 per detent (its own scale)

// ---------- Timing ----------
constexpr float FADE_OUT_S = 0.8f;  // surprise: breathe out
constexpr float FADE_IN_S  = 1.2f;  // surprise: breathe in
constexpr uint32_t DEBOUNCE_MS   = 50;
constexpr uint32_t LONGPRESS_MS  = 600;   // reserved (future: off)
constexpr uint32_t SELECT_TIMEOUT_MS = 30000; // selection falls back to warmth
constexpr float ANNOUNCE_S = 0.9f;  // param self-announcement duration
constexpr float ACT_RAMP_PER_S = 1.2f; // dapple activation fade (density)

// ---------- Vignette (frame-dissolve) ----------
constexpr int VIGNETTE_MARGIN_X = 72; // px of falloff at left/right
constexpr int VIGNETTE_MARGIN_Y = 58; // px of falloff at top/bottom
