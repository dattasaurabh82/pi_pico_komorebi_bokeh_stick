// projector.cpp: see projector.h. Sending is IRremote's NEC sender: about
// 68 ms of bit-banging on core 0 per key, with interrupts off only for a few
// microseconds at a time. The video core is not affected (tests/ir_dvi_spike).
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

void send(const ProjectorStep& s) {
  STAGE(15);
  IrSender.sendNEC(IR_NEC_ADDRESS, s.key, 0); // one frame, no repeats
  STAGE(0);
  lastSentMs = millis();
  LOGE("[proj] %lu ms: sent %s (NEC 0x%02X 0x%02X)\n",
       (unsigned long)lastSentMs, s.name, IR_NEC_ADDRESS, s.key);
}
}

namespace projector {

void boot(bool coldBoot) {
  if (!coldBoot) { LOGE("[proj] not a power-on: no IR, the projector should still be on\n"); return; }
  IrSender.begin(PIN_IR_LED);
  gpio_set_drive_strength(PIN_IR_LED, GPIO_DRIVE_STRENGTH_12MA); // LED straight on the pin
  if (PROJECTOR_SELECT_INPUT)
    LOGE("[proj] power-on: %s at %lu ms, then %u input keys\n",
         PROJECTOR_POWER.name, (unsigned long)PROJECTOR_POWER.waitMs, (unsigned)N_INPUT);
  else
    LOGE("[proj] power-on: %s at %lu ms, input selection off (the projector finds HDMI itself)\n",
         PROJECTOR_POWER.name, (unsigned long)PROJECTOR_POWER.waitMs);
  while (millis() < PROJECTOR_POWER.waitMs) delay(10);
  send(PROJECTOR_POWER);
  next = 0;
  active = PROJECTOR_SELECT_INPUT && N_INPUT > 0;
  if (!active) LOGE("[proj] done: Power only, the projector should come up on HDMI by itself\n");
}

void tick(uint32_t nowMs) {
  if (!active) return;
  const ProjectorStep& s = PROJECTOR_INPUT_SEQUENCE[next];
  if (nowMs - lastSentMs < s.waitMs) return;
  send(s);
  if (++next >= N_INPUT) {
    active = false;
    LOGE("[proj] done: input keys sent, the projector should be on HDMI\n");
  }
}

}
