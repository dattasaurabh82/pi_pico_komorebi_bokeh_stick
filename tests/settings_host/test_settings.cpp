// Host tests for main/settings_core.{h,cpp}. Build + run:
//   cd tests/settings_host && ./run.sh
// No hardware, no Arduino. Argument: the Mac's zone folder, every rule in it is read.
#include "../../main/settings_core.h"
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <string>

static int fails = 0, checks = 0;
#define CHECK(cond, ...) do { checks++; if (!(cond)) { fails++; printf("  FAIL %s:%d: ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

using namespace settings;

static Values berlin() {
  Values v;
  memset(&v, 0, sizeof v);
  v.startMin = 16 * 60; v.offMin = 21 * 60; v.skipWeekends = true;
  strcpy(v.zone, "Europe/Berlin");
  strcpy(v.rule, "CET-1CEST,M3.5.0,M10.5.0/3");
  return v;
}
static bool wrongIs(const Values& v, const char* field) {
  const char* w = firstWrong(v);
  return w && strcmp(w, field) == 0;
}

int main(int argc, char** argv) {
  printf("times\n");
  uint16_t m = 9999;
  CHECK(parseTime("00:00", m) && m == 0, "00:00 gave %u", m);
  CHECK(parseTime("16:05", m) && m == 965, "16:05 gave %u", m);
  CHECK(parseTime("23:59", m) && m == 1439, "23:59 gave %u", m);
  for (const char* s : { "", "24:00", "16:60", "1:00", "16:0", "16-00", "16:000", "ab:cd", " 6:00", "-1:00", "16:00 " })
    CHECK(!parseTime(s, m), "'%s' was taken as a time", s);
  CHECK(!parseTime(nullptr, m), "no text was taken as a time");
  char t[6];
  for (unsigned i = 0; i < 1440; i++) {
    formatTime((uint16_t)i, t);
    CHECK(parseTime(t, m) && m == i, "minute %u came back as %s, %u", i, t, m);
  }

  printf("zone names\n");
  for (const char* s : { "Europe/Berlin", "America/Argentina/ComodRivadavia", "Etc/GMT+12", "UTC", "GB", "America/Port-au-Prince" })
    CHECK(validZone(s), "%s refused", s);
  for (const char* s : { "", "/x/y", "Europe Berlin", "<b>", "Europe/Z\xC3\xBCrich", "a", "a234567890123456789012345678901234567890" })
    CHECK(!validZone(s), "'%s' was taken as a zone", s);

  printf("rules\n");
  for (const char* s : { "CET-1CEST,M3.5.0,M10.5.0/3", "CST-8", "EST5EDT,M3.2.0,M11.1.0", "IST-5:30", "<-03>3",
                         "IST-2IDT,M3.4.4/26,M10.5.0", "<-02>2<-01>,M3.5.0/-1,M10.5.0/0", "<+1030>-10:30<+11>-11,M10.1.0,M4.1.0", "UTC0" })
    CHECK(validRule(s), "%s refused", s);
  for (const char* s : { "", "CET", "CE-1", "CET-1CEST", "CET-1CEST,M3.5.0", "CET-1CEST,M13.5.0,M10.5.0", "CET-1CEST,M3.6.0,M10.5.0",
                         "CET-1CEST,M3.5.7,M10.5.0", "CET-1CEST,M3.5.0,M10.5.0/3 ", "CET-1CEST,M3.5.0,M10.5.0,x", "CET-25", "<CET-1", "CET--1",
                         "CET-1CEST,M3.5.0,M10.5.0/168", "CET-1CEST,M3.5.0/2:00:00,M10.5.0/3:00:00xxxxxxxxx" })
    CHECK(!validRule(s), "'%s' was taken as a rule", s);

  printf("which field is wrong\n");
  CHECK(!firstWrong(berlin()), "Berlin refused");
  Values v = berlin(); v.startMin = 1440; CHECK(wrongIs(v, "start"), "start 24:00");
  v = berlin(); v.offMin = 5000; CHECK(wrongIs(v, "off"), "off 5000");
  v = berlin(); v.zone[0] = 0; CHECK(!firstWrong(v), "an empty zone is allowed: never set");
  v = berlin(); strcpy(v.zone, "a b"); CHECK(wrongIs(v, "zone"), "zone with a space");
  v = berlin(); memset(v.zone, 'a', sizeof v.zone); CHECK(wrongIs(v, "zone"), "zone without an end");
  v = berlin(); v.rule[0] = 0; CHECK(wrongIs(v, "rule"), "empty rule");
  v = berlin(); memset(v.rule, 'A', sizeof v.rule); CHECK(wrongIs(v, "rule"), "rule without an end");

  printf("the record\n");
  Values b;
  Record r = pack(berlin());
  CHECK(unpack(r, b) && b.startMin == 960 && b.offMin == 1260 && b.skipWeekends && !strcmp(b.zone, "Europe/Berlin")
        && !strcmp(b.rule, "CET-1CEST,M3.5.0,M10.5.0/3"), "Berlin did not come back as it was");
  memset(&r, 0xFF, sizeof r); CHECK(!unpack(r, b), "erased flash was taken as a record");
  memset(&r, 0, sizeof r);    CHECK(!unpack(r, b), "zeros were taken as a record");
  for (size_t i = 0; i < sizeof(Record); i++) {
    r = pack(berlin());
    ((uint8_t*)&r)[i] ^= 0x01;
    b = berlin(); b.startMin = 7;
    CHECK(!unpack(r, b) && b.startMin == 7, "a wrong bit in byte %zu was not seen", i);
  }

  if (argc > 1) {
    printf("every zone of the system\n");
    namespace fs = std::filesystem;
    std::set<std::string> rules;
    int zones = 0; size_t longestZone = 0, longestRule = 0;
    fs::path root = argv[1];
    for (auto& e : fs::recursive_directory_iterator(root, fs::directory_options::follow_directory_symlink)) {
      if (!e.is_regular_file()) continue;
      std::ifstream f(e.path(), std::ios::binary);
      std::stringstream ss; ss << f.rdbuf();
      std::string d = ss.str();
      if (d.compare(0, 4, "TZif") != 0 || d.size() < 3 || d.back() != '\n') continue;
      size_t nl = d.rfind('\n', d.size() - 2);
      std::string rule = d.substr(nl + 1, d.size() - nl - 2);
      if (rule.empty()) continue;              // no rule for the future in the file
      std::string zone = e.path().lexically_relative(root).string();
      zones++;
      rules.insert(rule);
      longestZone = std::max(longestZone, zone.size());
      longestRule = std::max(longestRule, rule.size());
      CHECK(validZone(zone.c_str()), "zone %s refused", zone.c_str());
      CHECK(validRule(rule.c_str()), "%s: rule %s refused", zone.c_str(), rule.c_str());
    }
    CHECK(zones > 300, "only %d zones found in %s", zones, argv[1]);
    printf("  %d zones, %zu different rules, longest name %zu, longest rule %zu\n", zones, rules.size(), longestZone, longestRule);
  }

  printf("%d checks, %d failed\n", checks, fails);
  return fails ? 1 : 0;
}
