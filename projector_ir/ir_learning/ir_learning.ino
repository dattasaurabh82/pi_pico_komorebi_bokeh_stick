// ir_learning: the learning program for projector_ir (see ../SPEC.md).
//
// Reports every remote key the IR receiver sees, and sends keys from the
// IR LED when asked. Shows a still test picture on HDMI ("HDMI OK"), so the
// person sees when the projector has reached the HDMI input. No WiFi. Talks
// JSON, one message per line, over USB serial at 115200.
//
// Hardware: Pico 2 W.
//   IR receiver (VS1838B type): OUT -> GP22 (pin 29), VCC -> 3V3 OUT (pin 36),
//   GND -> GND (pin 38).
//   IR LED (5 mm, 940 nm): GP21 (pin 27) straight to the anode, cathode ->
//   GND (pin 28). No resistor.
//
//   Pico DVI Sock, the same as for komorebi (with the J5 5 V wire).
//
// Libraries: IRremote by shirriff, z3t0, ArminJo (tested with 4.7.1),
//   PicoDVI - Adafruit Fork (tested with 1.3.2).
//
// Pico to computer:
//   {"t":"hello","program":"projector_ir learning program","version":3,"receiver_pin":22,"led_pin":21,"picture":true}
//   {"t":"rx","protocol":"NEC","address":"0x00","command":"0xA8","repeat":false}
//   {"t":"rx","protocol":"RAW","seen_as":"UNKNOWN","khz":38,"raw":[9000,4500,560]}
//   {"t":"sent","id":7,"took_us":67800}
//   {"t":"error","msg":"..."}
// Computer to Pico:
//   {"c":"hello"}
//   {"c":"send","id":7,"protocol":"NEC","address":"0x00","command":"0xA8","repeats":0}
//   {"c":"send_raw","id":8,"khz":38,"raw":[9000,4500,560]}

#define NO_LED_FEEDBACK_CODE // the Pico 2 W LED sits on the WiFi chip
#include <IRremote.hpp>
#include <PicoDVI.h>
#include "hardware/gpio.h"

static const uint8_t  PIN_RECEIVE = 22; // (29)
static const uint8_t  PIN_SEND    = 21; // (27)
static const uint16_t RAW_MAX     = 200; // longest raw frame we send (mark and space values)
static const uint8_t  RAW_KHZ     = 38;  // carrier for raw frames: the receiver cannot measure it
static const uint8_t  REPEATS_MAX = 20;
static const int      VERSION     = 3;    // 2: HDMI test picture, 3: renamed from "bridge"

// 320x240, 8-bit paletted, double-buffered, DVI Sock pins (as in main/).
// Drawn once in setup(); core 1 keeps sending it, core 0 only does IR and serial.
DVIGFX8 display(DVI_RES_320x240p60, true, pico_sock_cfg);
static bool picture = false;

static char     line[2048];
static size_t   lineLen = 0;
static bool     lineTooLong = false;
static uint16_t rawSend[RAW_MAX];

// ---------- output ----------

static void sendHello() {
  Serial.printf("{\"t\":\"hello\",\"program\":\"projector_ir learning program\",\"version\":%d,"
                "\"receiver_pin\":%u,\"led_pin\":%u,\"picture\":%s}\n",
                VERSION, PIN_RECEIVE, PIN_SEND, picture ? "true" : "false");
}

static void sendError(const char* msg) {
  Serial.printf("{\"t\":\"error\",\"msg\":\"%s\"}\n", msg);
}

// Frames no protocol decoder can rebuild from address and command go out as
// raw timings. The distance/width decoders recognise many unknown remotes,
// but write() cannot send them back from address and command alone.
static bool sendAsRaw(decode_type_t p) {
  return p == UNKNOWN || p == PULSE_DISTANCE || p == PULSE_WIDTH;
}

static void reportReceived() {
  IRData& d = IrReceiver.decodedIRData;
  if (d.flags & IRDATA_FLAGS_WAS_OVERFLOW) {
    sendError("frame too long for the receive buffer");
    return;
  }
  if (sendAsRaw(d.protocol)) {
    // rawbuf[0] is unused; values from 1 on alternate mark, space, mark ...
    Serial.printf("{\"t\":\"rx\",\"protocol\":\"RAW\",\"seen_as\":\"%s\",\"khz\":%u,\"raw\":[",
                  ProtocolNames[d.protocol], RAW_KHZ);
    for (IRRawlenType i = 1; i < d.rawlen; i++) {
      uint32_t us = (uint32_t)IrReceiver.irparams.rawbuf[i] * MICROS_PER_TICK;
      Serial.printf(i == 1 ? "%lu" : ",%lu", (unsigned long)us);
    }
    Serial.print("]}\n");
    return;
  }
  Serial.printf("{\"t\":\"rx\",\"protocol\":\"%s\",\"address\":\"0x%02X\",\"command\":\"0x%02X\",\"repeat\":%s}\n",
                ProtocolNames[d.protocol], d.address, d.command,
                (d.flags & IRDATA_FLAGS_IS_REPEAT) ? "true" : "false");
}

// ---------- reading one message ----------
// Only the flat messages above, no JSON library needed.

// Points just past "key": in the line, or nullptr.
static const char* field(const char* key) {
  char pattern[24];
  snprintf(pattern, sizeof pattern, "\"%s\"", key);
  const char* p = strstr(line, pattern);
  if (!p) return nullptr;
  p += strlen(pattern);
  while (*p == ' ' || *p == '\t') p++;
  if (*p != ':') return nullptr;
  p++;
  while (*p == ' ' || *p == '\t') p++;
  return p;
}

static bool textField(const char* key, char* out, size_t outSize) {
  const char* p = field(key);
  if (!p || *p != '"') return false;
  p++;
  size_t n = 0;
  while (*p && *p != '"' && n + 1 < outSize) out[n++] = *p++;
  out[n] = 0;
  return *p == '"';
}

// A number, plain (7) or as a hex string ("0xA8").
static bool numberField(const char* key, long& value) {
  const char* p = field(key);
  if (!p) return false;
  if (*p == '"') p++;
  char* end;
  value = strtol(p, &end, 0);
  return end != p;
}

static int rawField(const char* key) { // count, or -1
  const char* p = field(key);
  if (!p || *p != '[') return -1;
  p++;
  int n = 0;
  while (true) {
    while (*p == ' ' || *p == ',') p++;
    if (*p == ']') return n;
    if (n >= RAW_MAX) return -2;
    char* end;
    long v = strtol(p, &end, 10);
    if (end == p || v <= 0 || v > 65535) return -1;
    rawSend[n++] = (uint16_t)v;
    p = end;
  }
}

static bool protocolByName(const char* name, decode_type_t& out) {
  for (int i = 0; i <= (int)OTHER; i++) {
    if (strcasecmp(ProtocolNames[i], name) == 0) { out = (decode_type_t)i; return true; }
  }
  return false;
}

// ---------- sending ----------
// The receiver is stopped while the LED is on, so we do not hear ourselves,
// and stays off a little longer: right after the LED stops, a receiver next
// to it still reports one short frame ("raw":[150]) while it settles.
static const uint32_t SETTLE_AFTER_SEND_MS = 50;

static void sendKey() {
  long id = 0, address = 0, command = 0, repeats = 0;
  char name[24];
  decode_type_t protocol;
  numberField("id", id);
  numberField("repeats", repeats);
  if (!textField("protocol", name, sizeof name)) { sendError("send: protocol missing"); return; }
  if (!protocolByName(name, protocol) || sendAsRaw(protocol)) { sendError("send: protocol not sendable, use send_raw"); return; }
  if (!numberField("address", address) || !numberField("command", command)) { sendError("send: address or command missing"); return; }
  if (repeats < 0) repeats = 0;
  if (repeats > REPEATS_MAX) repeats = REPEATS_MAX;

  IRData d = {};
  d.protocol = protocol;
  d.address  = (uint16_t)address;
  d.command  = (uint16_t)command;
  d.flags    = IRDATA_FLAGS_EMPTY;

  IrReceiver.stop();
  uint32_t t0 = micros();
  size_t ok = IrSender.write(&d, (int_fast8_t)repeats);
  uint32_t took = micros() - t0;
  delay(SETTLE_AFTER_SEND_MS);
  IrReceiver.start();

  if (!ok) { sendError("send: IRremote cannot send this protocol"); return; }
  Serial.printf("{\"t\":\"sent\",\"id\":%ld,\"took_us\":%lu}\n", id, (unsigned long)took);
}

static void sendRawKey() {
  long id = 0, khz = RAW_KHZ;
  numberField("id", id);
  numberField("khz", khz);
  if (khz < 30 || khz > 60) { sendError("send_raw: khz out of range (30 to 60)"); return; }
  int n = rawField("raw");
  if (n == -2) { sendError("send_raw: more than 200 values"); return; }
  if (n <= 0) { sendError("send_raw: raw missing or not numbers"); return; }

  IrReceiver.stop();
  uint32_t t0 = micros();
  IrSender.sendRaw(rawSend, (uint_fast16_t)n, (uint_fast8_t)khz);
  uint32_t took = micros() - t0;
  delay(SETTLE_AFTER_SEND_MS);
  IrReceiver.start();

  Serial.printf("{\"t\":\"sent\",\"id\":%ld,\"took_us\":%lu}\n", id, (unsigned long)took);
}

static void handleLine() {
  char cmd[16];
  if (!textField("c", cmd, sizeof cmd)) { sendError("no \\\"c\\\" in message"); return; }
  if      (strcmp(cmd, "hello") == 0)    sendHello();
  else if (strcmp(cmd, "send") == 0)     sendKey();
  else if (strcmp(cmd, "send_raw") == 0) sendRawKey();
  else sendError("unknown command");
}

static void readSerial() {
  while (Serial.available()) {
    char ch = (char)Serial.read();
    if (ch == '\r') continue;
    if (ch == '\n') {
      line[lineLen] = 0;
      if (lineTooLong) sendError("message too long");
      else if (lineLen > 0) handleLine();
      lineLen = 0;
      lineTooLong = false;
      continue;
    }
    if (lineLen + 1 < sizeof line) line[lineLen++] = ch;
    else lineTooLong = true;
  }
}

// ---------- the test picture ----------

static void centred(const char* text, int y, uint8_t size, uint8_t colour) {
  display.setTextSize(size);
  display.setTextColor(colour);
  int w = (int)strlen(text) * 6 * size;          // built-in font: 6 x 8 px per character
  display.setCursor((display.width() - w) / 2, y);
  display.print(text);
}

static void drawTestPicture() {
  enum : uint8_t { BLACK, WHITE, GREY, RED, GREEN, BLUE, AMBER };
  display.setColor(BLACK, 0, 0, 0);
  display.setColor(WHITE, 255, 255, 255);
  display.setColor(GREY, 90, 90, 90);
  display.setColor(RED, 230, 40, 40);
  display.setColor(GREEN, 40, 200, 70);
  display.setColor(BLUE, 50, 90, 230);
  display.setColor(AMBER, 255, 170, 40);
  display.swap(false, true);                      // palette into both buffers

  int w = display.width(), h = display.height();
  display.fillScreen(BLACK);
  display.drawRect(0, 0, w, h, WHITE);            // the edges: is the whole frame on the wall?
  display.drawRect(2, 2, w - 4, h - 4, GREY);
  centred("HDMI OK", 70, 5, WHITE);
  centred("projector_ir learning program", 128, 1, GREY);
  int bw = 40, bx = (w - 4 * bw) / 2, by = 160;   // colour bars
  display.fillRect(bx, by, bw, 30, RED);
  display.fillRect(bx + bw, by, bw, 30, GREEN);
  display.fillRect(bx + 2 * bw, by, bw, 30, BLUE);
  display.fillRect(bx + 3 * bw, by, bw, 30, AMBER);
  display.swap(true, false);                      // show it, same picture in both buffers
}

// ---------- setup / loop ----------

void setup() {
  // Video first, like main/: begin() sets the 252 MHz clock the TMDS output needs.
  picture = display.begin();
  if (picture) drawTestPicture();

  Serial.begin(115200);
  for (uint32_t t = millis(); !Serial && millis() - t < 3000;) delay(10);

  IrReceiver.begin(PIN_RECEIVE, DISABLE_LED_FEEDBACK);
  IrSender.begin(PIN_SEND);
  pinMode(PIN_SEND, OUTPUT);
  digitalWrite(PIN_SEND, LOW);
  gpio_set_drive_strength(PIN_SEND, GPIO_DRIVE_STRENGTH_12MA); // LED straight on the pin

  sendHello();
}

void loop() {
  readSerial();
  if (IrReceiver.decode()) {
    reportReceived();
    IrReceiver.resume();
  }
}
