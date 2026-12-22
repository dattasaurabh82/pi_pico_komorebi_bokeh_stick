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
// with PROJECTOR_SELECT_INPUT), and the off presses after switchOff().
void tick(uint32_t nowMs);

// Switch the projector off: Power PROJECTOR_OFF_PRESSES times,
// PROJECTOR_OFF_GAP_MS apart (2 for projectors that ask to confirm). The
// first press goes out now, a second one from tick(). Called at the
// evening schedule's off time (evening_schedule.md).
void switchOff(uint32_t nowMs);

// True while off presses are still to be sent.
bool offBusy();

// True while any key is still to be sent: input keys after a start, or off presses.
bool busy();
}
