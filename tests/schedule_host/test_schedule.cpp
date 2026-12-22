// Host tests for main/schedule_core.{h,cpp} and the button in main/controls.
// Build + run:
//   cd tests/schedule_host && ./run.sh
// No hardware, no Arduino (fake/Arduino.h stands in for the pins).
// Argument: the Mac's zone folder. Every zone in it is read through its rule
// and compared with the Mac's own local time, every half hour of 2027.
#include "../../main/schedule_core.h"
#include "../../main/controls.h"
#include "../../main/config.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

static int fails = 0, checks = 0;
#define CHECK(cond, ...) do { checks++; if (!(cond)) { fails++; printf("  FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

using namespace schedule;

int fakePin[32];                               // fake/Arduino.h

// ---------- helpers ----------
// A moment given in UTC. timegm() does not look at any time zone.
static int64_t utc(int y, int mo, int d, int h = 0, int mi = 0, int s = 0) {
  struct tm t;
  memset(&t, 0, sizeof t);
  t.tm_year = y - 1900; t.tm_mon = mo - 1; t.tm_mday = d; t.tm_hour = h; t.tm_min = mi; t.tm_sec = s;
  return (int64_t)timegm(&t);
}
static Zone zone(const char* rule) {
  Zone z;
  memset(&z, 0, sizeof z);
  CHECK(parseZone(rule, z), "%s was not read", rule);
  return z;
}
static std::string show(const Zone& z, int64_t t) {
  Local l = toLocal(z, t);
  char b[64];
  snprintf(b, sizeof b, "%04d-%02d-%02d %02d:%02d:%02d %s", l.year, l.month, l.day, l.hour, l.minute, l.second, l.name);
  return b;
}
static bool localIs(const Zone& z, int64_t t, const char* want) { return show(z, t) == want; }
static Plan plan(int startH, int startM, int offH, int offM, bool skipWeekends = false) {
  Plan p;
  p.startMin = (uint16_t)(startH * 60 + startM); p.offMin = (uint16_t)(offH * 60 + offM);
  p.skipWeekends = skipWeekends; p.enabled = true;
  return p;
}

static const char* BERLIN    = "CET-1CEST,M3.5.0,M10.5.0/3";
static const char* NEW_YORK  = "EST5EDT,M3.2.0,M11.1.0";
static const char* SHANGHAI  = "CST-8";                                   // no summer time
static const char* SYDNEY    = "AEST-10AEDT,M10.1.0,M4.1.0/3";            // southern: summer in January
static const char* KOLKATA   = "IST-5:30";                                // half hour, no summer time
static const char* ADELAIDE  = "ACST-9:30ACDT,M10.1.0,M4.1.0/3";          // half hour and southern
static const char* LORD_HOWE = "<+1030>-10:30<+11>-11,M10.1.0,M4.1.0";    // the clock changes by half an hour
static const char* DUBLIN    = "IST-1GMT0,M10.5.0,M3.5.0/1";              // "summer time" is the winter
static const char* NUUK      = "<-02>2<-01>,M3.5.0/-1,M10.5.0/0";         // changes before midnight
static const char* NAMED[] = { BERLIN, NEW_YORK, SHANGHAI, SYDNEY, KOLKATA, ADELAIDE, LORD_HOWE, DUBLIN, NUUK };

// ---------- the rule ----------
static void testRules() {
  printf("rules\n");
  Zone z = zone(BERLIN);
  CHECK(z.stdOff == 3600 && z.dstOff == 7200 && z.hasDst && !strcmp(z.stdName, "CET") && !strcmp(z.dstName, "CEST"),
        "Berlin read as %d %d %s %s", z.stdOff, z.dstOff, z.stdName, z.dstName);
  CHECK(z.toDst.kind == 'M' && z.toDst.month == 3 && z.toDst.week == 5 && z.toDst.wday == 0 && z.toDst.at == 7200, "Berlin's March");
  CHECK(z.toStd.kind == 'M' && z.toStd.month == 10 && z.toStd.week == 5 && z.toStd.wday == 0 && z.toStd.at == 10800, "Berlin's October");
  z = zone(NEW_YORK);  CHECK(z.stdOff == -18000 && z.dstOff == -14400, "New York %d %d", z.stdOff, z.dstOff);
  z = zone(SHANGHAI);  CHECK(z.stdOff == 28800 && !z.hasDst && !strcmp(z.stdName, "CST"), "Shanghai %d", z.stdOff);
  z = zone(KOLKATA);   CHECK(z.stdOff == 19800 && !z.hasDst, "Kolkata %d", z.stdOff);
  z = zone(LORD_HOWE); CHECK(z.stdOff == 37800 && z.dstOff == 39600 && !strcmp(z.stdName, "+1030") && !strcmp(z.dstName, "+11"),
                             "Lord Howe %d %d %s %s", z.stdOff, z.dstOff, z.stdName, z.dstName);
  z = zone(DUBLIN);    CHECK(z.stdOff == 3600 && z.dstOff == 0, "Dublin %d %d", z.stdOff, z.dstOff);
  z = zone(NUUK);      CHECK(z.stdOff == -7200 && z.dstOff == -3600 && z.toDst.at == -3600 && z.toStd.at == 0, "Nuuk %d %d %d", z.stdOff, z.dstOff, z.toDst.at);
  z = zone("UTC0");    CHECK(z.stdOff == 0 && !z.hasDst, "UTC");
  z = zone("IST-2IDT,M3.4.4/26,M10.5.0"); CHECK(z.toDst.at == 26 * 3600 && z.toDst.wday == 4, "Jerusalem's 26 o'clock");
  z = zone("XXX3YYY,J60/1:30:15,300"); CHECK(z.toDst.kind == 'J' && z.toDst.day == 60 && z.toDst.at == 5415 && z.toStd.kind == 'D' && z.toStd.day == 300, "days by number");

  // the same refusals as settings::validRule
  for (const char* s : { "", "CET", "CE-1", "CET-1CEST", "CET-1CEST,M3.5.0", "CET-1CEST,M13.5.0,M10.5.0", "CET-1CEST,M3.6.0,M10.5.0",
                         "CET-1CEST,M3.5.7,M10.5.0", "CET-1CEST,M3.5.0,M10.5.0/3 ", "CET-1CEST,M3.5.0,M10.5.0,x", "CET-25", "<CET-1", "CET--1",
                         "CET-1CEST,M3.5.0,M10.5.0/168" }) {
    Zone keep = zone(KOLKATA);
    CHECK(!parseZone(s, keep) && keep.stdOff == 19800, "'%s' was taken as a rule", s);
  }
  Zone keep = zone(KOLKATA);
  CHECK(!parseZone(nullptr, keep), "no text was taken as a rule");
}

// ---------- local time ----------
static void testLocalTime() {
  printf("local time, both clock changes\n");
  Zone b = zone(BERLIN);
  CHECK(localIs(b, utc(2026, 12, 22, 1, 30), "2026-12-22 02:30:00 CET"), "got %s", show(b, utc(2026, 12, 22, 1, 30)).c_str());
  CHECK(toLocal(b, utc(2026, 12, 22, 1, 30)).wday == 2, "22 Dec 2026 is a Tuesday");
  CHECK(localIs(b, utc(2027, 3, 28, 0, 59, 59), "2027-03-28 01:59:59 CET"), "got %s", show(b, utc(2027, 3, 28, 0, 59, 59)).c_str());
  CHECK(localIs(b, utc(2027, 3, 28, 1, 0, 0), "2027-03-28 03:00:00 CEST"), "got %s", show(b, utc(2027, 3, 28, 1, 0, 0)).c_str());
  CHECK(localIs(b, utc(2027, 10, 31, 0, 59, 59), "2027-10-31 02:59:59 CEST"), "got %s", show(b, utc(2027, 10, 31, 0, 59, 59)).c_str());
  CHECK(localIs(b, utc(2027, 10, 31, 1, 0, 0), "2027-10-31 02:00:00 CET"), "got %s", show(b, utc(2027, 10, 31, 1, 0, 0)).c_str());
  CHECK(localIs(b, utc(2026, 3, 29, 1, 0, 0), "2026-03-29 03:00:00 CEST"), "got %s", show(b, utc(2026, 3, 29, 1, 0, 0)).c_str());
  CHECK(localIs(b, utc(2026, 10, 25, 1, 0, 0), "2026-10-25 02:00:00 CET"), "got %s", show(b, utc(2026, 10, 25, 1, 0, 0)).c_str());
  CHECK(localIs(b, utc(2027, 12, 31, 23, 0, 0), "2028-01-01 00:00:00 CET"), "got %s", show(b, utc(2027, 12, 31, 23, 0, 0)).c_str());
  CHECK(localIs(b, utc(2028, 2, 29, 11, 0, 0), "2028-02-29 12:00:00 CET"), "got %s", show(b, utc(2028, 2, 29, 11, 0, 0)).c_str());
  Local l = toLocal(b, utc(2027, 7, 1, 12, 0));
  CHECK(l.dst && l.offset == 7200 && l.wday == 4 && l.dayNumber == daysFromCivil(2027, 7, 1), "1 July 2027 in Berlin");

  Zone n = zone(NEW_YORK);
  CHECK(localIs(n, utc(2027, 3, 14, 6, 59, 59), "2027-03-14 01:59:59 EST"), "got %s", show(n, utc(2027, 3, 14, 6, 59, 59)).c_str());
  CHECK(localIs(n, utc(2027, 3, 14, 7, 0, 0), "2027-03-14 03:00:00 EDT"), "got %s", show(n, utc(2027, 3, 14, 7, 0, 0)).c_str());
  CHECK(localIs(n, utc(2027, 11, 7, 5, 59, 59), "2027-11-07 01:59:59 EDT"), "got %s", show(n, utc(2027, 11, 7, 5, 59, 59)).c_str());
  CHECK(localIs(n, utc(2027, 11, 7, 6, 0, 0), "2027-11-07 01:00:00 EST"), "got %s", show(n, utc(2027, 11, 7, 6, 0, 0)).c_str());

  Zone sh = zone(SHANGHAI);
  CHECK(localIs(sh, utc(2027, 7, 1, 12, 0), "2027-07-01 20:00:00 CST"), "got %s", show(sh, utc(2027, 7, 1, 12, 0)).c_str());
  CHECK(localIs(sh, utc(2027, 1, 1, 20, 0), "2027-01-02 04:00:00 CST"), "got %s", show(sh, utc(2027, 1, 1, 20, 0)).c_str());

  Zone sy = zone(SYDNEY);                      // summer time over the turn of the year
  CHECK(localIs(sy, utc(2027, 1, 15, 12, 0), "2027-01-15 23:00:00 AEDT"), "got %s", show(sy, utc(2027, 1, 15, 12, 0)).c_str());
  CHECK(localIs(sy, utc(2027, 4, 3, 15, 59, 59), "2027-04-04 02:59:59 AEDT"), "got %s", show(sy, utc(2027, 4, 3, 15, 59, 59)).c_str());
  CHECK(localIs(sy, utc(2027, 4, 3, 16, 0, 0), "2027-04-04 02:00:00 AEST"), "got %s", show(sy, utc(2027, 4, 3, 16, 0, 0)).c_str());
  CHECK(localIs(sy, utc(2027, 7, 1, 12, 0), "2027-07-01 22:00:00 AEST"), "got %s", show(sy, utc(2027, 7, 1, 12, 0)).c_str());
  CHECK(localIs(sy, utc(2027, 10, 2, 15, 59, 59), "2027-10-03 01:59:59 AEST"), "got %s", show(sy, utc(2027, 10, 2, 15, 59, 59)).c_str());
  CHECK(localIs(sy, utc(2027, 10, 2, 16, 0, 0), "2027-10-03 03:00:00 AEDT"), "got %s", show(sy, utc(2027, 10, 2, 16, 0, 0)).c_str());
  CHECK(localIs(sy, utc(2027, 12, 31, 13, 0, 0), "2028-01-01 00:00:00 AEDT"), "got %s", show(sy, utc(2027, 12, 31, 13, 0, 0)).c_str());

  Zone k = zone(KOLKATA);
  CHECK(localIs(k, utc(2027, 6, 1, 12, 0), "2027-06-01 17:30:00 IST"), "got %s", show(k, utc(2027, 6, 1, 12, 0)).c_str());
  Zone lh = zone(LORD_HOWE);
  CHECK(localIs(lh, utc(2027, 4, 3, 14, 59, 59), "2027-04-04 01:59:59 +11"), "got %s", show(lh, utc(2027, 4, 3, 14, 59, 59)).c_str());
  CHECK(localIs(lh, utc(2027, 4, 3, 15, 0, 0), "2027-04-04 01:30:00 +1030"), "got %s", show(lh, utc(2027, 4, 3, 15, 0, 0)).c_str());
  CHECK(localIs(lh, utc(2027, 10, 2, 15, 29, 59), "2027-10-03 01:59:59 +1030"), "got %s", show(lh, utc(2027, 10, 2, 15, 29, 59)).c_str());
  CHECK(localIs(lh, utc(2027, 10, 2, 15, 30, 0), "2027-10-03 02:30:00 +11"), "got %s", show(lh, utc(2027, 10, 2, 15, 30, 0)).c_str());
  Zone nu = zone(NUUK);                        // Saturday 23:00 jumps to Sunday 00:00
  CHECK(localIs(nu, utc(2027, 3, 28, 0, 59, 59), "2027-03-27 22:59:59 -02"), "got %s", show(nu, utc(2027, 3, 28, 0, 59, 59)).c_str());
  CHECK(localIs(nu, utc(2027, 3, 28, 1, 0, 0), "2027-03-28 00:00:00 -01"), "got %s", show(nu, utc(2027, 3, 28, 1, 0, 0)).c_str());
  CHECK(localIs(nu, utc(2027, 10, 31, 0, 59, 59), "2027-10-30 23:59:59 -01"), "got %s", show(nu, utc(2027, 10, 31, 0, 59, 59)).c_str());
  CHECK(localIs(nu, utc(2027, 10, 31, 1, 0, 0), "2027-10-30 23:00:00 -02"), "got %s", show(nu, utc(2027, 10, 31, 1, 0, 0)).c_str());
}

// Every zone file of the Mac: its rule, read here, against the Mac's own
// local time for the zone's name. Returns the different rules found.
static std::set<std::string> testSystemZones(const char* folder) {
  printf("every zone of the system, every half hour of 2027\n");
  namespace fs = std::filesystem;
  std::set<std::string> rules;
  int zones = 0, same = 0;
  long compared = 0;
  fs::path root = folder;
  for (auto& e : fs::recursive_directory_iterator(root, fs::directory_options::follow_directory_symlink)) {
    if (!e.is_regular_file()) continue;
    std::ifstream f(e.path(), std::ios::binary);
    std::stringstream ss; ss << f.rdbuf();
    std::string d = ss.str();
    if (d.compare(0, 4, "TZif") != 0 || d.size() < 3 || d.back() != '\n') continue;
    size_t nl = d.rfind('\n', d.size() - 2);
    std::string rule = d.substr(nl + 1, d.size() - nl - 2);
    if (rule.empty()) continue;                // no rule for the future in the file
    std::string name = e.path().lexically_relative(root).string();
    Zone z;
    bool read = parseZone(rule.c_str(), z);
    CHECK(read, "%s: rule %s was not read", name.c_str(), rule.c_str());
    if (!read) continue;
    zones++;
    rules.insert(rule);
    setenv("TZ", name.c_str(), 1);
    tzset();
    int wrong = 0;
    std::string first;
    for (int64_t t = utc(2027, 1, 1); t < utc(2028, 1, 1); t += 1800) {
      time_t tt = (time_t)t;
      struct tm m;
      localtime_r(&tt, &m);
      Local l = toLocal(z, t);
      compared++;
      bool ok = l.year == m.tm_year + 1900 && l.month == m.tm_mon + 1 && l.day == m.tm_mday && l.hour == m.tm_hour
             && l.minute == m.tm_min && l.second == m.tm_sec && l.wday == m.tm_wday && l.offset == m.tm_gmtoff
             && l.dst == (m.tm_isdst > 0) && !strcmp(l.name, m.tm_zone);
      if (!ok && !wrong++) {
        char b[160];
        snprintf(b, sizeof b, "here %s, the Mac %04d-%02d-%02d %02d:%02d:%02d %s", show(z, t).c_str(), m.tm_year + 1900,
                 m.tm_mon + 1, m.tm_mday, m.tm_hour, m.tm_min, m.tm_sec, m.tm_zone);
        first = b;
      }
    }
    if (!wrong) same++;
    // Havana: the Mac's own table keeps summer time until March 2027, against the rule in the same file.
    bool macOdd = name == "America/Havana" || name == "Cuba";
    CHECK(!wrong || macOdd, "%s (%s): %d half hours differ, first: %s", name.c_str(), rule.c_str(), wrong, first.c_str());
  }
  unsetenv("TZ");
  tzset();
  CHECK(zones > 300, "only %d zones found in %s", zones, folder);
  printf("  %d zones, %zu different rules, %d zones the same as the Mac, %ld moments compared\n", zones, rules.size(), same, compared);
  return rules;
}

// ---------- wall clock to moment ----------
// (day, second of the day) on the wall at a moment, as one number to compare
static int64_t wallAt(const Zone& z, int64_t t) {
  Local l = toLocal(z, t);
  return (int64_t)l.dayNumber * 86400 + l.hour * 3600 + l.minute * 60 + l.second;
}
static void testWallClock(const std::set<std::string>& systemRules) {
  printf("wall clock to moment\n");
  Zone b = zone(BERLIN);
  int32_t d;
  d = daysFromCivil(2027, 6, 1);   CHECK(wallToUtc(b, d, 16 * 60) == utc(2027, 6, 1, 14, 0), "16:00 in June is 14:00 UTC");
  d = daysFromCivil(2027, 12, 1);  CHECK(wallToUtc(b, d, 16 * 60) == utc(2027, 12, 1, 15, 0), "16:00 in December is 15:00 UTC");
  d = daysFromCivil(2027, 3, 28);  // 02:00 to 03:00 does not exist
  CHECK(wallToUtc(b, d, 1 * 60 + 59) == utc(2027, 3, 28, 0, 59), "01:59 before the jump");
  CHECK(wallToUtc(b, d, 2 * 60) == utc(2027, 3, 28, 1, 0), "02:00 is the jump");
  CHECK(wallToUtc(b, d, 2 * 60 + 30) == utc(2027, 3, 28, 1, 0), "02:30 is skipped: the jump");
  CHECK(wallToUtc(b, d, 2 * 60 + 59) == utc(2027, 3, 28, 1, 0), "02:59 is skipped: the jump");
  CHECK(wallToUtc(b, d, 3 * 60) == utc(2027, 3, 28, 1, 0), "03:00 is the jump");
  CHECK(wallToUtc(b, d, 3 * 60 + 1) == utc(2027, 3, 28, 1, 1), "03:01 after the jump");
  d = daysFromCivil(2027, 10, 31); // 02:00 to 03:00 comes twice
  CHECK(wallToUtc(b, d, 1 * 60 + 59) == utc(2027, 10, 30, 23, 59), "01:59, once");
  CHECK(wallToUtc(b, d, 2 * 60) == utc(2027, 10, 31, 0, 0), "02:00: the first one, in summer time");
  CHECK(wallToUtc(b, d, 2 * 60 + 30) == utc(2027, 10, 31, 0, 30), "02:30: the first one");
  CHECK(wallToUtc(b, d, 2 * 60 + 59) == utc(2027, 10, 31, 0, 59), "02:59: the first one");
  CHECK(wallToUtc(b, d, 3 * 60) == utc(2027, 10, 31, 2, 0), "03:00, once, in winter time");
  Zone n = zone(NEW_YORK);
  d = daysFromCivil(2027, 3, 14);  CHECK(wallToUtc(n, d, 2 * 60 + 30) == utc(2027, 3, 14, 7, 0), "New York 02:30 skipped: the jump");
  d = daysFromCivil(2027, 11, 7);  CHECK(wallToUtc(n, d, 1 * 60 + 30) == utc(2027, 11, 7, 5, 30), "New York 01:30: the first one");
  CHECK(wallToUtc(n, d, 2 * 60) == utc(2027, 11, 7, 7, 0), "New York 02:00 after the repeat");
  Zone lh = zone(LORD_HOWE);
  d = daysFromCivil(2027, 4, 4);   CHECK(wallToUtc(lh, d, 1 * 60 + 45) == utc(2027, 4, 3, 14, 45), "Lord Howe 01:45: the first one");
  d = daysFromCivil(2027, 10, 3);  CHECK(wallToUtc(lh, d, 2 * 60 + 15) == utc(2027, 10, 2, 15, 30), "Lord Howe 02:15 skipped: the jump");
  Zone du = zone(DUBLIN);          // winter is the "summer time" of this rule
  d = daysFromCivil(2027, 3, 28);  CHECK(wallToUtc(du, d, 1 * 60 + 30) == utc(2027, 3, 28, 1, 0), "Dublin 01:30 skipped: the jump");
  d = daysFromCivil(2027, 10, 31); CHECK(wallToUtc(du, d, 1 * 60 + 30) == utc(2027, 10, 31, 0, 30), "Dublin 01:30: the first one");
  Zone nu = zone(NUUK);            // the skipped hour is Saturday 23:00 to midnight
  d = daysFromCivil(2027, 3, 27);  CHECK(wallToUtc(nu, d, 23 * 60 + 30) == utc(2027, 3, 28, 1, 0), "Nuuk 23:30 skipped: the jump");
  d = daysFromCivil(2027, 3, 28);  CHECK(wallToUtc(nu, d, 0) == utc(2027, 3, 28, 1, 0), "Nuuk midnight is the jump");
  d = daysFromCivil(2027, 10, 30); CHECK(wallToUtc(nu, d, 23 * 60 + 30) == utc(2027, 10, 31, 0, 30), "Nuuk 23:30: the first one");

  // Every rule, every half hour on the wall, 2027: the moment shows that time
  // or (a skipped hour) the first time after it, and one second earlier the
  // wall is still before it.
  std::set<std::string> all = systemRules;
  for (const char* r : NAMED) all.insert(r);
  long asked = 0, skipped = 0;
  for (const std::string& rule : all) {
    Zone z;
    if (!parseZone(rule.c_str(), z)) continue;   // counted as a failure in the zone test
    int bad = 0;
    for (int32_t day = daysFromCivil(2027, 1, 1); day <= daysFromCivil(2027, 12, 31); day++) {
      for (int m = 0; m < 1440; m += 30) {
        int64_t want = (int64_t)day * 86400 + m * 60;
        int64_t u = wallToUtc(z, day, m);
        asked++;
        if (wallAt(z, u) != want) skipped++;
        if (!(wallAt(z, u) >= want && wallAt(z, u - 1) < want)) bad++;
      }
    }
    CHECK(!bad, "%s: %d wall times went to a wrong moment", rule.c_str(), bad);
  }
  printf("  %zu rules, %ld wall times, %ld of them in a skipped hour\n", all.size(), asked, skipped);
}

// ---------- the window ----------
// Berlin in winter is one hour ahead of UTC: 16:00 there is 15:00 UTC.
static void testWindow() {
  printf("the window: same day, past midnight, all day, weekends\n");
  Zone b = zone(BERLIN);
  Plan p = plan(16, 0, 21, 0);                 // Tuesday 22 December 2026
  CHECK(hasWindow(p), "16:00 to 21:00 is a window");
  CHECK(!inWindow(b, p, utc(2026, 12, 22, 14, 59, 59)), "15:59:59 is before the window");
  CHECK(inWindow(b, p, utc(2026, 12, 22, 15, 0, 0)), "16:00:00 is inside");
  CHECK(inWindow(b, p, utc(2026, 12, 22, 19, 59, 59)), "20:59:59 is inside");
  CHECK(!inWindow(b, p, utc(2026, 12, 22, 20, 0, 0)), "21:00:00 is outside");
  CHECK(!inWindow(b, p, utc(2026, 12, 22, 2, 0, 0)), "03:00 is outside");
  CHECK(startAfter(b, p, utc(2026, 12, 22, 11, 0)) == utc(2026, 12, 22, 15, 0), "at 12:00 the next start is today 16:00");
  CHECK(startAfter(b, p, utc(2026, 12, 22, 14, 59, 59)) == utc(2026, 12, 22, 15, 0), "one second before the start");
  CHECK(startAfter(b, p, utc(2026, 12, 22, 15, 0, 0)) == utc(2026, 12, 23, 15, 0), "at the start, the next one is tomorrow");
  CHECK(startAfter(b, p, utc(2026, 12, 22, 21, 0)) == utc(2026, 12, 23, 15, 0), "at 22:00 the next start is tomorrow 16:00");
  CHECK(startAfter(b, p, utc(2026, 12, 31, 21, 0)) == utc(2027, 1, 1, 15, 0), "over the turn of the year");
  int64_t s, o;
  CHECK(windowOf(b, p, daysFromCivil(2026, 12, 22), s, o) && s == utc(2026, 12, 22, 15, 0) && o == utc(2026, 12, 22, 20, 0), "the window of the 22nd");

  p = plan(22, 0, 2, 0);                       // past midnight
  CHECK(!inWindow(b, p, utc(2026, 12, 22, 20, 59, 59)), "21:59:59 is before 22:00 to 02:00");
  CHECK(inWindow(b, p, utc(2026, 12, 22, 21, 0, 0)), "22:00 is inside");
  CHECK(inWindow(b, p, utc(2026, 12, 22, 22, 59, 59)), "23:59:59 is inside");
  CHECK(inWindow(b, p, utc(2026, 12, 22, 23, 0, 0)), "midnight is inside");
  CHECK(inWindow(b, p, utc(2026, 12, 23, 0, 59, 59)), "01:59:59 is inside");
  CHECK(!inWindow(b, p, utc(2026, 12, 23, 1, 0, 0)), "02:00 is outside");
  CHECK(!inWindow(b, p, utc(2026, 12, 23, 11, 0, 0)), "noon is outside");
  CHECK(startAfter(b, p, utc(2026, 12, 22, 23, 30)) == utc(2026, 12, 23, 21, 0), "at 00:30, inside, the next start is tonight 22:00");
  CHECK(windowOf(b, p, daysFromCivil(2026, 12, 22), s, o) && s == utc(2026, 12, 22, 21, 0) && o == utc(2026, 12, 23, 1, 0), "it ends on the next day");
  p = plan(0, 0, 23, 59);                      // nearly all day
  CHECK(inWindow(b, p, utc(2026, 12, 22, 22, 58)) && !inWindow(b, p, utc(2026, 12, 22, 22, 59)) && inWindow(b, p, utc(2026, 12, 22, 23, 0)),
        "00:00 to 23:59 is off for the last minute of the day");
  p = plan(23, 59, 0, 0);                      // one minute
  CHECK(!inWindow(b, p, utc(2026, 12, 22, 22, 58, 59)) && inWindow(b, p, utc(2026, 12, 22, 22, 59)) && !inWindow(b, p, utc(2026, 12, 22, 23, 0)),
        "23:59 to 00:00 is one minute");

  p = plan(16, 0, 16, 0);                      // start equals off: on all day
  CHECK(!hasWindow(p), "start equals off is no window");
  CHECK(inWindow(b, p, utc(2026, 12, 22, 2, 0)) && inWindow(b, p, utc(2026, 12, 22, 15, 0)), "on all day");
  CHECK(startAfter(b, p, utc(2026, 12, 22, 2, 0)) == 0, "no next start");
  p.skipWeekends = true;
  CHECK(inWindow(b, p, utc(2026, 12, 26, 12, 0)), "on all day also on a Saturday");
  p = plan(16, 0, 21, 0); p.enabled = false;   // the schedule is off
  CHECK(!hasWindow(p) && inWindow(b, p, utc(2026, 12, 22, 2, 0)) && startAfter(b, p, utc(2026, 12, 22, 2, 0)) == 0, "schedule off: all the time");

  // weekends skipped. Friday 25, Saturday 26, Sunday 27, Monday 28 December 2026
  p = plan(16, 0, 21, 0, true);
  CHECK(inWindow(b, p, utc(2026, 12, 25, 16, 0)), "Friday 17:00 is inside");
  CHECK(!inWindow(b, p, utc(2026, 12, 26, 16, 0)), "Saturday 17:00 is skipped");
  CHECK(!inWindow(b, p, utc(2026, 12, 27, 16, 0)), "Sunday 17:00 is skipped");
  CHECK(inWindow(b, p, utc(2026, 12, 28, 16, 0)), "Monday 17:00 is inside");
  CHECK(startAfter(b, p, utc(2026, 12, 25, 20, 30)) == utc(2026, 12, 28, 15, 0), "after Friday's window the next start is Monday 16:00");
  CHECK(startAfter(b, p, utc(2026, 12, 26, 9, 0)) == utc(2026, 12, 28, 15, 0), "on Saturday the next start is Monday");
  CHECK(startAfter(b, p, utc(2026, 12, 27, 22, 59)) == utc(2026, 12, 28, 15, 0), "Sunday 23:59");
  CHECK(startAfter(b, p, utc(2026, 12, 24, 20, 30)) == utc(2026, 12, 25, 15, 0), "on Thursday night the next start is Friday");
  CHECK(!windowOf(b, p, daysFromCivil(2026, 12, 26), s, o) && !windowOf(b, p, daysFromCivil(2026, 12, 27), s, o), "no window starts on the weekend");
  p.skipWeekends = false;
  CHECK(inWindow(b, p, utc(2026, 12, 26, 16, 0)) && startAfter(b, p, utc(2026, 12, 25, 20, 30)) == utc(2026, 12, 26, 15, 0), "weekends on: Saturday runs");

  // a window past midnight goes by the day it starts
  p = plan(22, 0, 2, 0, true);
  CHECK(inWindow(b, p, utc(2026, 12, 25, 22, 0)), "Friday 23:00 is inside");
  CHECK(inWindow(b, p, utc(2026, 12, 26, 0, 0)), "Saturday 01:00 is inside: it started on Friday");
  CHECK(!inWindow(b, p, utc(2026, 12, 26, 1, 0)), "Saturday 02:00 is the off");
  CHECK(!inWindow(b, p, utc(2026, 12, 26, 22, 0)), "Saturday 23:00 is skipped");
  CHECK(!inWindow(b, p, utc(2026, 12, 27, 0, 0)), "Sunday 01:00 is skipped: Saturday's window never started");
  CHECK(!inWindow(b, p, utc(2026, 12, 27, 22, 0)), "Sunday 23:00 is skipped");
  CHECK(!inWindow(b, p, utc(2026, 12, 28, 0, 0)), "Monday 01:00 is outside: Sunday's window never started");
  CHECK(inWindow(b, p, utc(2026, 12, 28, 21, 30)), "Monday 22:30 is inside");
  CHECK(startAfter(b, p, utc(2026, 12, 26, 2, 0)) == utc(2026, 12, 28, 21, 0), "from Saturday morning the next start is Monday 22:00");
  CHECK(startAfter(b, p, utc(2026, 12, 25, 23, 30)) == utc(2026, 12, 28, 21, 0), "inside Friday's window, after midnight: Monday 22:00");
}

// ---------- the nights the clock changes ----------
// How often the window goes off between two moments, looked at every second.
static int offsBetween(const Zone& z, const Plan& p, int64_t from, int64_t to, int* starts = nullptr) {
  int offs = 0, ons = 0;
  bool was = inWindow(z, p, from);
  for (int64_t t = from + 1; t <= to; t++) {
    bool in = inWindow(z, p, t);
    if (was && !in) offs++;
    if (!was && in) ons++;
    was = in;
  }
  if (starts) *starts = ons;
  return offs;
}
static void testClockChanges() {
  printf("the nights the clock changes\n");
  Zone b = zone(BERLIN);
  Plan eve = plan(16, 0, 21, 0);
  // Berlin, 28 March 2027: 02:00 jumps to 03:00 at 01:00 UTC
  CHECK(startAfter(b, eve, utc(2027, 3, 27, 20, 30)) == utc(2027, 3, 28, 14, 0), "Saturday night in winter time, Sunday 16:00 in summer time: 23 h 30 later, not 24 h 30");
  CHECK(inWindow(b, eve, utc(2027, 3, 28, 14, 0)) && !inWindow(b, eve, utc(2027, 3, 28, 13, 59, 59)), "Sunday's window starts at 14:00 UTC");
  CHECK(!inWindow(b, eve, utc(2027, 3, 28, 19, 0)) && inWindow(b, eve, utc(2027, 3, 28, 18, 59, 59)), "and goes off at 19:00 UTC");
  Plan p = plan(2, 30, 5, 0);                  // the start falls into the skipped hour
  CHECK(startAfter(b, p, utc(2027, 3, 27, 12, 0)) == utc(2027, 3, 28, 1, 0), "a start at 02:30 that night is the jump");
  CHECK(!inWindow(b, p, utc(2027, 3, 28, 0, 59, 59)) && inWindow(b, p, utc(2027, 3, 28, 1, 0)), "inside from 03:00 summer time");
  CHECK(inWindow(b, p, utc(2027, 3, 28, 2, 59, 59)) && !inWindow(b, p, utc(2027, 3, 28, 3, 0)), "off at 05:00 summer time");
  CHECK(startAfter(b, p, utc(2027, 3, 28, 1, 0)) == utc(2027, 3, 29, 0, 30), "the next one is Monday 02:30 summer time");
  p = plan(22, 0, 2, 30);                      // the off falls into the skipped hour
  CHECK(inWindow(b, p, utc(2027, 3, 28, 0, 59, 59)) && !inWindow(b, p, utc(2027, 3, 28, 1, 0)), "an off at 02:30 that night is the jump");
  int starts = 0;
  CHECK(offsBetween(b, p, utc(2027, 3, 27, 18, 0), utc(2027, 3, 28, 12, 0), &starts) == 1 && starts == 1, "one start, one off that night");
  p = plan(2, 15, 2, 45);                      // both in the skipped hour
  int64_t s, o;
  CHECK(!windowOf(b, p, daysFromCivil(2027, 3, 28), s, o), "02:15 to 02:45 does not happen that day");
  CHECK(startAfter(b, p, utc(2027, 3, 27, 12, 0)) == utc(2027, 3, 29, 0, 15), "its next start is Monday");
  CHECK(offsBetween(b, p, utc(2027, 3, 27, 18, 0), utc(2027, 3, 28, 12, 0), &starts) == 0 && starts == 0, "no start, no off that night");

  // Berlin, 31 October 2027: 03:00 goes back to 02:00 at 01:00 UTC
  CHECK(startAfter(b, eve, utc(2027, 10, 30, 19, 30)) == utc(2027, 10, 31, 15, 0), "Saturday night in summer time, Sunday 16:00 in winter time: 19 h 30 later");
  p = plan(2, 30, 5, 0);                       // the start comes twice
  CHECK(startAfter(b, p, utc(2027, 10, 30, 12, 0)) == utc(2027, 10, 31, 0, 30), "the first 02:30 starts it");
  CHECK(startAfter(b, p, utc(2027, 10, 31, 0, 30)) == utc(2027, 11, 1, 1, 30), "the second 02:30 is no start, the next one is Monday");
  CHECK(inWindow(b, p, utc(2027, 10, 31, 1, 10)) && inWindow(b, p, utc(2027, 10, 31, 1, 30)), "it stays on through the repeated hour");
  CHECK(inWindow(b, p, utc(2027, 10, 31, 3, 59, 59)) && !inWindow(b, p, utc(2027, 10, 31, 4, 0)), "off at 05:00 winter time");
  CHECK(offsBetween(b, p, utc(2027, 10, 30, 18, 0), utc(2027, 10, 31, 12, 0), &starts) == 1 && starts == 1, "one start, one off that night");
  p = plan(22, 0, 2, 30);                      // the off comes twice
  CHECK(inWindow(b, p, utc(2027, 10, 31, 0, 29, 59)) && !inWindow(b, p, utc(2027, 10, 31, 0, 30)), "the first 02:30 is the off");
  CHECK(!inWindow(b, p, utc(2027, 10, 31, 1, 10)), "02:10 the second time: it stays off");
  CHECK(!inWindow(b, p, utc(2027, 10, 31, 1, 30)), "02:30 the second time: it stays off");
  CHECK(offsBetween(b, p, utc(2027, 10, 30, 18, 0), utc(2027, 10, 31, 12, 0), &starts) == 1 && starts == 1, "one start, one off that night");
  p = plan(2, 15, 2, 45);                      // both come twice
  CHECK(offsBetween(b, p, utc(2027, 10, 30, 18, 0), utc(2027, 10, 31, 12, 0), &starts) == 1 && starts == 1, "02:15 to 02:45 runs once, not twice");

  // New York, 14 March 2027 (07:00 UTC) and 7 November 2027 (06:00 UTC)
  Zone n = zone(NEW_YORK);
  CHECK(startAfter(n, eve, utc(2027, 3, 14, 3, 0)) == utc(2027, 3, 14, 20, 0), "New York, Sunday 16:00 in summer time");
  CHECK(startAfter(n, eve, utc(2027, 11, 7, 2, 0)) == utc(2027, 11, 7, 21, 0), "New York, Sunday 16:00 in winter time");
  p = plan(2, 30, 5, 0);
  CHECK(startAfter(n, p, utc(2027, 3, 14, 3, 0)) == utc(2027, 3, 14, 7, 0), "New York: 02:30 skipped, the jump");
  p = plan(1, 30, 5, 0);
  CHECK(startAfter(n, p, utc(2027, 11, 7, 2, 0)) == utc(2027, 11, 7, 5, 30), "New York: the first 01:30");
  CHECK(startAfter(n, p, utc(2027, 11, 7, 5, 30)) == utc(2027, 11, 8, 6, 30), "New York: the second 01:30 is no start");
  CHECK(offsBetween(n, p, utc(2027, 11, 7, 0, 0), utc(2027, 11, 7, 16, 0), &starts) == 1 && starts == 1, "New York: one start, one off");

  // no summer time, the southern half, half hours
  Zone sh = zone(SHANGHAI);
  CHECK(startAfter(sh, eve, utc(2027, 3, 28, 10, 0)) == utc(2027, 3, 29, 8, 0), "Shanghai: 16:00 is 08:00 UTC all year");
  CHECK(startAfter(sh, eve, utc(2027, 10, 31, 10, 0)) == utc(2027, 11, 1, 8, 0), "Shanghai in autumn");
  CHECK(inWindow(sh, eve, utc(2027, 7, 1, 12, 59, 59)) && !inWindow(sh, eve, utc(2027, 7, 1, 13, 0)), "Shanghai: off at 13:00 UTC");
  Zone sy = zone(SYDNEY);
  CHECK(startAfter(sy, eve, utc(2027, 1, 15, 0, 0)) == utc(2027, 1, 15, 5, 0), "Sydney in January is in summer time: 16:00 is 05:00 UTC");
  CHECK(startAfter(sy, eve, utc(2027, 7, 15, 0, 0)) == utc(2027, 7, 15, 6, 0), "Sydney in July: 16:00 is 06:00 UTC");
  CHECK(startAfter(sy, eve, utc(2027, 4, 3, 11, 0)) == utc(2027, 4, 4, 6, 0), "Sydney over the end of summer time, in April");
  CHECK(startAfter(sy, eve, utc(2027, 10, 2, 12, 0)) == utc(2027, 10, 3, 5, 0), "Sydney over the start of summer time, in October");
  Zone k = zone(KOLKATA);
  CHECK(startAfter(k, eve, utc(2027, 6, 1, 0, 0)) == utc(2027, 6, 1, 10, 30), "Kolkata: 16:00 is 10:30 UTC");
  CHECK(inWindow(k, eve, utc(2027, 6, 1, 15, 29, 59)) && !inWindow(k, eve, utc(2027, 6, 1, 15, 30)), "Kolkata: off at 15:30 UTC");
  Zone ad = zone(ADELAIDE);
  CHECK(startAfter(ad, eve, utc(2027, 1, 15, 0, 0)) == utc(2027, 1, 15, 5, 30), "Adelaide in January: 16:00 is 05:30 UTC");
  CHECK(startAfter(ad, eve, utc(2027, 7, 15, 0, 0)) == utc(2027, 7, 15, 6, 30), "Adelaide in July: 16:00 is 06:30 UTC");
  Zone lh = zone(LORD_HOWE);
  p = plan(1, 45, 5, 0);
  CHECK(startAfter(lh, p, utc(2027, 4, 3, 0, 0)) == utc(2027, 4, 3, 14, 45), "Lord Howe: the first 01:45 of the repeated half hour");
  CHECK(offsBetween(lh, p, utc(2027, 4, 3, 0, 0), utc(2027, 4, 4, 0, 0), &starts) == 1 && starts == 1, "Lord Howe: one start, one off");

  // A whole year, every 5 minutes, four windows, weekends on: a start every
  // day, 22.5 to 25.5 hours after the one before, and as many offs.
  struct { int sh, sm, oh, om; } windows[] = { {16, 0, 21, 0}, {22, 0, 2, 30}, {2, 30, 5, 0}, {1, 30, 2, 15} };
  long steps = 0;
  for (const char* rule : NAMED) {
    Zone z = zone(rule);
    for (auto& w : windows) {
      Plan q = plan(w.sh, w.sm, w.oh, w.om);
      int ons = 0, offs = 0, badGap = 0, badNext = 0;
      int64_t lastOn = 0;
      int64_t from = utc(2027, 1, 1), to = utc(2028, 1, 1);
      bool was = inWindow(z, q, from);
      for (int64_t t = from + 300; t <= to; t += 300) {
        steps++;
        bool in = inWindow(z, q, t);
        if (!was && in) {
          ons++;
          int64_t next = startAfter(z, q, t - 300);
          if (!(next > t - 300 && next <= t)) badNext++;
          if (lastOn && (t - lastOn < 22 * 3600 + 1800 || t - lastOn > 25 * 3600 + 1800)) badGap++;
          lastOn = t;
        }
        if (was && !in) offs++;
        was = in;
      }
      CHECK(ons >= 364 && ons <= 366 && offs >= ons - 1 && offs <= ons + 1 && !badGap && !badNext,
            "%s, %02d:%02d to %02d:%02d: %d starts, %d offs, %d wrong distances, %d starts not announced",
            rule, w.sh, w.sm, w.oh, w.om, ons, offs, badGap, badNext);
    }
  }
  printf("  %ld steps through 2027\n", steps);
}

// ---------- light or rest, and does this start send Power ----------
// A unit and its projector, as far as the marks and the two decisions go.
// The order of the steps is the one in main.ino's setup(): schedule::begin(),
// restIfResting(), takeStartFlag() with Power before WiFi, wifi.boot(),
// restIfOutsideWindow() with Power after the clock. The projector is a
// toggle, as the real one: every Power press flips it.
struct World {
  bool enabled = true;         // SCHEDULE_ENABLED
  bool window = true;          // start differs from off
  bool inside = true;          // the clock is inside the window
  bool wifi = true;            // the saved WiFi joins: NTP gives the clock
  bool saved = true;           // a WiFi is saved on the unit
};
struct Unit {
  uint32_t word = 0;           // power manager scratch register 0
  bool settingsAsked = false;  // the hotspot's request (watchdog scratch 0)
  bool placeWaits = false;
  bool keptClock = false;      // the always-on timer holds the time
  bool projectorOn = false;
  int  presses = 0;            // Power presses, on and off
  // what the last start came to
  bool light = false, resting = false, hotspot = false, byHand = false, fresh = false;
  Start last;

  void press() { presses++; projectorOn = !projectorOn; }

  // One start. powerOn: a real power-on (the reset reason says so). When the
  // hotspot serves the settings page the start ends there: the hotspot
  // restarts the unit, the test calls start() again.
  // hotspotReturns: a hotspot opened by a fresh start without WiFi gives up
  // and the same start goes on (true), or it restarts the unit (false).
  void start(const World& w, bool powerOn = false, bool hotspotReturns = true) {
    light = resting = hotspot = byHand = false;
    if (powerOn) { word = 0; settingsAsked = false; placeWaits = false; keptClock = false; projectorOn = false; }
    // schedule::begin()
    fresh = mark::fresh(word);
    if (powerOn) word = mark::with(word, mark::F_OWED);
    // schedule::restIfResting()
    if (mark::stateOf(word) == State::Resting) {
      RestingIn in;
      in.enabled = w.enabled; in.settingsAsked = settingsAsked; in.placeWaits = placeWaits;
      in.clock = keptClock; in.inside = !w.window || w.inside;      // inWindow() is true without a window
      if (restingStep(word, in) == RestingGo::Rest) { resting = true; return; }
    }
    // schedule::takeStartFlag(), Power before WiFi
    bool startFlag = mark::has(word, mark::F_START);
    word = mark::without(word, mark::F_START);
    if (startFlag) press();
    // wifi.boot(fresh)
    if (settingsAsked) { settingsAsked = false; hotspot = true; return; }
    bool joined = w.saved && w.wifi;
    if (!joined && fresh) { hotspot = true; if (!hotspotReturns) return; }
    word = mark::without(word, mark::F_SETTINGS);
    placeWaits = false;                                             // place::boot()
    if (joined) keptClock = true;                                   // NTP, kept in the always-on timer
    // schedule::restIfOutsideWindow()
    Clock c;
    c.enabled = w.enabled; c.window = w.window; c.clock = keptClock; c.inside = w.inside;
    last = startStep(word, startFlag, c);
    if (last.run) {
      if (last.power && !startFlag) press();
      light = true; byHand = last.byHand;
      return;
    }
    if (last.offFirst) press();
    resting = true;                                                 // restNow(): a restart, which rests
  }

  // ---- what happens between starts ----
  void sigh(const World& w)      { start(w); }                      // also a watchdog restart, a flash with the unit running
  void startTime(const World& w) {                                  // the resting loop at the start time
    word = mark::with(mark::withState(word, State::Running), mark::F_START);
    start(w);
  }
  void runByHand(const World& w) {                                  // r while resting
    word = mark::with(mark::withState(word, State::Running), mark::F_START | mark::F_HAND);
    start(w);
  }
  void offTime(const World& w) {                                    // loop(): fade, off presses, restNow()
    press();
    word = mark::withState(word, State::Resting);
    start(w);
  }
  void holdButton(const World& w) {                                 // or s on serial, running or resting
    if (light && byHand && w.window && !w.inside) word = mark::with(word, mark::F_HAND);
    word = mark::with(word, mark::F_SETTINGS);
    settingsAsked = true;
    start(w);
  }
  void askPlace(const World& w) {                                   // p <city>, running or resting
    if (light && byHand && w.window && !w.inside) word = mark::with(word, mark::F_HAND);
    placeWaits = true;
    start(w);
  }
};
#define LIGHT(u, n, what)   CHECK((u).light && !(u).resting && (u).projectorOn && (u).presses == (n), "%s: light %d, resting %d, projector %s, %d presses", what, (u).light, (u).resting, (u).projectorOn ? "on" : "off", (u).presses)
#define RESTING(u, n, what) CHECK((u).resting && !(u).light && !(u).projectorOn && (u).presses == (n), "%s: light %d, resting %d, projector %s, %d presses", what, (u).light, (u).resting, (u).projectorOn ? "on" : "off", (u).presses)
#define HOTSPOT(u, n, on, what) CHECK((u).hotspot && !(u).light && !(u).resting && (u).projectorOn == (on) && (u).presses == (n), "%s: hotspot %d, projector %s, %d presses", what, (u).hotspot, (u).projectorOn ? "on" : "off", (u).presses)

static void testStartPaths() {
  printf("light or rest, and Power: every path\n");
  World in, out;                // inside and outside the window
  out.inside = false;

  { Unit u; u.start(in, true);  LIGHT(u, 1, "power-on inside the window");
    CHECK(u.fresh && u.last.power && u.last.why == Why::Inside, "a power-on is a fresh start and sends Power");
    u.sigh(in);                 LIGHT(u, 1, "a sigh after it");
    CHECK(!u.fresh && !u.last.power, "a sigh is no fresh start and sends nothing");
    u.sigh(in);                 LIGHT(u, 1, "a watchdog restart after it");
    u.askPlace(in);             LIGHT(u, 1, "a place lookup after it");
    u.offTime(out);             RESTING(u, 2, "the off time");
    u.sigh(out);                RESTING(u, 2, "a restart while resting");
    u.startTime(in);            LIGHT(u, 3, "the start time");
    u.sigh(out);                RESTING(u, 4, "a sigh that lands outside the window: the projector off first");
    CHECK(u.last.offFirst, "off first"); }

  { Unit u; u.start(out, true); RESTING(u, 0, "power-on outside the window: no IR");
    CHECK(u.fresh && !mark::has(u.word, mark::F_OWED), "resting owes nothing any more");
    u.sigh(out);                RESTING(u, 0, "a restart while resting");
    u.askPlace(out);            RESTING(u, 0, "a place lookup while resting: no IR");
    CHECK(mark::stateOf(u.word) == State::Resting, "still resting");
    u.startTime(in);            LIGHT(u, 1, "the start time sends Power by itself");
    u.offTime(out);             RESTING(u, 2, "the off time"); }

  { World w = in; w.saved = false; w.wifi = false;      // nothing saved, nobody at the page
    Unit u; u.start(w, true);   LIGHT(u, 1, "power-on without WiFi: hotspot, then the light without a clock");
    CHECK(u.hotspot && u.last.why == Why::NoClock, "the hotspot was open, there is no clock");
    u.sigh(w);                  LIGHT(u, 1, "a sigh without WiFi");
    CHECK(!u.hotspot, "no hotspot at a sigh"); }
  { World w = in; w.wifi = false;                       // saved, the router is gone, and the hotspot restarts the unit
    Unit u; u.start(w, true, false); HOTSPOT(u, 0, false, "power-on, the saved WiFi cannot be joined");
    CHECK(mark::has(u.word, mark::F_OWED) && mark::fresh(u.word), "Power stays owed, the start stays fresh");
    u.start(w);                 LIGHT(u, 1, "the start after that hotspot: the light, Power paid"); }

  for (int inside = 0; inside < 2; inside++) {          // first setup, with a wrong password on the way
    World none = inside ? in : out; none.saved = false; none.wifi = false;
    World wrong = none; wrong.saved = true;             // saved, does not join
    World good = inside ? in : out;
    Unit u; u.start(none, true, false); HOTSPOT(u, 0, false, "first setup: the hotspot");
    u.start(wrong, false, false);       HOTSPOT(u, 0, false, "first setup: wrong password, the hotspot again");
    CHECK(u.fresh && mark::has(u.word, mark::F_OWED), "still a fresh start, Power still owed");
    u.start(good);
    if (inside) { LIGHT(u, 1, "first setup done, inside: Power once"); CHECK(u.last.power, "Power"); }
    else        { RESTING(u, 0, "first setup done, outside: rest, no IR");
                  u.startTime(in); LIGHT(u, 1, "its first start time"); }
    u.sigh(inside ? in : out);
    if (inside) LIGHT(u, 1, "a sigh after the first setup: nothing owed"); }

  { Unit u; u.start(in, true);  LIGHT(u, 1, "running");
    u.holdButton(in);           HOTSPOT(u, 1, true, "settings while running: the projector stays on");
    CHECK(mark::stateOf(u.word) == State::Running, "the state stays Running");
    u.start(in);                LIGHT(u, 1, "closed, or saved and still inside: back in the light, no Power");
    CHECK(!u.last.power && !mark::has(u.word, mark::F_SETTINGS), "no Power, the mark is gone");
    u.holdButton(in);           HOTSPOT(u, 1, true, "settings again");
    u.start(out);               RESTING(u, 2, "saved with new times, outside now: the projector off, then rest");
    CHECK(u.last.offFirst, "off first"); }

  { Unit u; u.start(out, true); RESTING(u, 0, "resting");
    u.holdButton(out);          HOTSPOT(u, 0, false, "settings while resting: no IR");
    CHECK(mark::stateOf(u.word) == State::Resting, "the state stays Resting");
    u.start(out);               RESTING(u, 0, "closed: resting again, no IR");
    u.holdButton(out);          HOTSPOT(u, 0, false, "settings again");
    u.start(in);                LIGHT(u, 1, "saved with new times, inside now: Power, the light");
    u.holdButton(in);           HOTSPOT(u, 1, true, "and once more, running now");
    World allDay = in; allDay.window = false;
    u.start(allDay);            LIGHT(u, 1, "saved with start equal to off: on all day, no Power"); }
  { World allDay = out; allDay.window = false;          // resting, then start is set equal to off
    Unit u; u.start(out, true); RESTING(u, 0, "resting");
    u.holdButton(out);          HOTSPOT(u, 0, false, "settings while resting");
    u.start(allDay);            LIGHT(u, 1, "saved with start equal to off: Power, on all day");
    u.sigh(allDay);             LIGHT(u, 1, "a sigh, on all day"); }

  for (int kind = 0; kind < 2; kind++) {                // the schedule off, start equal to off
    World w = out; if (kind) w.window = false; else w.enabled = false;
    const char* name = kind ? "start equals off" : "schedule off";
    Unit u; u.start(w, true);   LIGHT(u, 1, name);
    CHECK(u.last.why == (kind ? Why::AllDay : Why::ScheduleOff), "%s: the reason", name);
    u.sigh(w);                  LIGHT(u, 1, name);
    u.holdButton(w);            HOTSPOT(u, 1, true, name);
    u.start(w);                 LIGHT(u, 1, name);
    Unit r; r.start(out, true); RESTING(r, 0, "resting, then a flash with it");
    r.sigh(w);                  LIGHT(r, 1, name); }

  { Unit u; u.start(out, true); RESTING(u, 0, "resting");
    u.runByHand(out);           LIGHT(u, 1, "r: a run by hand, Power");
    CHECK(u.byHand && u.last.why == Why::ByHand, "by hand");
    u.askPlace(out);            LIGHT(u, 1, "p during a run by hand: it goes on");
    CHECK(u.byHand, "still by hand");
    u.holdButton(out);          HOTSPOT(u, 1, true, "settings during a run by hand");
    CHECK(mark::has(u.word, mark::F_HAND), "the run by hand is kept through the hotspot");
    u.start(out);               LIGHT(u, 1, "closed: the run by hand goes on, no Power");
    CHECK(u.byHand, "still by hand");
    u.sigh(out);                RESTING(u, 2, "the next sigh ends it: the projector off, rest");
    u.runByHand(out);           LIGHT(u, 3, "r again");
    u.offTime(out);             RESTING(u, 4, "x ends it");
    u.runByHand(out);           LIGHT(u, 5, "r again");
    u.sigh(in);                 LIGHT(u, 5, "a run by hand that reaches the start time carries on");
    CHECK(!u.byHand && u.last.why == Why::Inside, "by the clock now");
    u.holdButton(in);           HOTSPOT(u, 5, true, "settings, inside the window");
    CHECK(!mark::has(u.word, mark::F_HAND), "nothing by hand to keep");
    u.start(out);               RESTING(u, 6, "the off time went by in the settings: the projector off, rest"); }

  { Unit u;                     // a flash onto a unit nobody switched on: the projector is not ours
    u.start(in);                CHECK(u.light && u.fresh && u.presses == 0, "first start after a flash, inside: the light, no IR");
    Unit v; v.start(out);       CHECK(v.resting && v.fresh && v.presses == 0, "first start after a flash, outside: rest, no IR");
    v.startTime(in);            CHECK(v.light && v.presses == 1, "its start time sends Power"); }

  { World w = in; w.wifi = false;                       // a sigh while the router is gone keeps the clock
    Unit u; u.start(in, true);  LIGHT(u, 1, "running");
    u.sigh(w);                  LIGHT(u, 1, "a sigh without WiFi: the kept clock, no hotspot");
    CHECK(!u.hotspot && u.last.why == Why::Inside, "by the kept clock"); }

  printf("light or rest: every combination\n");
  for (int n = 0; n < 3 * 128; n++) {
    StartIn i;
    i.was = (State)(n / 128);
    i.owed = n & 1; i.startFlag = n & 2; i.hand = n & 4; i.enabled = n & 8; i.window = n & 16; i.clock = n & 32; i.inside = n & 64;
    Start s = decideStart(i);
    bool byClock = i.enabled && i.window && i.clock;
    CHECK(s.run == (!byClock || i.inside || i.hand), "%d: run", n);
    CHECK(!s.power || s.run, "%d: Power without light", n);
    CHECK(!s.offFirst || !s.run, "%d: off presses with light", n);
    CHECK(!(s.power && s.offFirst), "%d: Power and off", n);
    if (s.run) CHECK(s.power == (i.owed || i.startFlag || i.was == State::Resting), "%d: Power", n);
    if (s.run && i.was == State::Running && !i.owed && !i.startFlag) CHECK(!s.power, "%d: a restart while running sent Power", n);
    if (s.run && i.was == State::None && !i.owed && !i.startFlag) CHECK(!s.power, "%d: a flash sent Power", n);
    if (!s.run && i.owed) CHECK(!s.offFirst, "%d: off presses after a power-on", n);
    if (!s.run && i.was != State::Running && !i.startFlag) CHECK(!s.offFirst, "%d: off presses for a projector that is not on", n);
    CHECK(s.byHand == (byClock && !i.inside && i.hand), "%d: by hand", n);
    uint32_t word = mark::withState(0, i.was);
    if (i.owed) word = mark::with(word, mark::F_OWED);
    if (i.hand) word = mark::with(word, mark::F_HAND);
    word = mark::with(word, mark::F_CLOCK);
    Clock c = { i.enabled, i.window, i.clock, i.inside };
    Start t = startStep(word, i.startFlag, c);
    CHECK(t.run == s.run && t.power == s.power && t.offFirst == s.offFirst && t.byHand == s.byHand, "%d: the step decides differently", n);
    CHECK(mark::stateOf(word) == (s.run ? State::Running : State::Resting), "%d: the state after", n);
    CHECK(!mark::has(word, mark::F_OWED) && !mark::has(word, mark::F_HAND) && mark::has(word, mark::F_CLOCK), "%d: the flags after", n);
  }
  for (int n = 0; n < 32; n++) {
    RestingIn i;
    i.enabled = n & 1; i.settingsAsked = n & 2; i.placeWaits = n & 4; i.clock = n & 8; i.inside = n & 16;
    RestingGo g = decideResting(i);
    if (i.settingsAsked) CHECK(g == RestingGo::Pass, "%d: the settings were asked for", n);
    else if (!i.enabled) CHECK(g == RestingGo::Start, "%d: the schedule is off", n);
    else if (i.clock && i.inside) CHECK(g == RestingGo::Start, "%d: inside the window", n);
    else if (i.placeWaits) CHECK(g == RestingGo::Pass, "%d: a place waits", n);
    else if (!i.clock) CHECK(g == RestingGo::Start, "%d: no clock", n);
    else CHECK(g == RestingGo::Rest, "%d: rest", n);
    uint32_t word = mark::with(mark::withState(0, State::Resting), mark::F_CLOCK);
    RestingGo h = restingStep(word, i);
    CHECK(h == g, "%d: the step decides differently", n);
    if (g == RestingGo::Start) CHECK(mark::stateOf(word) == State::Running && mark::has(word, mark::F_START), "%d: a start is not marked", n);
    else CHECK(mark::stateOf(word) == State::Resting && !mark::has(word, mark::F_START), "%d: the marks changed", n);
  }

  printf("the marks\n");
  CHECK(mark::fresh(0) && mark::fresh(0xFFFFFFFFu) && mark::fresh(0x12345678u), "a register that is not ours is a fresh start");
  uint32_t w = mark::with(0, mark::F_OWED);
  CHECK(mark::ours(w) && mark::fresh(w) && mark::has(w, mark::F_OWED), "Power owed alone is still a fresh start");
  w = mark::with(w, mark::F_CLOCK | mark::F_SETTINGS);
  CHECK(mark::fresh(w), "flags never make it look like it ran before");
  w = mark::withState(w, State::Running);
  CHECK(!mark::fresh(w) && mark::stateOf(w) == State::Running && mark::has(w, mark::F_OWED) && mark::has(w, mark::F_CLOCK), "Running, the flags kept");
  w = mark::withState(w, State::Resting);
  CHECK(!mark::fresh(w) && mark::stateOf(w) == State::Resting, "Resting");
  w = mark::without(w, mark::F_OWED);
  CHECK(!mark::has(w, mark::F_OWED) && mark::has(w, mark::F_CLOCK) && mark::stateOf(w) == State::Resting, "paid, the rest kept");
  CHECK(!mark::has(0x00000800u, mark::F_OWED) && mark::without(0x00000800u, mark::F_OWED) == 0x00000800u, "a register that is not ours has no flags");
  CHECK(mark::stateOf(mark::MAGIC | 7) == State::None, "a state that does not exist counts as none");
}

// ---------- the button ----------
// A finger and a clock for main/controls.cpp. The pin is polled every stepMs,
// as loop() does (16 ms, one frame) or the resting loop (50 ms).
struct Finger {
  ClickButton btn;
  uint8_t pin;
  uint32_t now, stepMs;
  int clicks = 0, holds = 0;
  uint32_t lastClickAt = 0, lastHoldAt = 0;

  Finger(uint8_t pin_, uint32_t holdMs, uint32_t stepMs_ = 16, uint32_t startAt = 1000, bool downAtBegin = false)
    : pin(pin_), now(startAt), stepMs(stepMs_) {
    fakePin[pin] = downAtBegin ? LOW : HIGH;
    btn.begin(pin, holdMs);
  }
  void pass(uint32_t ms) {                     // time goes by, the pin as it is
    for (uint32_t end = now + ms; (int32_t)(end - now) > 0;) {
      now += stepMs;
      ClickButton::Event e = btn.poll(now);
      if (e == ClickButton::CLICK) { clicks++; lastClickAt = now; }
      if (e == ClickButton::HOLD)  { holds++; lastHoldAt = now; }
    }
  }
  void down(uint32_t ms) { fakePin[pin] = LOW; pass(ms); }
  void up(uint32_t ms)   { fakePin[pin] = HIGH; pass(ms); }
};

static void testButton() {
  printf("the button: click, double click, hold, release, bounce\n");
  const uint8_t PIN = PIN_BTN_SURPRISE;
  { Finger f(PIN, SETTINGS_HOLD_MS);
    f.up(500);    CHECK(f.clicks == 0 && f.holds == 0, "nothing without a press");
    f.down(120);  CHECK(f.clicks == 0, "a click comes with the release, not before");
    f.up(100);    CHECK(f.clicks == 1 && f.holds == 0, "a short press is one click, got %d", f.clicks);
    f.up(2000);   CHECK(f.clicks == 1, "and only one"); }
  { Finger f(PIN, SETTINGS_HOLD_MS);
    f.down(100); f.up(100); uint32_t first = f.lastClickAt;
    f.down(100); f.up(100);
    CHECK(f.clicks == 2 && f.holds == 0, "two short presses are two clicks, got %d", f.clicks);
    CHECK(f.lastClickAt - first < DOUBLE_CLICK_MS, "close enough for main.ino to take them as a double click: %u ms", (unsigned)(f.lastClickAt - first)); }
  { Finger f(PIN, SETTINGS_HOLD_MS);          // contact bounce: shorter than DEBOUNCE_MS
    f.down(16); f.up(200);  CHECK(f.clicks == 0 && f.holds == 0, "16 ms is bounce");
    f.down(32); f.up(200);  CHECK(f.clicks == 0, "32 ms is bounce");
    f.down(64); f.up(200);  CHECK(f.clicks == 1, "64 ms is a click"); }
  { Finger f(PIN, SETTINGS_HOLD_MS);          // the press bounces at its start, then holds
    f.down(16); f.up(16); f.down(16); f.up(16); f.down(120); f.up(100);
    CHECK(f.clicks == 1 && f.holds == 0, "a bouncing press is one click, got %d", f.clicks); }
  { Finger f(PIN, SETTINGS_HOLD_MS);          // the edge of a click
    f.down(592); f.up(100); CHECK(f.clicks == 1, "just under 0.6 s is still a click");
    f.down(608); f.up(100); CHECK(f.clicks == 1 && f.holds == 0, "just over 0.6 s is nothing"); }
  { Finger f(PIN, SETTINGS_HOLD_MS);          // between 0.6 s and the hold: nothing
    for (uint32_t ms : { 700u, 1000u, 2000u, 2900u, 2976u }) { f.down(ms); f.up(300); }
    CHECK(f.clicks == 0 && f.holds == 0, "presses between 0.6 s and 3 s gave %d clicks, %d holds", f.clicks, f.holds); }
  { Finger f(PIN, SETTINGS_HOLD_MS);          // the hold
    uint32_t pressed = f.now;
    f.down(2990);  CHECK(f.holds == 0, "no hold before its time");
    f.down(100);   CHECK(f.holds == 1 && f.clicks == 0, "the hold comes with the finger still down");
    CHECK(f.lastHoldAt - pressed >= SETTINGS_HOLD_MS && f.lastHoldAt - pressed <= SETTINGS_HOLD_MS + 2 * 16, "%u ms after the press", (unsigned)(f.lastHoldAt - pressed));
    f.down(20000); CHECK(f.holds == 1, "once, however long it stays down");
    f.up(1000);    CHECK(f.holds == 1 && f.clicks == 0, "the release after a hold gives nothing");
    f.down(100); f.up(100); CHECK(f.clicks == 1 && f.holds == 1, "the next short press is a click again");
    f.down(3100); f.up(100); CHECK(f.holds == 2 && f.clicks == 1, "and the next long one a hold again"); }
  { Finger f(PIN, SETTINGS_HOLD_MS, 50);      // the resting loop looks every 50 ms
    uint32_t pressed = f.now;
    f.down(4000); f.up(500);
    CHECK(f.holds == 1 && f.clicks == 0 && f.lastHoldAt - pressed >= SETTINGS_HOLD_MS && f.lastHoldAt - pressed <= SETTINGS_HOLD_MS + 100,
          "at 50 ms: %d holds, %u ms after the press", f.holds, (unsigned)(f.lastHoldAt - pressed));
    f.down(100); f.up(100); CHECK(f.clicks == 1, "at 50 ms a 100 ms press is a click"); }
  { Finger f(PIN_ENC_SW, 0);                  // the encoder's button has no hold
    f.down(100); f.up(100);   CHECK(f.clicks == 1, "the encoder clicks");
    f.down(700); f.up(100);   CHECK(f.clicks == 1 && f.holds == 0, "its long press does nothing");
    f.down(10000); f.up(100); CHECK(f.clicks == 1 && f.holds == 0, "however long"); }
  { Finger f(PIN, SETTINGS_HOLD_MS, 16, 1000, true);   // down already at begin(): the finger never left, or it is stuck
    f.down(10000); CHECK(f.holds == 0 && f.clicks == 0, "a button that is down at the start gives nothing");
    f.up(100);     CHECK(f.holds == 0 && f.clicks == 0, "nor its release");
    f.down(100); f.up(100);  CHECK(f.clicks == 1, "the next press counts");
    f.down(3100); f.up(100); CHECK(f.holds == 1, "and the next hold"); }
  { Finger f(PIN, SETTINGS_HOLD_MS, 16, 0xFFFFF800u);  // millis() runs over after 49 days
    f.down(3100); CHECK(f.holds == 1, "a hold over the turn of millis()");
    f.up(100); f.down(100); f.up(100); CHECK(f.clicks == 1, "a click after it"); }
}

int main(int argc, char** argv) {
  testRules();
  testLocalTime();
  std::set<std::string> systemRules;
  if (argc > 1) systemRules = testSystemZones(argv[1]);
  testWallClock(systemRules);
  testWindow();
  testClockChanges();
  testStartPaths();
  testButton();
  printf("%d checks, %d failed\n", checks, fails);
  return fails ? 1 : 0;
}
