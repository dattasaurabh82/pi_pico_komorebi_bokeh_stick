// projector.h: wake the projector at power-on and, if it needs it, switch it
// to HDMI, by sending its remote's IR codes. The keys, waits and codes live
// in config.h ("Projector"); this file only plays them.
#pragma once
#include <stdint.h>

namespace projector {
// Call once in setup(), before wifi.boot(). On a cold boot it waits until
// Power's time and sends Power. On any other boot it sends nothing and says
// why.
void boot(bool coldBoot);

// Call every loop(). Sends the input keys when their wait is over (only
// with PROJECTOR_SELECT_INPUT).
void tick(uint32_t nowMs);
}
