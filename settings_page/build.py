#!/usr/bin/env python3
"""build.py: puts the settings page together and writes main/page_data.h.

    python3 build.py

page.html, page.css, page.js, the time zones (from this computer's zone files,
zones.py) and the cities (cities.tsv) become one HTML file with nothing loaded
from outside. It is gzipped and written into main/page_data.h as bytes; the
lamp sends them as they are. The same input gives the same bytes.

After a change to the page: run this, then compile and flash (../flash.sh).
To look at the page without a lamp: python3 mock.py.
"""
import gzip
import json
import os
import sys

import checks
import zones

HERE = os.path.dirname(os.path.abspath(__file__))
HEADER = os.path.join(HERE, "..", "main", "page_data.h")
CITIES = os.path.join(HERE, "cities.tsv")
LIMIT = 60_000                 # bytes of the gzipped page


def read(name):
    with open(os.path.join(HERE, name), encoding="utf-8") as fh:
        return fh.read()


def js_text(s):
    """s as the inside of a JavaScript string in double quotes."""
    out = json.dumps(s, ensure_ascii=False)[1:-1]
    return out.replace("</", "<\\/").replace("\u2028", "\\u2028").replace("\u2029", "\\u2029")


def base36(n):
    digits, s = "0123456789abcdefghijklmnopqrstuvwxyz", ""
    while True:
        n, r = divmod(n, 36)
        s = digits[r] + s
        if n == 0:
            return s


def zone_table():
    """The table's text for the page, and every zone name in the page's order."""
    table, left_out = zones.make_table()
    text = zones.table_text(table)
    old = read("zones.tsv") if os.path.exists(zones.TABLE) else None
    if old != text:
        with open(zones.TABLE, "w", encoding="utf-8") as fh:
            fh.write(text)
        if old is not None:
            print("zones.tsv changed (the system's zone files did). Check it: python3 zones.py --check")
    names = [n.lstrip("!") for _, group in table for n in group]
    return text.rstrip("\n"), names


def city_table(zone_names):
    """name|country|latitude|longitude|zone as a number in base 36|other names"""
    at = {name: i for i, name in enumerate(zone_names)}
    lines = []
    for n, line in enumerate(read("cities.tsv").split("\n"), 1):
        if not line.strip() or line.startswith("#"):
            continue
        name, cc, lat, lon, zone, other = (line.split("\t") + [""] * 6)[:6]
        ok = (checks.valid_place_name(name) and checks.valid_cc(cc) and checks.valid_coord(lat, 90)
              and checks.valid_coord(lon, 180) and "|" not in name + other)
        if not ok:
            raise SystemExit(f"build.py: cities.tsv line {n}: the lamp would refuse {name!r}")
        lines.append("|".join([name, cc, lat, lon, base36(at[zone]) if zone in at else "", other]))
    return "\n".join(lines)


def page():
    """The whole page as one HTML text."""
    zone_text, zone_names = zone_table()
    js = read("page.js")
    for mark in ('"@ZONES@"', '"@CITIES@"'):
        if js.count(mark) != 1:
            raise SystemExit(f"build.py: page.js must have {mark} exactly once")
    js = js.replace('"@ZONES@"', '"' + js_text(zone_text) + '"')
    js = js.replace('"@CITIES@"', '"' + js_text(city_table(zone_names)) + '"')
    css = read("page.css")
    html = read("page.html")
    for mark in ("/*CSS*/", "/*JS*/"):
        if html.count(mark) != 1:
            raise SystemExit(f"build.py: page.html must have {mark} exactly once")
    if "</script" in js.lower() or "</style" in css.lower():
        raise SystemExit("build.py: a closing tag inside page.js or page.css would end it early")
    return html.replace("/*CSS*/", css).replace("/*JS*/", js)


def packed(html):
    return gzip.compress(html.encode("utf-8"), 9, mtime=0)


def header(data):
    rows = [",".join(f"0x{b:02x}" for b in data[i:i + 24]) for i in range(0, len(data), 24)]
    return ("// page_data.h: the settings page, gzipped. Built by settings_page/build.py, do not edit.\n"
            "#pragma once\n#include <stdint.h>\n#include <stddef.h>\n"
            "static const uint8_t PAGE_GZ[] = {\n  " + ",\n  ".join(rows) + " };\n"
            "constexpr size_t PAGE_GZ_LEN = sizeof PAGE_GZ;\n")


def main():
    html = page()
    data = packed(html)
    if gzip.decompress(data).decode("utf-8") != html:
        raise SystemExit("build.py: the packed page does not unpack to itself")
    if len(data) > LIMIT:
        raise SystemExit(f"build.py: the page is {len(data)} bytes gzipped, more than {LIMIT}")
    with open(HEADER, "w", encoding="utf-8") as fh:
        fh.write(header(data))
    print(f"page: {len(html.encode('utf-8'))} bytes, gzipped {len(data)} bytes, written to main/page_data.h")


if __name__ == "__main__":
    sys.exit(main())
