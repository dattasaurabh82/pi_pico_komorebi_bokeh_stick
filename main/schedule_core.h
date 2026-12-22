// schedule_core.h: the thinking of the evening schedule, without the Pico.
// No Arduino and no C library clock in here: tests/schedule_host runs it on
// the Mac. Local time is worked out from the zone's POSIX rule by this file
// itself. The Pico's C library and the Mac's do not agree on the hours a
// clock change skips or repeats, so mktime() is not asked.
//
// Times are seconds since 1970 in UTC, as time() gives them. A local day is
// counted in days since 1970-01-01.
#pragma once
#include <stdint.h>

namespace schedule {

// ---------- the time zone rule ----------
// One clock change of the year: M3.5.0/2, J60, 59.
struct Change {
  char     kind;           // 'M' month.week.weekday, 'J' day 1..365 (no Feb 29), 'D' day 0..365
  uint8_t  month, week, wday;
  uint16_t day;
  int32_t  at;             // seconds after local midnight, on the clock before the change
};
struct Zone {
  int32_t stdOff;          // seconds ahead of UTC, east is positive: winter time
  int32_t dstOff;          // the same in summer time
  bool    hasDst;
  char    stdName[12];     // "CET", "+03"
  char    dstName[12];     // "CEST"
  Change  toDst, toStd;
};

// Reads a rule like "CET-1CEST,M3.5.0,M10.5.0/3". False: not a rule, out is
// left as it was. Takes what settings::validRule() takes.
bool parseZone(const char* rule, Zone& out);

struct Local {
  int year, month, day;    // month 1..12
  int hour, minute, second;
  int wday;                // 0 Sunday .. 6 Saturday
  int32_t dayNumber;       // days since 1970-01-01, local
  int32_t offset;          // seconds ahead of UTC at that moment
  bool dst;
  const char* name;        // the zone's own short name: "CET", "CEST". Points into the Zone
};
Local toLocal(const Zone& z, int64_t utc);

// The moment the wall clock shows a time on a local day.
//  - An hour the clock repeats (summer time ends): the first time it shows.
//  - An hour the clock skips (summer time starts): the moment of the jump.
int64_t wallToUtc(const Zone& z, int32_t dayNumber, int minuteOfDay);

int32_t daysFromCivil(int year, int month, int day);

// ---------- the window ----------
struct Plan {
  uint16_t startMin;       // minutes after midnight: light and projector on
  uint16_t offMin;         // both off. Same as startMin: on all day
  bool     skipWeekends;   // no window starts on a Saturday or a Sunday
  bool     enabled;        // SCHEDULE_ENABLED. false: no schedule, on all the time
};
// false: on all the time (the schedule is off, or start equals off).
inline bool hasWindow(const Plan& p) { return p.enabled && p.startMin != p.offMin; }

// The window that starts on a local day: start and off as moments. A window
// past midnight ends on the next day and belongs to the day it starts.
// False: none starts that day (a skipped weekend day, or both times fall
// into the same skipped hour).
bool windowOf(const Zone& z, const Plan& p, int32_t dayNumber, int64_t& start, int64_t& off);

// Inside a window at this moment. Without a window: true, all the time.
bool inWindow(const Zone& z, const Plan& p, int64_t utc);

// The first start after this moment. 0 without a window.
int64_t startAfter(const Zone& z, const Plan& p, int64_t utc);

// ---------- the marks in the power manager's scratch register 0 ----------
// MAGIC in the upper 16 bits, flags in bits 8 to 15, the state in bits 0 to 7.
// Plain numbers here, schedule.cpp reads and writes the register.
enum class State : uint8_t { None = 0, Running = 1, Resting = 2 };   // None: nothing ran before
namespace mark {
constexpr uint32_t MAGIC      = 0x5CED0000u;
constexpr uint32_t F_CLOCK    = 1u << 8;     // the always-on timer holds the time: from NTP, or from a device that saved
constexpr uint32_t F_START    = 1u << 9;     // restarted from Resting to run: Power goes out before WiFi
constexpr uint32_t F_HAND     = 1u << 10;    // the run was asked for by hand (r), not by the clock
constexpr uint32_t F_OWED     = 1u << 11;    // a power-on owes the projector Power, not sent yet
constexpr uint32_t F_SETTINGS = 1u << 12;    // the settings page was asked for, the hotspot is next
constexpr uint32_t STATE_MASK = 0xFFu;

inline bool     ours(uint32_t w)                  { return (w & 0xFFFF0000u) == MAGIC; }
inline bool     has(uint32_t w, uint32_t f)       { return ours(w) && (w & f) != 0; }
inline uint32_t with(uint32_t w, uint32_t f)      { return (ours(w) ? w : MAGIC) | f; }
inline uint32_t without(uint32_t w, uint32_t f)   { return ours(w) ? (w & ~f) : w; }
inline State    stateOf(uint32_t w) {
  uint32_t s = ours(w) ? (w & STATE_MASK) : 0;
  return s == 1 ? State::Running : s == 2 ? State::Resting : State::None;
}
inline uint32_t withState(uint32_t w, State s)    { return ((ours(w) ? w : MAGIC) & ~STATE_MASK) | (uint32_t)s; }
// A fresh start: nothing ran before (a power-on, the first start after a
// flash). The flags do not count, so a power-on that owes Power is still fresh.
inline bool     fresh(uint32_t w)                 { return stateOf(w) == State::None; }
}

// ---------- a start that finds the unit Resting ----------
// Asked first in setup(), before WiFi and the clock from NTP.
struct RestingIn {
  bool enabled;            // SCHEDULE_ENABLED
  bool settingsAsked;      // the hotspot was asked for (WifiPortal::settingsRequested())
  bool placeWaits;         // a place waits for its lookup (place::pending())
  bool clock;              // the always-on timer holds the time
  bool inside;             // inWindow() by that time
};
enum class RestingGo : uint8_t {
  Rest,                    // stay resting until the next start
  Pass,                    // go on with this start, the state stays Resting: hotspot or lookup, no IR
  Start,                   // run now: the state becomes Running, Power goes out before WiFi
};
RestingGo decideResting(const RestingIn& in);

// ---------- light or rest, and does this start send Power ----------
// Asked once per start, when the clock is known or known to be missing.
struct StartIn {
  State was;               // the state before this start
  bool  owed;              // Power is owed: a power-on, and no light since
  bool  startFlag;         // F_START: this start comes from Resting to run. Power went out already
  bool  hand;              // F_HAND: the run was asked for by hand
  bool  enabled;           // SCHEDULE_ENABLED
  bool  window;            // start differs from off
  bool  clock;             // the clock is known
  bool  inside;            // inWindow() now. Only read with a clock and a window
};
enum class Why : uint8_t { ScheduleOff, AllDay, NoClock, Inside, ByHand, Outside };
struct Start {
  bool run;                // true: the light. false: rest
  bool power;              // this start sends Power and the input keys (with startFlag: it did, before WiFi)
  bool offFirst;           // resting, and the projector is on: its off presses go out first
  bool byHand;             // a run by hand, outside the window
  Why  why;
};
// After it nothing is owed any more: Power went out, or the unit rests and
// the start time sends Power by itself.
Start decideStart(const StartIn& in);

// ---------- the same two decisions, applied to the marks ----------
// word is scratch register 0 as read. schedule.cpp writes it back.
//
// Only for a word whose state is Resting. Start: the state becomes Running
// and F_START is set. Rest and Pass leave the word as it is.
RestingGo restingStep(uint32_t& word, const RestingIn& in);

// startFlag: F_START as taken from the word earlier in this start. Reads the
// state, F_OWED and F_HAND from the word and clears the two flags. The state
// becomes Running, or Resting (before the off presses go out: a start that
// dies between them must not send them twice).
struct Clock { bool enabled, window, clock, inside; };
Start startStep(uint32_t& word, bool startFlag, const Clock& c);

}
