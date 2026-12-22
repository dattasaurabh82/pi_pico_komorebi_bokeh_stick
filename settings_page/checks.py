"""checks.py: the limits the lamp checks, in Python.

The same rules as main/settings_core.cpp (times, zone names, zone rules) and
main/place.cpp (a place). build.py checks the tables with them, mock.py checks
every /save with them. Change them here when the firmware's checks change.
"""
import re

ZONE_BYTES = 40      # settings::Values::zone, the end included
RULE_BYTES = 48      # settings::Values::rule
SSID_BYTES = 32      # WifiPortal::Creds::ssid, without the end
PASS_MIN, PASS_MAX = 8, 63
PLACE_NAME_BYTES = 31    # place::Info::name, without the end


def valid_time(s):
    """HH:MM, two digits each, 00:00 to 23:59."""
    return bool(re.fullmatch(r"[0-9]{2}:[0-9]{2}", s)) and int(s[:2]) <= 23 and int(s[3:]) <= 59


def valid_zone(s):
    """The letters a zone name can have: Europe/Berlin, Etc/GMT+5."""
    return bool(re.fullmatch(r"[A-Za-z][A-Za-z0-9/_+-]*", s)) and 2 <= len(s) < ZONE_BYTES


class _Rule:
    """Reads a POSIX rule the way settings_core.cpp does, piece by piece."""

    def __init__(self, s):
        self.s, self.i = s, 0

    def peek(self):
        return self.s[self.i] if self.i < len(self.s) else ""

    def take(self, c):
        if self.peek() == c:
            self.i += 1
            return True
        return False

    def number(self, max_digits, lo, hi):
        n, v = 0, 0
        while n < max_digits and self.peek().isascii() and self.peek().isdigit():
            v = v * 10 + int(self.peek())
            self.i += 1
            n += 1
        more = self.peek().isascii() and self.peek().isdigit()
        return n > 0 and not more and lo <= v <= hi

    def name(self):                         # CET, or <+03>
        n = 0
        letter = lambda c: c.isascii() and c.isalpha()
        if self.take("<"):
            while letter(self.peek()) or (self.peek().isascii() and self.peek().isdigit()) or self.peek() in ("+", "-"):
                self.i += 1
                n += 1
            if not self.take(">"):
                return False
        else:
            while letter(self.peek()):
                self.i += 1
                n += 1
        return 3 <= n <= 10

    def clock(self, max_hours):             # [+-]h[:mm[:ss]]
        if self.peek() in ("+", "-"):
            self.i += 1
        if not self.number(3, 0, max_hours):
            return False
        for _ in range(2):
            if self.peek() != ":":
                break
            self.i += 1
            if not self.number(2, 0, 59):
                return False
        return True

    def change_day(self):                   # M3.5.0/3, J60, 59
        if self.take("M"):
            if not self.number(2, 1, 12) or not self.take("."):
                return False
            if not self.number(1, 1, 5) or not self.take("."):
                return False
            if not self.number(1, 0, 6):
                return False
        elif self.take("J"):
            if not self.number(3, 1, 365):
                return False
        elif not self.number(3, 0, 365):
            return False
        if self.take("/"):
            return self.clock(167)
        return True


def valid_rule(s):
    """A whole POSIX time zone rule, as settings::validRule."""
    if not (4 <= len(s) < RULE_BYTES) or not s.isascii():
        return False
    r = _Rule(s)
    if not r.name() or not r.clock(24):
        return False
    if r.i == len(s):
        return True                         # no summer time
    if not r.name():
        return False
    if r.peek() != "," and not r.clock(24):
        return False
    if not r.take(",") or not r.change_day():
        return False
    if not r.take(",") or not r.change_day():
        return False
    return r.i == len(s)


def valid_ssid(s):
    return 1 <= len(s.encode("utf-8")) <= SSID_BYTES and "\0" not in s


def valid_pass(s):
    """Empty (an open network) or 8 to 63 bytes."""
    n = len(s.encode("utf-8"))
    return n == 0 or (PASS_MIN <= n <= PASS_MAX and "\0" not in s)


def valid_place_name(s):
    return 1 <= len(s.encode("utf-8")) <= PLACE_NAME_BYTES and not any(ord(c) < 32 for c in s)


def valid_cc(s):
    return bool(re.fullmatch(r"[A-Za-z]{2}", s))


NOW_MIN, NOW_MAX = 1700000000, 4102444800   # NOW_MIN and NOW_MAX in main/portal_core.h


def valid_now(s):
    """The device's clock: digits, 10 at most, a time after Nov 2023 and before 2100. A wrong one is left out, never refused."""
    return isinstance(s, str) and 1 <= len(s) <= 10 and s.isascii() and s.isdigit() and NOW_MIN < int(s) < NOW_MAX


def valid_coord(s, limit):
    """A plain decimal number within -limit to limit."""
    return bool(re.fullmatch(r"-?[0-9]{1,3}(\.[0-9]{1,6})?", s)) and -limit <= float(s) <= limit
