"""The block in main/config.h that the tool owns (SPEC.md, "The block in config.h").

Everything between the start and end marker lines is written from a profile;
the rest of config.h is never touched.
"""
from __future__ import annotations

import re
from pathlib import Path

from profiles import Profile
from sequence import Key, Step

REPO = Path(__file__).resolve().parent.parent
MAIN_DIR = REPO / "main"
START = "// >>> projector_ir"
END = "// <<< projector_ir"


class BlockError(Exception):
    pass


def find(text: str) -> tuple[int, int]:
    """(index of the start marker line, index just after the end marker line)."""
    lines = text.splitlines(keepends=True)
    starts = [n for n, l in enumerate(lines) if l.startswith(START)]
    ends = [n for n, l in enumerate(lines) if l.startswith(END)]
    if len(starts) != 1 or len(ends) != 1 or ends[0] < starts[0]:
        raise BlockError(f"main/config.h needs exactly one '{START}' line and one '{END}' line after it "
                         f"(found {len(starts)} and {len(ends)}).")
    a = sum(len(l) for l in lines[:starts[0]])
    b = sum(len(l) for l in lines[:ends[0] + 1])
    return a, b


def current(config_h: Path = MAIN_DIR / "config.h") -> str:
    text = config_h.read_text(encoding="utf-8")
    a, b = find(text)
    return text[a:b]


def _ident(name: str, taken: set) -> str:
    base = "IR_KEY_" + (re.sub(r"[^A-Z0-9]+", "_", name.upper()).strip("_") or "KEY")
    ident, n = base, 2
    while ident in taken:
        ident, n = f"{base}_{n}", n + 1
    taken.add(ident)
    return ident


def _hex(v: str) -> str:
    return f"0x{int(v, 16):02X}" if v else "0"


def render(p: Profile) -> str:
    seq = p.seq
    if not seq.power:
        raise BlockError("The profile has no Power key.")
    keys: list[Key] = seq.keys()
    taken: set = set()
    ident = {id(k): _ident(k.name, taken) for k in keys}
    out = [f'{START}: written by projector_ir/main.py, profile "{p.name}".\n',
           "// Edit with the tool, not by hand: the tool rewrites everything up to the end marker.\n"]

    # raw timings first, the keys point at them
    for k in keys:
        if k.protocol == "RAW":
            name = ident[id(k)].replace("IR_KEY_", "IR_RAW_", 1)
            values = ", ".join(str(v) for v in k.raw)
            wrapped, line = [], ""
            for v in values.split(", "):
                piece = (", " if line else "") + v
                if len(line) + len(piece) > 90:
                    wrapped.append(line + ",")
                    line = v
                else:
                    line += piece
            wrapped.append(line)
            out.append(f"constexpr uint16_t {name}[] = {{\n" + "".join(f"  {w}\n" for w in wrapped) + "};\n")

    w_ident = max(len(ident[id(k)]) for k in keys)
    w_name = max(len(f'"{k.name}",') for k in keys)
    for k in keys:
        q = f'"{k.name}",'.ljust(w_name)
        if k.protocol == "RAW":
            raw = ident[id(k)].replace("IR_KEY_", "IR_RAW_", 1)
            body = f'{q} "RAW", 0, 0, {raw}, {len(k.raw)}'
        else:
            body = f'{q} "{k.protocol}", {_hex(k.address)}, {_hex(k.command)}, nullptr, 0'
        out.append(f"constexpr ProjectorKey {ident[id(k)].ljust(w_ident)} = {{{body}}};\n")
    out.append("\n")

    def row(s: Step) -> str:
        return f"&{ident[id(s.key)]},"

    out.append(f"constexpr ProjectorStep PROJECTOR_POWER = {{{row(seq.power)} {int(round(seq.power.wait_s * 1000))}, {seq.power.repeats}}};\n")
    out.append(f"constexpr uint8_t       PROJECTOR_OFF_PRESSES = {seq.off_presses};   // Power presses to switch off\n")
    out.append(f"constexpr uint32_t      PROJECTOR_OFF_GAP_MS  = {int(round(seq.off_gap_s * 1000))};\n\n")
    out.append(f"constexpr bool          PROJECTOR_SELECT_INPUT = {'true' if seq.inputs else 'false'};\n")
    out.append("constexpr ProjectorStep PROJECTOR_INPUT_SEQUENCE[] = {\n")
    if seq.inputs:
        w_row = max(len(row(s)) for s in seq.inputs)
        for s in seq.inputs:
            out.append(f"  {{{row(s).ljust(w_row)} {int(round(s.wait_s * 1000))}, {s.repeats}}},\n")
    else:
        out.append(f"  {{{row(seq.power)} 0, 0}},  // placeholder: input selection is off, never sent\n")
    out.append("};\n")
    out.append(END + "\n")
    return "".join(out)


def write(config_h: Path, p: Profile) -> tuple[str, str]:
    """Replaces the block in config_h with the profile's. Returns (old block, new block)."""
    text = config_h.read_text(encoding="utf-8")
    a, b = find(text)
    new = render(p)
    config_h.write_text(text[:a] + new + text[b:], encoding="utf-8")
    return text[a:b], new
