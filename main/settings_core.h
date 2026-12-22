// settings_core.h: the settings of a unit, their checks and their record.
// No Arduino in here: tests/settings_host runs it on the Mac.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace settings {

struct Values {
  uint16_t startMin;       // minutes after midnight: light and projector on
  uint16_t offMin;         // both off. Same as startMin: on all day
  bool     skipWeekends;   // true: no Saturday, no Sunday
  char     zone[40];       // "Europe/Berlin". Empty: never set on this unit
  char     rule[48];       // POSIX rule of that zone, "CET-1CEST,M3.5.0,M10.5.0/3"
};

// "16:00" to minutes and back. Two digits each, 00:00 to 23:59.
bool parseTime(const char* s, uint16_t& minutes);
void formatTime(uint16_t minutes, char out[6]);

bool validZone(const char* s);   // the letters a zone name can have
bool validRule(const char* s);   // a whole POSIX time zone rule

// The first field that is wrong ("start", "off", "zone", "rule"), or nullptr.
const char* firstWrong(const Values& v);

// The record in flash (storage.h, AT_SETTINGS).
constexpr uint32_t REC_MAGIC = 0x53455431;   // "SET1"
struct Record {
  uint32_t magic;
  uint16_t startMin, offMin;
  uint8_t  skipWeekends;
  uint8_t  unused[3];
  char     zone[40];
  char     rule[48];
  uint32_t check;
};
static_assert(sizeof(Record) == 104, "the record's size is part of the flash layout");

Record pack(const Values& v);
bool   unpack(const Record& r, Values& v);   // false: no record, a broken one, or values that cannot be
}
