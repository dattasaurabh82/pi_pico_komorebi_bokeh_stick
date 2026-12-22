// settings.h: the times, weekends and time zone this unit goes by.
//
// Saved on the unit (settings_page.md) > the values in config.h. A unit
// without saved settings behaves as config.h says.
#pragma once
#include "settings_core.h"

namespace settings {
void begin();                 // call first in setup(): reads the record, says what counts
const Values& get();
bool saved();                 // false: get() is config.h

// Checks and puts the record in memory. storage::commit() writes it, together
// with whatever else was put. Before the video only. False: a value is wrong,
// nothing was put.
bool put(const Values& v);
}
