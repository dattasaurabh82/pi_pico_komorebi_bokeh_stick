"""Building and flashing (SPEC.md, "Building and flashing").

Builds main/ with a profile written into a temporary copy (the repo's
config.h stays as it is), or the learning program, with arduino-cli. Flashes
a .uf2 the BOOTSEL way: 1200 baud touch, wait for the RP2350 drive, copy.
"""
from __future__ import annotations

import os
import platform
import shutil
import subprocess
import tempfile
import time
from pathlib import Path
from typing import Callable

import serial

import checks
import config_block
import link
from profiles import Profile

HERE = Path(__file__).resolve().parent
BUILDS = HERE / "builds"
LEARNING_DIR = HERE / "ir_learning"
FQBN = "rp2040:rp2040:rpipico2w"
DRIVE_WAIT_S = 20


class BuildError(Exception):
    pass


def _env() -> dict:
    env = dict(os.environ)
    if platform.system() == "Darwin":
        env["TMPDIR"] = "/tmp"           # arduino-cli's ctags step trips over macOS's long TMPDIR
    return env


def _compile(sketch_dir: Path, out_line: Callable[[str], None]) -> Path:
    cli, _ = checks.find_cli()
    if not cli:
        raise BuildError("arduino-cli not found. See the Checks screen.")
    cmd = [cli, "compile", "--fqbn", FQBN, "--export-binaries", str(sketch_dir)]
    out_line("$ " + " ".join(cmd))
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, bufsize=1, env=_env())
    for line in p.stdout:
        out_line(line.rstrip("\n"))
    if p.wait() != 0:
        raise BuildError(f"The build failed (arduino-cli ended with code {p.returncode}). The output above says why.")
    uf2s = sorted((sketch_dir / "build").rglob("*.uf2"))
    if not uf2s:
        raise BuildError("The build ended without a .uf2 file.")
    return uf2s[0]


def build_komorebi(profile: Profile, out_line: Callable[[str], None]) -> Path:
    """main/ with the profile's block, built in a temporary copy. Returns builds/komorebi_<profile>.uf2."""
    with tempfile.TemporaryDirectory(prefix="projector_ir_") as tmp:
        copy = Path(tmp) / "main"            # the sketch folder must keep the name of main.ino
        shutil.copytree(config_block.MAIN_DIR, copy, ignore=shutil.ignore_patterns("build"))
        old, new = config_block.write(copy / "config.h", profile)
        out_line(f"Wrote profile {profile.name} into a copy of main/config.h.")
        uf2 = _compile(copy, out_line)
        BUILDS.mkdir(exist_ok=True)
        dest = BUILDS / f"komorebi_{profile.name}.uf2"
        shutil.copy2(uf2, dest)
    return dest


def build_learning(out_line: Callable[[str], None]) -> Path:
    """The learning program, built in a temporary copy. Returns builds/learning_program.uf2."""
    with tempfile.TemporaryDirectory(prefix="projector_ir_") as tmp:
        copy = Path(tmp) / LEARNING_DIR.name
        shutil.copytree(LEARNING_DIR, copy, ignore=shutil.ignore_patterns("build"))
        uf2 = _compile(copy, out_line)
        BUILDS.mkdir(exist_ok=True)
        dest = BUILDS / "learning_program.uf2"
        shutil.copy2(uf2, dest)
    return dest


# ---------- flashing ----------

def _drive_roots() -> list[Path]:
    system = platform.system()
    if system == "Darwin":
        return [p for p in Path("/Volumes").glob("*")]
    if system == "Windows":
        return [Path(f"{c}:\\") for c in "DEFGHIJKLMNOPQRSTUVWXYZ"]
    user = os.environ.get("USER", "")
    return [*Path(f"/media/{user}").glob("*"), *Path(f"/run/media/{user}").glob("*"), *Path("/media").glob("*")]


def find_drive() -> Path | None:
    """The Pico's BOOTSEL drive: its INFO_UF2.TXT mentions RP2350."""
    for root in _drive_roots():
        info = root / "INFO_UF2.TXT"
        try:
            if info.is_file() and "RP2350" in info.read_text(errors="replace"):
                return root
        except OSError:
            continue
    return None


def flash(uf2: Path, port: str | None, out_line: Callable[[str], None]) -> None:
    """Puts the Pico into BOOTSEL (1200 baud touch) and copies the .uf2 onto its drive."""
    link.close_all()
    drive = find_drive()
    if not drive:
        if not port:
            picos = link.find_picos()
            port = picos[0].device if picos else None
        if port:
            out_line(f"Asking the Pico on {Path(port).name} to restart into BOOTSEL (1200 baud).")
            try:
                s = serial.Serial(port, 1200)
                s.dtr = False
                s.close()
            except (serial.SerialException, OSError) as e:
                out_line(f"Could not open the port at 1200 baud: {e}")
        else:
            out_line("No Pico on USB.")
        out_line(f"Waiting up to {DRIVE_WAIT_S} s for the RP2350 drive. If it does not come: hold BOOTSEL while plugging the Pico in.")
        end = time.monotonic() + DRIVE_WAIT_S
        while not drive and time.monotonic() < end:
            time.sleep(0.5)
            drive = find_drive()
    if not drive:
        raise BuildError("The RP2350 drive did not appear. Hold BOOTSEL while plugging the Pico in, then flash again.")
    time.sleep(0.5)
    out_line(f"Copying {uf2.name} onto the drive.")
    shutil.copy(uf2, drive / uf2.name)
    out_line("Done. The Pico restarts with the new program by itself.")
