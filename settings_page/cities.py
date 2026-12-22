"""cities.py: the page's city list, cities.tsv, made from GeoNames.

    python3 cities.py /path/to/cities15000.txt

Needed only to renew or change the list: build.py reads cities.tsv, not
GeoNames. The download (https://download.geonames.org/export/dump/cities15000.zip,
CC BY 4.0) is not kept in the repo.

cities.tsv, biggest city first:

    name <tab> country <tab> latitude <tab> longitude <tab> time zone <tab> other names

Other names come from city_names.tsv, kept by hand: what people also call the
city (München, Peking, Bombay). Accents and ae, oe, ue need no entry there, the
page's search folds them by itself.
"""
import os
import sys
import unicodedata

import checks

HERE = os.path.dirname(os.path.abspath(__file__))
TABLE = os.path.join(HERE, "cities.tsv")
OTHER_NAMES = os.path.join(HERE, "city_names.tsv")

# ---------- which cities are in ----------
WORLD_MIN = 1_000_000          # every city this big,
WORLD_PER_COUNTRY = 40         #   but not more per country than this (China alone has 180)
COUNTRY_TOP = 8                # the biggest of each country,
COUNTRY_TOP_MIN = 300_000      #   when they are this big
COUNTRY_FIRST = 2              # the two biggest of each country in any case,
COUNTRY_FIRST_MIN = 100_000    #   from this size
BIGGER = {"DE": 100_000, "AT": 50_000, "CH": 50_000, "IN": 400_000}   # more of these countries
STATE_CAPITALS = {"IN"}        # and the capital of each state there
SEAT_MIN = 100_000             # a seat of government that is not the capital (The Hague, La Paz)
NOT_CITIES = {"PPLX", "PPLH", "PPLQ", "PPLW", "PPLCH"}   # parts of a city, places that are gone
# Known far beyond their size, or behind the biggest of a big country.
# Name as in GeoNames, "_" for a space, then the country.
ALSO = """
    Venice|IT Florence|IT Bologna|IT Verona|IT Strasbourg|FR Bordeaux|FR Nice|FR Brugge|BE Gent|BE
    Oxford|GB Cambridge|GB Cardiff|GB Belfast|GB Bilbao|ES Granada|ES Palma|ES Porto|PT Dubrovnik|HR
    Bergen|NO Tromsø|NO Århus|DK Tampere|FI Tartu|EE Weimar|DE Dessau|DE Tübingen|DE Konstanz|DE Bamberg|DE
    San_Francisco|US Seattle|US Boston|US Miami|US Denver|US Atlanta|US Portland|US Las_Vegas|US
    New_Orleans|US Detroit|US Minneapolis|US Honolulu|US Austin|US San_Jose|US Vancouver|CA Québec|CA Cusco|PE
    Kandy|LK Chiang_Mai|TH Siem_Reap|KH Zanzibar|TZ
    Leh|IN Mangaluru|IN Kollam|IN Thrissur|IN Udaipur|IN Haridwar|IN Mathura|IN Puri|IN Tirupati|IN
    Gaya|IN Ooty|IN Manali|IN Dharamsala|IN Ayodhya|IN Silchar|IN Dibrugarh|IN
"""
ALSO = {tuple(c.replace("_", " ").split("|")) for c in ALSO.split()}
# In GeoNames as a city, and a part of one (Brooklyn), or a district counted as one.
NOT = """
    Brooklyn|US Queens|US Manhattan|US The_Bronx|US Staten_Island|US Marne_La_Vallée|FR
    Borivli|IN Najafgarh|IN Narela|IN Ambattur|IN Pimpri|IN Rasapūdipalem|IN Kanayannur|IN
    Nowrangapur|IN Bilimora|IN Kallakurichi|IN Pudong|CN Bao'an|CN
"""
NOT = {tuple(c.replace("_", " ").split("|")) for c in NOT.split()}
# Letters of a transliteration (Ghāziābād, Thāne): such a name is taken without them.
TRANSLIT = set("āīūēōĀĪŪĒŌṭḍṇṣḥṛṁṅṬḌṢḤʻʿʾ‘’")


def fold(s):
    """As the page's search folds a name: no accents, small letters."""
    s = s.lower().replace("ß", "ss").replace("æ", "ae").replace("ø", "o").replace("ł", "l").replace("đ", "d").replace("ı", "i")
    s = "".join(c for c in unicodedata.normalize("NFD", s) if not unicodedata.combining(c))
    s = s.replace("'", "").replace("\u2019", "").replace("`", "")
    return " ".join("".join(c if c.isalnum() else " " for c in s).split())


def read_geonames(path):
    cities = []
    with open(path, encoding="utf-8") as fh:
        for line in fh:
            f = line.rstrip("\n").split("\t")
            if f[7] in NOT_CITIES or (f[1], f[8]) in NOT:
                continue
            cities.append({"name": f[1], "ascii": f[2], "alt": f[3].split(","), "lat": float(f[4]), "lon": float(f[5]),
                           "code": f[7], "cc": f[8], "pop": int(f[14]), "zone": f[17]})
    cities.sort(key=lambda c: (-c["pop"], c["name"], c["cc"]))
    return cities


def choose(cities):
    chosen, rank, world, also_seen = [], {}, {}, set()
    for c in cities:                              # biggest first
        cc = c["cc"]
        rank[cc] = rank.get(cc, 0) + 1
        why = None
        if c["code"] == "PPLC":
            why = "capital"
        elif c["code"] == "PPLG" and c["pop"] >= SEAT_MIN:
            why = "seat"
        elif c["pop"] >= WORLD_MIN and world.get(cc, 0) < WORLD_PER_COUNTRY:
            why = "world"
        elif rank[cc] <= COUNTRY_TOP and c["pop"] >= COUNTRY_TOP_MIN:
            why = "country"
        elif rank[cc] <= COUNTRY_FIRST and c["pop"] >= COUNTRY_FIRST_MIN:
            why = "country"
        elif cc in BIGGER and c["pop"] >= BIGGER[cc]:
            why = "more"
        elif cc in STATE_CAPITALS and c["code"] == "PPLA":
            why = "state"
        elif (c["name"], cc) in ALSO and (c["name"], cc) not in also_seen:
            why = "also"
        also_seen.add((c["name"], cc))
        if c["pop"] >= WORLD_MIN and why:
            world[cc] = world.get(cc, 0) + 1
        if why:
            chosen.append((c, why))
    return chosen


def number(x):
    return f"{x:.3f}".rstrip("0").rstrip(".")


def main(path):
    other, used = {}, set()
    with open(OTHER_NAMES, encoding="utf-8") as fh:
        for line in fh:
            if line.strip() and not line.startswith("#"):
                name, cc, names = line.rstrip("\n").split("\t")
                other[(name, cc)] = [n.strip() for n in names.split(",") if n.strip()]

    rows, seen, counts, notes = [], set(), {}, []
    for c, why in choose(read_geonames(path)):
        name = c["name"]
        if not checks.valid_place_name(name) or TRANSLIT & set(name):
            name = c["ascii"]
        if not checks.valid_place_name(name) or not checks.valid_cc(c["cc"]):
            notes.append(f"left out, the name is too long for the lamp: {c['name']}, {c['cc']}")
            continue
        key = (name, c["cc"])
        if key in seen:
            notes.append(f"left out, a bigger city of the same name is in: {name}, {c['cc']} ({c['pop']})")
            continue
        seen.add(key)
        counts[why] = counts.get(why, 0) + 1
        names = []
        known = {fold(a) for a in c["alt"]} | {fold(c["ascii"])}
        for n in other.get(key, []):
            used.add(key)
            if fold(n) not in known:
                notes.append(f"city_names.tsv: GeoNames does not know {n} for {name}, {c['cc']} (kept)")
            if fold(n) != fold(name) and n not in names:
                names.append(n)
        rows.append("\t".join([name, c["cc"], number(c["lat"]), number(c["lon"]), c["zone"], ", ".join(names)]))
    for key in sorted(set(other) - used):
        notes.append(f"city_names.tsv: no city {key[0]}, {key[1]} in the list")
    for key in sorted(ALSO - seen):
        notes.append(f"ALSO: GeoNames has no city {key[0]}, {key[1]}")

    with open(TABLE, "w", encoding="utf-8", newline="\n") as fh:
        fh.write("\n".join(rows) + "\n")
    print(f"cities.tsv: {len(rows)} cities, {os.path.getsize(TABLE)} bytes")
    print("  " + ", ".join(f"{n} {why}" for why, n in sorted(counts.items())))
    for n in notes:
        print("  " + n)


if __name__ == "__main__":
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    main(sys.argv[1])
