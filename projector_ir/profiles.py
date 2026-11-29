"""Profiles: one JSON file per projector in profiles/ (SPEC.md, "Profiles").

A profile is a Sequence plus a name, the projector's name, notes and the
Replay tally. This module only reads and writes the files.
"""
from __future__ import annotations

import json
import re
from dataclasses import dataclass
from pathlib import Path

from sequence import Key, Sequence, Step

FOLDER = Path(__file__).parent / "profiles"
NAME_RULE = re.compile(r"^[a-z0-9]+(-[a-z0-9]+)*$")     # yg300-aliexpress


@dataclass
class Profile:
    name: str                 # file name without .json, lower case with hyphens
    projector: str            # as people would say it
    seq: Sequence
    notes: str = ""
    problem: str = ""         # set when the file could not be read

    @property
    def path(self) -> Path:
        return FOLDER / f"{self.name}.json"

    @property
    def kind(self) -> str:
        return "Power only" if not self.seq.inputs else "Power and input"


def name_problem(name: str, taken: list[str], allowed_same: str = "") -> str:
    if not NAME_RULE.match(name):
        return "Use lower case letters, digits and hyphens, for example yg300-aliexpress."
    if name in taken and name != allowed_same:
        return f"A profile called {name} exists already."
    return ""


# ---------- to and from JSON ----------

def _key_to_dict(k: Key) -> dict:
    d: dict = {"protocol": k.protocol}
    if k.protocol == "RAW":
        d.update(khz=k.khz, raw=k.raw)
    else:
        d.update(address=k.address, command=k.command)
    if k.toggle:
        d["toggle"] = True
    return d


def _step_to_dict(s: Step) -> dict:
    d: dict = {"key": s.key.name, "wait_ms": int(round(s.wait_s * 1000))}
    if s.repeats:
        d["repeats"] = s.repeats
    return d


def to_dict(p: Profile) -> dict:
    seq = p.seq
    d: dict = {
        "name": p.name,
        "projector": p.projector,
        "keys": {k.name: _key_to_dict(k) for k in seq.keys()},
        "power": _step_to_dict(seq.power) if seq.power else None,
        "input": [_step_to_dict(s) for s in seq.inputs],
        "power_off": {"presses": seq.off_presses, "gap_ms": int(round(seq.off_gap_s * 1000))},
    }
    if seq.runs:
        d["replay"] = {"runs": seq.runs, "on_hdmi": seq.good_runs, "last_on_hdmi": seq.last_good_on}
    if p.notes:
        d["notes"] = p.notes
    return d


def from_dict(d: dict, name: str) -> Profile:
    keys: dict[str, Key] = {}
    for kname, kd in d.get("keys", {}).items():
        keys[kname] = Key(kname, kd["protocol"], kd.get("address", ""), kd.get("command", ""),
                          [int(v) for v in kd.get("raw", [])], int(kd.get("khz", 38)), bool(kd.get("toggle")))

    def step(sd: dict) -> Step:
        key = keys[sd["key"]]                       # KeyError: a step names a key that is not listed
        repeats = int(sd.get("repeats", 0))
        return Step(key, sd["wait_ms"] / 1000, hold_frames=repeats, held_s=0.1 * repeats if repeats else 0.0)

    seq = Sequence(step(d["power"]) if d.get("power") else None, [step(s) for s in d.get("input", [])])
    off = d.get("power_off") or {}
    seq.off_presses = int(off.get("presses", 1))
    seq.off_gap_s = int(off.get("gap_ms", 1500)) / 1000
    rp = d.get("replay") or {}
    seq.runs, seq.good_runs, seq.last_good_on = int(rp.get("runs", 0)), int(rp.get("on_hdmi", 0)), rp.get("last_on_hdmi", "")
    return Profile(name, d.get("projector", name), seq, d.get("notes", ""))


# ---------- files ----------

def load_all() -> list[Profile]:
    """Every profile in profiles/, sorted by name. A file that cannot be read
    comes back with .problem set, so the screen can say which and why."""
    out = []
    for f in sorted(FOLDER.glob("*.json")):
        try:
            out.append(from_dict(json.loads(f.read_text(encoding="utf-8")), f.stem))
        except (ValueError, KeyError, TypeError) as e:
            out.append(Profile(f.stem, "", Sequence(), problem=f"cannot be read ({type(e).__name__}: {e})"))
    return out


def save(p: Profile, old_name: str = "") -> None:
    FOLDER.mkdir(exist_ok=True)
    p.path.write_text(json.dumps(to_dict(p), indent=2) + "\n", encoding="utf-8")
    if old_name and old_name != p.name:
        (FOLDER / f"{old_name}.json").unlink(missing_ok=True)   # renamed: the old file goes


def known_names(profiles: list[Profile]) -> dict[tuple, str]:
    """code -> key name from every saved profile, so a recording can name keys it knows."""
    out: dict[tuple, str] = {}
    for p in profiles:
        for k in p.seq.keys():
            code = ("RAW", tuple(k.raw)) if k.protocol == "RAW" else (k.protocol, k.address, k.command)
            out.setdefault(code, k.name)
    return out


def known_power_keys(profiles: list[Profile]) -> list[tuple[Key, str]]:
    """(Power key, profile it comes from), one per code."""
    seen, out = set(), []
    for p in profiles:
        if p.seq.power:
            k = p.seq.power.key
            code = (k.protocol, k.address, k.command, tuple(k.raw))
            if code not in seen:
                seen.add(code)
                out.append((k, p.name))
    return out
