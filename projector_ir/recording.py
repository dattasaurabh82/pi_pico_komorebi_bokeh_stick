"""A recording: what the person did with the remote after power-on.

Pure logic, no serial and no screens, so it can be fed from a log as well.
Rules (SPEC.md, "Record"):
  - repeat frames never become rows; from 3 of them a key counts as held
  - raw frames shorter than 8 values are noise: counted, never rows
  - the same code always gets the same name, new codes "key 1", "key 2"
"""
from __future__ import annotations

from dataclasses import dataclass, field

HELD_FROM_REPEATS = 3        # a normal press already sends one repeat frame
NOISE_BELOW_VALUES = 8       # raw frames shorter than this are noise


@dataclass
class Row:
    t: float                 # seconds since power-on (the space key)
    name: str
    protocol: str            # "NEC", ... or "RAW"
    address: str = ""        # hex string, "" for RAW
    command: str = ""        # hex string, "" for RAW
    raw: list[int] = field(default_factory=list)
    khz: int = 38
    repeat_frames: int = 0
    last_frame_t: float = 0.0

    @property
    def code(self) -> tuple:
        return (self.protocol, self.address, self.command) if self.protocol != "RAW" else ("RAW", tuple(self.raw))

    @property
    def held_s(self) -> float:
        """How long the key was held, 0 for a normal press."""
        return self.last_frame_t - self.t if self.repeat_frames >= HELD_FROM_REPEATS else 0.0

    @property
    def code_text(self) -> str:
        if self.protocol == "RAW":
            return f"RAW, {len(self.raw)} values"
        return f"{self.protocol} {self.address} {self.command}"


class Recording:
    def __init__(self, known_names: dict[tuple, str] | None = None):
        self.rows: list[Row] = []
        self.noise = 0
        self.names: dict[tuple, str] = dict(known_names or {})
        # carry on counting after names already given ("key 3" -> next is "key 4")
        self._new_names = max([int(n[4:]) for n in self.names.values()
                               if n.startswith("key ") and n[4:].isdigit()] or [0])

    def _name_for(self, code: tuple) -> str:
        if code not in self.names:
            self._new_names += 1
            self.names[code] = f"key {self._new_names}"
        return self.names[code]

    def feed(self, msg: dict, t: float) -> Row | None:
        """One message from the learning program. Returns the row it made or changed."""
        if msg.get("t") != "rx":
            return None
        protocol = msg.get("protocol", "")
        if protocol == "RAW":
            raw = [int(v) for v in msg.get("raw", [])]
            if len(raw) < NOISE_BELOW_VALUES:
                self.noise += 1
                return None
            row = Row(t, "", "RAW", raw=raw, khz=int(msg.get("khz", 38)), last_frame_t=t)
            row.name = self._name_for(row.code)
            self.rows.append(row)
            return row
        address, command = msg.get("address", ""), msg.get("command", "")
        if msg.get("repeat"):
            last = self.rows[-1] if self.rows else None
            if last and last.protocol == protocol and last.address == address and last.command == command:
                last.repeat_frames += 1
                last.last_frame_t = t
                return last
            return None                  # a repeat of nothing we saw: ignore
        row = Row(t, "", protocol, address, command, last_frame_t=t)
        row.name = self._name_for(row.code)
        self.rows.append(row)
        return row
