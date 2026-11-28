// projector.h: switch the projector to HDMI at power-on by sending its
// remote's IR codes. The sequence and the codes live in config.h
// ("Projector"); this file only plays them.
#pragma once
#include <stdint.h>

namespace projector {
// Call once in setup(), before wifi.boot(). On a cold boot it waits until
// the first row's time and sends that key (Power). On any other boot it
// sends nothing and says why.
void boot(bool coldBoot);

// Call every loop(). Sends the remaining rows when their wait is over.
void tick(uint32_t nowMs);
}
