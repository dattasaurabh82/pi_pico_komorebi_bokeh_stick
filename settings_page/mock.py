#!/usr/bin/env python3
"""mock.py: a pretend lamp, to look at the settings page without one.

    python3 mock.py                       http://127.0.0.1:8377/
    python3 mock.py --scenario first      as on a first setup

It serves the page as build.py puts it together (fresh at every start) and
answers like the lamp: /state, /save, /scan, /alive, /close. Every /save is
checked with the lamp's limits (checks.py) and printed.

  --host, --port        where it listens (127.0.0.1, 8377)
  --scenario NAME       what the lamp has: found (saved WiFi in the list),
                        notfound (saved WiFi not in the list), first (nothing
                        saved), failed (a new WiFi could not be joined),
                        many (a long list with odd names), set (zone and city saved)
  --scan-seconds N      after "Scan again" the lamp is gone for N seconds (6)
  --refuse FIELD        /save answers that this field is wrong
  --dead                the lamp never answers /state

Opening /?s=NAME in the browser switches the scenario too.
"""
import argparse
import json
import sys
import threading
import time
import urllib.parse
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

import build
import checks

NEARBY = [("Home WiFi", -48, False), ("Fritz!Box 7590 QR", -61, False), ("Café Lumière", -66, False),
          ("Vodafone Hotspot", -70, True), ("EasyBox-4421", -79, False), ("Gäste", -83, False)]
ODD = [('He said "hi"', -52, False), ("<script>alert(1)</script>", -55, False), ("Zoë's phone \U0001F343", -58, False),
       ("a" * 32, -60, False), ("back\\slash & amp", -63, True), ("Büro_2.4GHz", -64, False), ("日本語のネット", -67, False)]
MANY = NEARBY + ODD + [(f"Neighbor {i}", -70 - i, i % 4 == 0) for i in range(1, 12)]


def scenario(name):
    base = {"saved": "Home WiFi", "failed": "", "nets": NEARBY, "start": "16:00", "off": "21:00",
            "weekends": True, "zone": "", "place": None}
    if name == "notfound":
        base.update(saved="Old Router", nets=NEARBY[1:])
    elif name == "first":
        base.update(saved="", nets=NEARBY)
    elif name == "failed":
        base.update(failed="Café Lumière")
    elif name == "many":
        base.update(nets=MANY)
    elif name == "set":
        base.update(zone="Asia/Kolkata", start="18:30", off="01:00", weekends=False,
                    place={"name": "Beijing", "cc": "CN", "lat": 39.908, "lon": 116.397})
    elif name != "found":
        raise SystemExit(f"mock.py: no scenario {name!r}")
    return base


class Lamp:
    def __init__(self, args):
        self.args = args
        self.lock = threading.Lock()
        self.page = build.packed(build.page())
        self.s = scenario(args.scenario)
        self.gone_until = 0.0

    def state(self):
        s = self.s
        names = [n for n, _, _ in s["nets"]]
        return {"wifi": {"saved": s["saved"], "saved_found": s["saved"] in names, "failed": s["failed"],
                         "networks": [{"ssid": n, "rssi": r, "open": o} for n, r, o in s["nets"]]},
                "start": s["start"], "off": s["off"], "weekends": s["weekends"], "zone": s["zone"], "place": s["place"]}

    def save(self, f):
        """The name of the first wrong field, or None. Takes the values when all are good."""
        def one(key):
            return f[key][0] if key in f and len(f[key]) == 1 else None
        if self.args.refuse:
            return self.args.refuse
        s, new = self.s, {}
        wifi = one("wifi")
        if wifi == "set":
            ssid, pw, keep = one("ssid"), one("pass") or "", one("keep_pass") == "1"
            if ssid is None or not checks.valid_ssid(ssid):
                return "ssid"
            if keep and ssid != s["saved"]:
                return "keep_pass"
            if not keep and not checks.valid_pass(pw):
                return "pass"
            if not keep:
                new["saved"] = ssid
        elif wifi != "keep":
            return "wifi"
        for key in ("start", "off"):
            if one(key) is None or not checks.valid_time(one(key)):
                return key
            new[key] = one(key)
        if one("weekends") not in ("0", "1"):
            return "weekends"
        new["weekends"] = one("weekends") == "1"
        if one("zone") is None or not checks.valid_zone(one("zone")):
            return "zone"
        if one("rule") is None or not checks.valid_rule(one("rule")):
            return "rule"
        new["zone"] = one("zone")
        place = one("place")
        if place == "set":
            if one("name") is None or not checks.valid_place_name(one("name")):
                return "name"
            if one("cc") is None or not checks.valid_cc(one("cc")):
                return "cc"
            if one("lat") is None or not checks.valid_coord(one("lat"), 90):
                return "lat"
            if one("lon") is None or not checks.valid_coord(one("lon"), 180):
                return "lon"
            new["place"] = {"name": one("name"), "cc": one("cc").upper(), "lat": float(one("lat")), "lon": float(one("lon"))}
        elif place == "auto":
            new["place"] = None
        elif place != "keep":
            return "place"
        if checks.valid_now(one("now")):       # the device's clock: a wrong one is left out, the save passes
            print("  clock from the device that saved:", time.strftime("%Y-%m-%d %H:%M:%S UTC", time.gmtime(int(one("now")))))
        s.update(new)
        s["failed"] = ""
        return None


def handler(lamp):
    class H(BaseHTTPRequestHandler):
        protocol_version = "HTTP/1.1"

        def log_message(self, fmt, *a):
            pass

        def send(self, code, kind, body, extra=()):
            self.send_response(code)
            self.send_header("Content-Type", kind)
            self.send_header("Content-Length", str(len(body)))
            self.send_header("Cache-Control", "no-store")
            self.send_header("Connection", "close")
            for k, v in extra:
                self.send_header(k, v)
            self.end_headers()
            self.wfile.write(body)
            self.close_connection = True

        def json(self, code, obj):
            self.send(code, "application/json", json.dumps(obj, ensure_ascii=False).encode("utf-8"))

        def gone(self):
            if time.time() < lamp.gone_until:
                self.close_connection = True      # no answer: the hotspot is down for the scan
                return True
            return False

        def do_GET(self):
            if self.gone():
                return
            url = urllib.parse.urlsplit(self.path)
            if url.path == "/":
                pick = urllib.parse.parse_qs(url.query).get("s")
                if pick:
                    with lamp.lock:
                        lamp.s = scenario(pick[0])
                    print(f"scenario: {pick[0]}", flush=True)
                self.send(200, "text/html; charset=utf-8", lamp.page, [("Content-Encoding", "gzip")])
            elif url.path == "/state":
                if lamp.args.dead:
                    time.sleep(60)
                    return
                with lamp.lock:
                    self.json(200, lamp.state())
            else:
                self.send(302, "text/plain", b"", [("Location", f"http://{self.headers.get('Host', 'localhost')}/")])

        def do_POST(self):
            if self.gone():
                return
            n = int(self.headers.get("Content-Length") or 0)
            body = self.rfile.read(n).decode("utf-8", "replace") if 0 < n <= 4096 else ""
            path = urllib.parse.urlsplit(self.path).path
            if path == "/save":
                fields = urllib.parse.parse_qs(body, keep_blank_values=True)
                with lamp.lock:
                    wrong = lamp.save(fields)
                shown = {k: ("(" + str(len(v[0])) + " characters)" if k == "pass" and v[0] else v[0]) for k, v in fields.items()}
                print("save:", json.dumps(shown, ensure_ascii=False), "->", "ok" if not wrong else f"wrong: {wrong}", flush=True)
                self.json(400, {"ok": False, "field": wrong}) if wrong else self.json(200, {"ok": True})
            elif path == "/scan":
                self.json(200, {"ok": True})
                lamp.gone_until = time.time() + lamp.args.scan_seconds
                print(f"scan: gone for {lamp.args.scan_seconds} s", flush=True)
            elif path == "/alive":
                self.json(200, {"ok": True})
            elif path == "/close":
                print("close", flush=True)
                self.json(200, {"ok": True})
            else:
                self.send(302, "text/plain", b"", [("Location", f"http://{self.headers.get('Host', 'localhost')}/")])
    return H


def main():
    p = argparse.ArgumentParser(description="A pretend lamp for the settings page.")
    p.add_argument("--host", default="127.0.0.1")
    p.add_argument("--port", type=int, default=8377)
    p.add_argument("--scenario", default="found")
    p.add_argument("--scan-seconds", type=float, default=6)
    p.add_argument("--refuse", default="")
    p.add_argument("--dead", action="store_true")
    args = p.parse_args()
    lamp = Lamp(args)
    server = ThreadingHTTPServer((args.host, args.port), handler(lamp))
    print(f"pretend lamp at http://{args.host}:{args.port}/ ({args.scenario}, page {len(lamp.page)} bytes gzipped)", flush=True)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass


if __name__ == "__main__":
    sys.exit(main())
