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
constexpr size_t N_STEPS = sizeof(PROJECTOR_HDMI_SEQUENCE) / sizeof(PROJECTOR_HDMI_SEQUENCE[0]);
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
  if (!PROJECTOR_IR_ENABLED) { LOGE("[proj] IR input selection off (PROJECTOR_IR_ENABLED false)\n"); return; }
  if (!coldBoot)             { LOGE("[proj] not a power-on: no IR, the projector should still be on HDMI\n"); return; }
  IrSender.begin(PIN_IR_LED);
  gpio_set_drive_strength(PIN_IR_LED, GPIO_DRIVE_STRENGTH_12MA); // LED straight on the pin
  const ProjectorStep& first = PROJECTOR_HDMI_SEQUENCE[0];
  LOGE("[proj] power-on: %u keys to send, %s at %lu ms\n",
       (unsigned)N_STEPS, first.name, (unsigned long)first.waitMs);
  while (millis() < first.waitMs) delay(10);
  send(first);
  next = 1;
  active = next < N_STEPS;
}

void tick(uint32_t nowMs) {
  if (!active) return;
  const ProjectorStep& s = PROJECTOR_HDMI_SEQUENCE[next];
  if (nowMs - lastSentMs < s.waitMs) return;
  send(s);
  if (++next >= N_STEPS) {
    active = false;
    LOGE("[proj] sequence done: the projector should be on HDMI\n");
  }
}

}
