"""Dependency checks: can this computer build for the Pico and talk to it?

Pure logic, no screens. The Checks screen and `--check` both use run_all().

Layers (see SPEC.md, "Checks"):
  1. arduino-cli, the Pico board support and two libraries: checked, and
     installed by the tool after a yes.
  2. Pico, port, serial permission: checked and explained, never fixed.
  Package managers, uv and anything needing sudo are never installed.
"""
from __future__ import annotations

import json
import os
import platform
import shutil
import subprocess
from concurrent.futures import ThreadPoolExecutor
from dataclasses import dataclass, field
from pathlib import Path
from typing import Callable

import link

BOARD_URL = "https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json"
CLI_INSTALL_PAGE = "https://arduino.github.io/arduino-cli/latest/installation/"
CLI_SCRIPT = "https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh"
LINUX_BINDIR = Path.home() / ".local" / "bin"
CORE_ID = "rp2040:rp2040"
LIB_PICODVI = "PicoDVI - Adafruit Fork"
LIB_IRREMOTE = "IRremote"
LEARNING_VERSION = 2        # oldest learning program this tool accepts as current (2: HDMI test picture)

# What we built and tested with. Shown only when the installed version differs.
TESTED = {"cli": "1.6.0", "core": "6.4.0", LIB_PICODVI: "1.3.2", LIB_IRREMOTE: "4.7.1"}

SYSTEM = platform.system()        # "Darwin", "Linux", "Windows"


@dataclass
class Check:
    id: str
    group: str                    # "Arduino" or "Pico"
    name: str                     # readable, shown on screen
    needed: bool                  # False: info only, never blocks
    state: str = "checking"       # checking, ok, look, bad, none
    found: str = "checking"
    note: str = ""
    detail: list[str] = field(default_factory=list)   # explanation for the selected line
    install: list[list[str]] = field(default_factory=list)  # commands, run in order after a yes
    visible: bool = True

    @property
    def blocking(self) -> bool:
        return self.needed and self.state in ("bad", "checking")


def new_checks() -> list[Check]:
    return [
        Check("cli", "Arduino", "Arduino command line (arduino-cli)", True),
        Check("core", "Arduino", "Pico board support (rp2040)", True),
        Check("picodvi", "Arduino", "PicoDVI library", True),
        Check("irremote", "Arduino", "IR library (IRremote)", True),
        Check("route", "Arduino", "Install route for arduino-cli", False, visible=False),
        Check("pico", "Pico", "Pico connected", True),
        Check("port", "Pico", "Port free", True),
        Check("permission", "Pico", "Serial permission", True, visible=(SYSTEM == "Linux")),
        Check("program", "Pico", "Program on the Pico", False),
    ]


# ---------- helpers ----------

def _run(cmd: list[str], timeout: float = 60) -> tuple[int, str]:
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout)
        return p.returncode, p.stdout
    except (OSError, subprocess.TimeoutExpired) as e:
        return -1, str(e)


def find_cli() -> tuple[str | None, bool]:
    """(path to arduino-cli, on PATH?). Also looks where our Linux install puts it."""
    on_path = shutil.which("arduino-cli")
    if on_path:
        return on_path, True
    candidate = LINUX_BINDIR / "arduino-cli"
    if candidate.exists():
        return str(candidate), False
    return None, False


def _tested_note(key: str, version: str) -> str:
    t = TESTED.get(key)
    return f"tested with {t}" if t and version and version != t else ""


def _set(c: Check, state: str, found: str, note: str = "", detail=None, install=None):
    c.state, c.found, c.note = state, found, note
    c.detail = detail or []
    c.install = install or []


# ---------- Arduino group ----------

def _cli_install_route() -> tuple[str, list[list[str]], list[str]]:
    """(what the route is, commands to run, explanation lines)."""
    if SYSTEM == "Darwin":
        if shutil.which("brew"):
            _, out = _run(["brew", "--version"], 20)
            ver = out.splitlines()[0].replace("Homebrew ", "") if out else ""
            return (f"brew {ver}".strip(), [["brew", "install", "arduino-cli"]],
                    ["Install with brew:"])
        return ("none found", [], ["No brew on this Mac. Install arduino-cli by hand:", CLI_INSTALL_PAGE,
                                   "Then check again."])
    if SYSTEM == "Linux":
        if shutil.which("curl"):
            return ("Arduino's install script", [["sh", "-c", f"curl -fsSL {CLI_SCRIPT} | BINDIR={LINUX_BINDIR} sh"]],
                    [f"Install with Arduino's install script, into {LINUX_BINDIR}:"])
        return ("curl missing", [], ["The install script needs curl. Install arduino-cli by hand:", CLI_INSTALL_PAGE,
                                     "Then check again."])
    # Windows: only Arduino's own installer
    return ("Arduino's installer (.msi)", [], ["Download the Windows 64 bit .msi from Arduino's install page:",
                                              CLI_INSTALL_PAGE,
                                              "Install it, open a new terminal, start the tool again."])


def check_cli(by_id: dict[str, Check]) -> str | None:
    c, route = by_id["cli"], by_id["route"]
    path, on_path = find_cli()
    if not path:
        what, cmds, lines = _cli_install_route()
        route.visible = True
        _set(route, "none", what, "info")
        _set(c, "bad", "not found", detail=lines, install=cmds)
        return None
    code, out = _run([path, "version", "--format", "json"], 20)
    try:
        version = json.loads(out)["VersionString"]
    except (ValueError, KeyError):
        version = "unknown version"
    route.visible = False
    if not on_path:
        _set(c, "look", version, "not on PATH",
             detail=[f"Found in {LINUX_BINDIR}, which is not on PATH.",
                     "The tool uses it from there. For your own terminal, add that folder to PATH."])
    else:
        _set(c, "ok", version, _tested_note("cli", version))
    return path


def check_core(cli: str | None, c: Check):
    if not cli:
        _set(c, "none", "needs arduino-cli first")
        return
    code, out = _run([cli, "core", "list", "--format", "json"])
    version = ""
    try:
        for p in json.loads(out).get("platforms", []):
            if p.get("id") == CORE_ID:
                version = p.get("installed_version", "")
    except ValueError:
        pass
    if version:
        _set(c, "ok", version, _tested_note("core", version))
    else:
        _set(c, "bad", "not installed",
             detail=["Install the Pico board support (Earle Philhower's core):"],
             install=[[cli, "core", "update-index", "--additional-urls", BOARD_URL],
                      [cli, "core", "install", CORE_ID, "--additional-urls", BOARD_URL]])


def check_libs(cli: str | None, by_id: dict[str, Check]):
    pairs = ((by_id["picodvi"], LIB_PICODVI), (by_id["irremote"], LIB_IRREMOTE))
    if not cli:
        for c, _ in pairs:
            _set(c, "none", "needs arduino-cli first")
        return
    code, out = _run([cli, "lib", "list", "--format", "json"])
    installed = {}
    try:
        for entry in json.loads(out).get("installed_libraries", []):
            lib = entry.get("library", {})
            installed[lib.get("name")] = lib.get("version", "")
    except ValueError:
        pass
    for c, name in pairs:
        if name in installed:
            v = installed[name]
            _set(c, "ok", v, _tested_note(name, v))
        else:
            _set(c, "bad", "not installed",
                 detail=[f"Install the library \"{name}\" (and what it needs):"],
                 install=[[cli, "lib", "update-index"], [cli, "lib", "install", name]])


# ---------- Pico group ----------

def check_pico(by_id: dict[str, Check], port_override: str | None):
    pico, port, perm, prog = by_id["pico"], by_id["port"], by_id["permission"], by_id["program"]
    device = None
    if port_override:
        if link.port_exists(port_override):
            device = port_override
            _set(pico, "ok", "yes", Path(port_override).name)
        else:
            _set(pico, "bad", "not found", Path(port_override).name,
                 detail=[f"No serial port {port_override}.", "Check the name, or leave --port out to find the Pico by itself."])
    else:
        picos = link.find_picos()
        if picos:
            device = picos[0].device
            note = Path(device).name if len(picos) == 1 else f"{Path(device).name}, {len(picos)} Picos found"
            detail = [] if len(picos) == 1 else ["More than one Pico is connected. The tool uses the first.",
                                                  "Pick another with --port <serial port>."]
            _set(pico, "ok", f"yes, {picos[0].product}", note, detail=detail)
        else:
            _set(pico, "bad", "not found",
                 detail=["No Pico on USB.", "Plug it in with a data cable (some cables only charge), then check again."])
    for c in (port, perm, prog):
        if not device:
            _set(c, "none", "needs the Pico first")
    if not device:
        return

    if SYSTEM == "Linux":
        import grp                          # Unix only, so not at the top
        try:
            gid = os.stat(device).st_gid
            group = grp.getgrgid(gid).gr_name
            if gid in os.getgroups() or os.access(device, os.R_OK | os.W_OK):
                _set(perm, "ok", "yes")
            else:
                _set(perm, "bad", f"not in group {group}",
                     detail=[f"Your user may not open the port. Add it to the {group} group:",
                             f"  sudo usermod -aG {group} $USER",
                             "Then log out and in again, and check again. The tool never runs sudo."])
        except (OSError, KeyError) as e:
            _set(perm, "look", "could not tell", str(e))

    pr = link.probe(device)
    if not pr.opened:
        if pr.error == "busy":
            _set(port, "bad", "in use by another program",
                 detail=["Another program holds the Pico's port, often the Arduino IDE serial monitor.",
                         "Close it, then check again."])
        elif pr.error == "permission":
            _set(port, "bad", "no permission", detail=["See Serial permission."])
        else:
            _set(port, "bad", "could not open", detail=[pr.error])
        _set(prog, "none", "not checked, port not free")
        return
    _set(port, "ok", "yes")
    if pr.program and pr.version < LEARNING_VERSION:
        _set(prog, "look", f"learning program, version {pr.version}", "older version",
             detail=[f"Version {LEARNING_VERSION} shows the test picture \"HDMI OK\" on the projector.",
                     "Flash it again: press 'l' on Profiles, or upload projector_ir/ir_learning with the Arduino IDE."])
    elif pr.program:
        _set(prog, "ok", f"learning program, version {pr.version}")
    else:
        _set(prog, "none", "not the learning program", "no answer in 2 s",
             detail=["Record and Replay need the learning program. They will offer to flash it."])


# ---------- all together ----------

def run_all(checks: list[Check], port_override: str | None = None,
            changed: Callable[[], None] = lambda: None) -> list[Check]:
    """Runs every check, the Arduino and Pico groups side by side.
    changed() is called after each group step, from a worker thread."""
    by_id = {c.id: c for c in checks}
    for c in checks:
        _set(c, "checking", "checking")
    changed()

    def arduino():
        cli = check_cli(by_id); changed()
        with ThreadPoolExecutor(2) as ex:
            f1 = ex.submit(check_core, cli, by_id["core"])
            f2 = ex.submit(check_libs, cli, by_id)
            f1.result(); changed()
            f2.result(); changed()

    def pico():
        check_pico(by_id, port_override); changed()

    with ThreadPoolExecutor(2) as ex:
        a = ex.submit(arduino)
        b = ex.submit(pico)
        a.result(); b.result()
    return checks


def blocking(checks: list[Check]) -> list[Check]:
    return [c for c in checks if c.visible and c.blocking]
