# Reads the /state answers test_portal wrote and parses each one with the json
# module, as a browser would. Called by run.sh.
# A line of the file: a name in hex (may be empty), a tab, the JSON.
import json
import sys

KEYS = {"wifi", "start", "off", "weekends", "zone", "place"}
WIFI_KEYS = {"saved", "saved_found", "failed", "networks"}

checks = 0
fails = 0


def check(ok, what):
    global checks, fails
    checks += 1
    if not ok:
        fails += 1
        print("  FAIL check_state.py:", what)


with open(sys.argv[1], "rb") as f:
    lines = f.read().split(b"\n")

answers = 0
for line in lines:
    if not line:
        continue
    answers += 1
    hexname, raw = line.split(b"\t", 1)
    name = bytes.fromhex(hexname.decode("ascii"))
    try:
        text = raw.decode("utf-8")          # strict: a byte that is not UTF-8 fails here
        s = json.loads(text)
    except ValueError as e:
        check(False, "name %r: the answer does not parse: %s" % (name, e))
        continue
    check(set(s) == KEYS and set(s["wifi"]) == WIFI_KEYS, "name %r: other keys than the spec has" % name)
    check(type(s["wifi"]["saved_found"]) is bool and type(s["weekends"]) is bool, "name %r: a flag is not true or false" % name)
    check(all(set(n) == {"ssid", "rssi", "open"} and type(n["ssid"]) is str and type(n["rssi"]) is int and type(n["open"]) is bool
              for n in s["wifi"]["networks"]), "name %r: a network has a wrong shape" % name)
    check(len(s["start"]) == 5 and len(s["off"]) == 5, "name %r: the times" % name)
    place = s["place"]
    check(place is None or (set(place) == {"name", "cc", "lat", "lon"} and type(place["lat"]) is float
                            and type(place["lon"]) is float), "name %r: the place has a wrong shape" % name)
    check("pass" not in text, "name %r: the word pass is in the answer" % name)
    if not hexname:
        continue
    try:
        want = name.decode("utf-8")
    except ValueError:
        want = None
    names = [n["ssid"] for n in s["wifi"]["networks"]]
    if want is None:                        # not UTF-8: shown with the replacement character, and not offered
        check("\ufffd" in s["wifi"]["saved"] and "\ufffd" in s["wifi"]["failed"], "name %r: no replacement character" % name)
        check(names == ["plain"] and s["wifi"]["saved_found"] is False, "name %r: offered as a network" % name)
    else:
        check(s["wifi"]["saved"] == want and s["wifi"]["failed"] == want, "name %r came back as %r" % (name, s["wifi"]["saved"]))
        check(names == [want, "plain"] and s["wifi"]["saved_found"] is True, "name %r: the networks are %r" % (name, names))
        if len(name) <= 31:
            check(place["name"] == want, "name %r: the place came back as %r" % (name, place["name"]))
        check(abs(place["lat"] - 39.9042) < 1e-4 and abs(place["lon"] + 116.4074) < 1e-4, "name %r: the coordinates" % name)
        check(s["start"] == "16:00" and s["off"] == "21:05" and s["zone"] == "Europe/Berlin", "name %r: times or zone" % name)

check(answers >= 20, "only %d answers in the file" % answers)
print("python3 json: %d answers read back, %d checks, %d failed" % (answers, checks, fails))
sys.exit(1 if fails else 0)
