"""zones.py: the page's time zone table, made from the system's zone files.

The lamp does not know time zones by name. The page sends the POSIX rule of
the chosen zone, and that rule is the last line of the zone's file in
/usr/share/zoneinfo. This file reads those lines and writes zones.tsv:

    rule <tab> name,name,!name,...

One line per rule, the names that share it behind it. A name with "!" is an
old or extra name: the page knows its rule (a phone may report it) and does
not offer it in the search. Offered are the names of the system's zone.tab,
and UTC.

    python3 zones.py --check    compares every rule with Python's zoneinfo, hour
                                by hour, and the rules in PICO_RULE with the ones
                                they stand in for. Run it after a system update
                                has changed the zone files (build.py says so).
"""
import bisect
import calendar
import datetime
import hashlib
import os
import re
import sys

import checks

ZONEINFO = "/usr/share/zoneinfo"
HERE = os.path.dirname(os.path.abspath(__file__))
TABLE = os.path.join(HERE, "zones.tsv")

NOT_ZONES = {"posixrules", "Factory", "localtime"}   # files that are no zone of their own
NOT_DIRS = {"posix", "right"}                         # copies of the whole tree, where they exist

# The lamp reads a rule with its own code (main/schedule_core.cpp), negative
# times included (Greenland changes at -1:00), so every rule goes out as it is.
# A rule that has to be sent in another form would be listed here.
PICO_RULE = {}


# ---------- reading the zone files ----------

def read_zone_files(root=ZONEINFO):
    """{name: (rule, digest of the file)} for every zone file under root."""
    root = os.path.realpath(root)
    found = {}
    for folder, dirs, files in os.walk(root):
        dirs[:] = sorted(d for d in dirs if d not in NOT_DIRS)
        for f in sorted(files):
            path = os.path.join(folder, f)
            name = os.path.relpath(path, root).replace(os.sep, "/")
            if name in NOT_ZONES:
                continue
            with open(path, "rb") as fh:
                data = fh.read()
            if data[:4] != b"TZif":
                continue                          # zone.tab, tzdata.zi, +VERSION and the like
            rule = data.rstrip(b"\n").rsplit(b"\n", 1)[-1].decode("ascii", "replace") if data.endswith(b"\n") else ""
            found[name] = (rule, hashlib.sha256(data).hexdigest())
    return found


def offered_names(root=ZONEINFO):
    """The names the search offers: the ones of zone.tab, and UTC."""
    names = {"UTC"}
    try:
        with open(os.path.join(root, "zone.tab"), encoding="utf-8") as fh:
            for line in fh:
                parts = line.rstrip("\n").split("\t")
                if not line.startswith("#") and len(parts) >= 3:
                    names.add(parts[2])
    except OSError:
        return None                               # no zone.tab: offer every name
    return names


def make_table(root=ZONEINFO):
    """[(rule for the lamp, [names])], and a list of what was left out and why."""
    by_rule, left_out = {}, []
    offered = offered_names(root)
    for name, (rule, _) in sorted(read_zone_files(root).items()):
        if not checks.valid_zone(name):
            left_out.append((name, "the lamp would refuse the name"))
            continue
        if not rule:
            left_out.append((name, "the file has no rule in its last line"))
            continue
        rule = PICO_RULE.get(rule, rule)
        if not checks.valid_rule(rule):
            left_out.append((name, f"the lamp would refuse the rule {rule}"))
            continue
        shown = offered is None or name in offered
        by_rule.setdefault(rule, []).append(name if shown else "!" + name)
    table = sorted(by_rule.items(), key=lambda item: sorted(n.lstrip("!") for n in item[1])[0])
    return table, left_out


def table_text(table):
    return "".join(f"{rule}\t{','.join(names)}\n" for rule, names in table)


def read_table(path=TABLE):
    with open(path, encoding="utf-8") as fh:
        return [(rule, names.split(",")) for rule, names in (line.rstrip("\n").split("\t") for line in fh if line.strip())]


# ---------- what a rule means: used by --check only ----------

_NAME = r"(?:<[A-Za-z0-9+-]+>|[A-Za-z]+)"
_TIME = r"[+-]?[0-9]+(?::[0-9]+(?::[0-9]+)?)?"


def _seconds(text):
    sign = -1 if text.startswith("-") else 1
    parts = [int(p) for p in text.lstrip("+-").split(":")] + [0, 0]
    return sign * (parts[0] * 3600 + parts[1] * 60 + parts[2])


def parse_rule(rule):
    """(winter offset, summer offset, start, end): seconds east of UTC, the changes as text."""
    m = re.fullmatch(rf"({_NAME})({_TIME})(?:({_NAME})({_TIME})?,([^,]+),([^,]+))?", rule)
    if not m:
        raise ValueError(f"not a rule this file can read: {rule}")
    std = -_seconds(m[2])
    if not m[3]:
        return std, None, None, None
    return std, (-_seconds(m[4]) if m[4] else std + 3600), m[5], m[6]


def _change(spec, year):
    """A change of the year as seconds since 1970, read as if the wall clock were UTC."""
    day, _, time = spec.partition("/")
    seconds = _seconds(time) if time else 7200
    if day[0] == "M":
        month, week, weekday = (int(p) for p in day[1:].split("."))
        first = (datetime.date(year, month, 1).weekday() + 1) % 7      # Sunday is 0
        d = 1 + (weekday - first) % 7 + 7 * (week - 1)
        while d > calendar.monthrange(year, month)[1]:
            d -= 7
        date = datetime.date(year, month, d)
    elif day[0] == "J":                                                 # 1 to 365, 29 February never counted
        n = int(day[1:])
        date = datetime.date(year, 1, 1) + datetime.timedelta(n - 1 + (1 if calendar.isleap(year) and n >= 60 else 0))
    else:                                                               # 0 to 365, 29 February counted
        date = datetime.date(year, 1, 1) + datetime.timedelta(int(day))
    return calendar.timegm(date.timetuple()) + seconds


class Clock:
    """The offset a rule gives at any moment between two years."""

    def __init__(self, rule, first_year, last_year):
        std, dst, start, end = parse_rule(rule)
        self.std = std
        self.events = []
        if dst is not None:
            for y in range(first_year - 1, last_year + 2):
                self.events.append((_change(start, y) - std, dst))
                self.events.append((_change(end, y) - dst, std))
            self.events.sort()
        self.times = [t for t, _ in self.events]

    def offset(self, t):
        i = bisect.bisect_right(self.times, t) - 1
        return self.events[i][1] if i >= 0 else self.std


def _hours(first_year, last_year):
    return range(calendar.timegm((first_year, 1, 1, 0, 0, 0)), calendar.timegm((last_year + 1, 1, 1, 0, 0, 0)), 3600)


def _stamp(t):
    return datetime.datetime.fromtimestamp(t, datetime.timezone.utc).strftime("%Y-%m-%d %H:%M")


def check(root=ZONEINFO):
    import zoneinfo

    files = read_zone_files(root)
    print(f"{len(files)} zone files under {root}")

    # 1. every rule against the zone file it comes from, as Python's zoneinfo reads it
    first_year, last_year = 2027, 2030
    seen, odd = {}, []
    for name, (rule, digest) in sorted(files.items()):
        if not rule:
            continue
        if digest in seen:                        # the same file under another name
            if seen[digest]:
                odd.append((name, *seen[digest]))
            continue
        zone = zoneinfo.ZoneInfo(name)
        clock = Clock(rule, first_year, last_year)
        wrong = [t for t in _hours(first_year, last_year)
                 if datetime.datetime.fromtimestamp(t, zone).utcoffset().total_seconds() != clock.offset(t)]
        seen[digest] = (rule, len(wrong), _stamp(wrong[0]), _stamp(wrong[-1])) if wrong else None
        if wrong:
            odd.append((name, *seen[digest]))
    print(f"\nRule against zoneinfo, every hour of {first_year} to {last_year}:")
    if not odd:
        print("  every rule gives the zone's time in every hour")
    for name, rule, n, a, b in odd:
        print(f"  {name}: {rule} differs in {n} hours, first {a} UTC, last {b} UTC")

    # 2. the rules sent in place of the ones the Pico misreads
    first_year, last_year = 2027, 2035
    print(f"\nRules sent in place of another, every hour of {first_year} to {last_year}:")
    for real, sent in PICO_RULE.items():
        a, b = Clock(real, first_year, last_year), Clock(sent, first_year, last_year)
        wrong = [t for t in _hours(first_year, last_year) if a.offset(t) != b.offset(t)]
        users = sorted(n for n, (r, _) in files.items() if r == real)
        print(f"  {real}\n  sent as {sent}\n  used by {', '.join(users)}")
        print(f"  differs in {len(wrong)} hours:")
        for t in wrong:
            local = datetime.datetime.fromtimestamp(t + a.offset(t), datetime.timezone.utc)
            print(f"    {_stamp(t)} UTC, there {local.strftime('%A %Y-%m-%d %H:%M')}")
        for other in ("M3.5.6/23", "M3.4.6/23"):
            alt = real.replace("M3.5.0/-1", other)
            if alt != real:
                c = Clock(alt, first_year, last_year)
                print(f"  for comparison, {alt}: {sum(a.offset(t) != c.offset(t) for t in _hours(first_year, last_year))} hours")

    # 3. what the table leaves out
    table, left_out = make_table(root)
    names = sum(len(n) for _, n in table)
    print(f"\nTable: {names} names, {len(table)} rules, {sum(1 for _, n in table for x in n if not x.startswith('!'))} offered in the search")
    for name, why in left_out:
        print(f"  left out: {name}, {why}")


if __name__ == "__main__":
    if sys.argv[1:] == ["--check"]:
        check()
    else:
        print(__doc__)
