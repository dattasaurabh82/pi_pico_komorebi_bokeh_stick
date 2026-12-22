// projector.cpp: see projector.h. Keys go out through IRremote's sender for
// their protocol (or as raw timings): bit-banging on core 0, about 68 ms for
// an NEC key, with interrupts off only for a few microseconds at a time. The
// video core is not affected (tests/ir_dvi_spike).
#include "projector.h"
#include "config.h"
#include "log.h"
#define NO_LED_FEEDBACK_CODE // the Pico 2 W LED sits on the WiFi chip
#include <IRremote.hpp>
#include "hardware/gpio.h"

namespace {
constexpr size_t N_INPUT = sizeof(PROJECTOR_INPUT_SEQUENCE) / sizeof(PROJECTOR_INPUT_SEQUENCE[0]);
bool active = false;
size_t next = 0;
uint32_t lastSentMs = 0;
bool irReady = false;
uint8_t offLeft = 0;          // off presses still to send

void irBegin() {
  if (irReady) return;
  IrSender.begin(PIN_IR_LED);
  gpio_set_drive_strength(PIN_IR_LED, GPIO_DRIVE_STRENGTH_12MA); // LED straight on the pin
  irReady = true;
}

bool protocolByName(const char* name, decode_type_t& out) {
  for (int i = 0; i <= (int)OTHER; i++) {
    if (strcasecmp(ProtocolNames[i], name) == 0) { out = (decode_type_t)i; return true; }
  }
  return false;
}

void send(const ProjectorStep& s) {
  const ProjectorKey& k = *s.key;
  bool raw = strcmp(k.protocol, "RAW") == 0;
  bool ok = true;
  STAGE(15);
  if (raw) {
    IrSender.sendRaw(k.raw, k.rawLen, 38);
  } else {
    decode_type_t p;
    if (protocolByName(k.protocol, p)) {
      IRData d = {};
      d.protocol = p;
      d.address = k.address;
      d.command = k.command;
      d.flags = IRDATA_FLAGS_EMPTY;
      ok = IrSender.write(&d, (int_fast8_t)s.repeats) != 0;
    } else {
      ok = false;
    }
  }
  STAGE(0);
  lastSentMs = millis();
  if (!ok)
    LOGE("[proj] %lu ms: could not send %s: IRremote cannot send protocol %s\n",
         (unsigned long)lastSentMs, k.name, k.protocol);
  else if (raw)
    LOGE("[proj] %lu ms: sent %s (RAW, %u values)\n", (unsigned long)lastSentMs, k.name, (unsigned)k.rawLen);
  else
    LOGE("[proj] %lu ms: sent %s (%s 0x%02X 0x%02X%s)\n", (unsigned long)lastSentMs, k.name, k.protocol,
         k.address, k.command, s.repeats ? ", held" : "");
}
}

namespace projector {

void boot(bool coldBoot) {
  if (!coldBoot) { LOGE("[proj] not a power-on: no IR, the projector should still be on\n"); return; }
  irBegin();
  if (PROJECTOR_SELECT_INPUT)
    LOGE("[proj] power-on: %s at %lu ms, then %u input keys\n",
         PROJECTOR_POWER.key->name, (unsigned long)PROJECTOR_POWER.waitMs, (unsigned)N_INPUT);
  else
    LOGE("[proj] power-on: %s at %lu ms, input selection off (the projector finds HDMI itself)\n",
         PROJECTOR_POWER.key->name, (unsigned long)PROJECTOR_POWER.waitMs);
  while (millis() < PROJECTOR_POWER.waitMs) delay(10);
  send(PROJECTOR_POWER);
  next = 0;
  active = PROJECTOR_SELECT_INPUT && N_INPUT > 0;
  if (!active) LOGE("[proj] done: Power only, the projector should come up on HDMI by itself\n");
}

void tick(uint32_t nowMs) {
  if (offLeft && nowMs - lastSentMs >= PROJECTOR_OFF_GAP_MS) {
    send(PROJECTOR_POWER);
    if (--offLeft == 0) LOGE("[proj] done: the projector should be off\n");
    return;
  }
  if (!active) return;
  const ProjectorStep& s = PROJECTOR_INPUT_SEQUENCE[next];
  if (nowMs - lastSentMs < s.waitMs) return;
  send(s);
  if (++next >= N_INPUT) {
    active = false;
    LOGE("[proj] done: input keys sent, the projector should be on HDMI\n");
  }
}

void switchOff(uint32_t nowMs) {
  (void)nowMs;
  irBegin();
  active = false;                       // no input keys after this
  LOGE("[proj] switching off: %s x%u, %lu ms apart\n", PROJECTOR_POWER.key->name,
       (unsigned)PROJECTOR_OFF_PRESSES, (unsigned long)PROJECTOR_OFF_GAP_MS);
  send(PROJECTOR_POWER);
  offLeft = PROJECTOR_OFF_PRESSES > 1 ? PROJECTOR_OFF_PRESSES - 1 : 0;
}

bool offBusy() { return offLeft > 0; }

bool busy() { return active || offLeft > 0; }

}
