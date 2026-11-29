"""The sequence a projector needs after power-on: one Power key, then the
input keys that pick HDMI (none for a projector that finds HDMI by itself).

Pure logic, no screens. Made from a Recording, changed on the Edit screen,
saved as a profile later (build step 6). Waits work like in main/config.h:
Power's wait counts from power-on, the first input key's from Power, every
other from the key before.
"""
from __future__ import annotations

from dataclasses import dataclass, field

from recording import Recording

RAW_LIMIT = 200          # the learning program sends at most this many raw values
SHORT_WAIT_S = 1.0       # menus often miss keys that come faster
LONG_WAIT_S = 15.0       # usually a person looking, not the projector needing it
MIN_WAIT_S = 0.1
OFF_GAP_S = 1.5         # between the two off presses, for projectors that ask to confirm


@dataclass(eq=False)
class Key:
    """A remote key. Steps with the same code share one Key, so a rename
    renames it everywhere."""
    name: str
    protocol: str
    address: str = ""
    command: str = ""
    raw: list[int] = field(default_factory=list)
    khz: int = 38
    toggle: bool = False         # one code for on and off (Power on our YG300s)

    @property
    def code_text(self) -> str:
        if self.protocol == "RAW":
            return f"RAW, {len(self.raw)} values"
        return f"{self.protocol} {self.address} {self.command}"

    @property
    def sendable(self) -> bool:
        return self.protocol != "RAW" or len(self.raw) <= RAW_LIMIT

    def send_message(self, repeats: int = 0) -> dict:
        """The command for the learning program."""
        if self.protocol == "RAW":
            return {"c": "send_raw", "khz": self.khz, "raw": self.raw}
        return {"c": "send", "protocol": self.protocol, "address": self.address,
                "command": self.command, "repeats": repeats}


@dataclass(eq=False)
class Step:
    key: Key
    wait_s: float
    hold_frames: int = 0         # repeat frames recorded while the key was held
    held_s: float = 0.0          # how long it was held, 0 for a normal press
    keep_hold: bool = True       # send the repeats too

    @property
    def repeats(self) -> int:
        return self.hold_frames if (self.held_s and self.keep_hold) else 0


class Sequence:
    def __init__(self, power: Step | None = None, inputs: list[Step] | None = None):
        self.power = power
        self.inputs = inputs or []
        self.assumed_power = False   # True while Power is only the first recorded key
        self.runs = 0                # Replay runs since the last change
        self.good_runs = 0           # of those, how many landed on HDMI
        self.last_good_on = ""       # date of the last run that landed on HDMI
        self.off_presses = 1         # Power presses to switch off: 2 when the projector asks to confirm
        self.off_gap_s = OFF_GAP_S   # between those presses

    def changed(self) -> None:
        """Anything that changes what gets sent starts the Replay tally again."""
        self.runs = 0
        self.good_runs = 0
        self.last_good_on = ""

    def record_run(self, on_hdmi: bool, today: str) -> None:
        self.runs += 1
        if on_hdmi:
            self.good_runs += 1
            self.last_good_on = today

    @property
    def off_text(self) -> str:
        if not self.power:
            return ""
        name = self.power.key.name
        if self.off_presses == 1:
            return f"{name} once"
        return f"{name} twice, {self.off_gap_s:.1f} s apart (the projector asks to confirm)"

    @property
    def tally(self) -> str:
        return f"worked in {self.good_runs} of {self.runs} Replay run{'s' if self.runs != 1 else ''}"

    # ---------- from a recording ----------

    @classmethod
    def from_recording(cls, rec: Recording) -> "Sequence":
        keys: dict[tuple, Key] = {}
        steps: list[tuple[float, Step]] = []
        for row in rec.rows:
            key = keys.get(row.code)
            if key is None:
                key = Key(row.name, row.protocol, row.address, row.command, list(row.raw), row.khz)
                keys[row.code] = key
            steps.append((row.t, Step(key, 0.0, row.repeat_frames, row.held_s)))
        seq = cls()
        seq._set_from_times(steps)
        if seq.power:
            # The screen told the person: Power first. Mark it as a toggle,
            # and name it (and say so) when no saved profile knew the code.
            seq.power.key.toggle = True
            if seq.power.key.name.startswith("key "):
                seq.power.key.name = "Power"
                seq.assumed_power = True
        return seq

    def _set_from_times(self, timed: list[tuple[float, Step]]) -> None:
        """timed: (seconds since power-on, step), in order. First one is Power."""
        self.power, self.inputs = None, []
        prev = 0.0
        for n, (t, step) in enumerate(timed):
            step.wait_s = round(max(MIN_WAIT_S if n else 0.0, t - prev), 1)
            prev = t
            if n == 0:
                self.power = step
            else:
                self.inputs.append(step)

    # ---------- reading ----------

    def steps(self) -> list[Step]:
        return ([self.power] if self.power else []) + self.inputs

    def at_times(self) -> list[float]:
        """Seconds since power-on for every step, in order."""
        out, t = [], 0.0
        for s in self.steps():
            t += s.wait_s
            out.append(round(t, 1))
        return out

    def keys(self) -> list[Key]:
        seen: list[Key] = []
        for s in self.steps():
            if s.key not in seen:
                seen.append(s.key)
        return seen

    def warnings(self, step: Step) -> list[tuple[str, str]]:
        """(colour, text) for one step."""
        out = []
        first = step is self.power
        if not step.key.sendable:
            out.append(("red", "cannot be sent"))
        if not first and step.wait_s < SHORT_WAIT_S:
            out.append(("yellow", "short wait"))
        if step.wait_s > LONG_WAIT_S:
            out.append(("yellow", "long wait, needed?"))
        return out

    # ---------- changing ----------

    def change_wait(self, step: Step, delta: float) -> None:
        low = 0.0 if step is self.power else MIN_WAIT_S
        step.wait_s = round(max(low, step.wait_s + delta), 1)
        self.changed()

    def delete(self, step: Step) -> None:
        """Removes a step; every other step keeps its time since power-on."""
        timed = [(t, s) for t, s in zip(self.at_times(), self.steps()) if s is not step]
        self.changed()
        if self.power is not None and self.power is not step:
            self._set_from_times(timed)
            return
        # no Power any more: everything left is input, timed from power-on
        self.power, self.inputs, prev = None, [], 0.0
        for t, s in timed:
            s.wait_s = round(max(MIN_WAIT_S, t - prev), 1)
            prev = t
            self.inputs.append(s)

    def make_power(self, step: Step) -> None:
        """The selected step becomes Power; the steps before it are dropped."""
        timed = list(zip(self.at_times(), self.steps()))
        idx = next(n for n, (_, s) in enumerate(timed) if s is step)
        self._set_from_times(timed[idx:])
        self.changed()
        step.key.toggle = True
        if step.key.name.startswith("key "):
            step.key.name = "Power"
        self.assumed_power = False

    def rename(self, key: Key, name: str) -> str | None:
        """Returns a problem, or None when renamed."""
        name = name.strip()
        if not name:
            return "A name cannot be empty."
        if any(k is not key and k.name.lower() == name.lower() for k in self.keys()):
            return f"Another key is already called {name}."
        key.name = name
        if key is (self.power.key if self.power else None):
            self.assumed_power = False
        return None
