"""projector_ir: teach the Pico a projector's remote (see SPEC.md).

    uv run main.py                      screens, Pico found by its USB ID
    uv run main.py --port <port>        screens, on this serial port
    uv run main.py --check              checks only, one line each, then exit
    uv run main.py --check --port <p>   checks only, on this serial port
"""
from __future__ import annotations

import argparse
import sys

import checks

WORD = {"ok": "ok", "look": "look", "bad": "fix", "checking": "fix"}


def print_checks(port: str | None) -> int:
    items = checks.run_all(checks.new_checks(), port)
    print("projector_ir checks")
    for c in items:
        if not c.visible:
            continue
        if c.state == "none":
            word = "skip" if c.needed else "info"
        else:
            word = WORD[c.state]
        found = c.found + (f" ({c.note})" if c.note else "")
        print(f"{word:<5} {c.name:<38} {found}")
        if c.state in ("bad", "look"):
            for line in c.detail:
                print(f"{'':6}{line}")
            for cmd in c.install:
                print(f"{'':6}  " + " ".join(cmd))
    problems = checks.blocking(items)
    print("ready" if not problems else f"not ready: {len(problems)} to fix first")
    return 0 if not problems else 1


def main() -> int:
    ap = argparse.ArgumentParser(
        prog="uv run main.py",
        description="Teach the Pico a projector's remote: check this computer, record the remote, "
                    "replay it, build komorebi with it and flash it.")
    ap.add_argument("--check", action="store_true",
                    help="only check this computer and the Pico, print one line each, then exit "
                         "(exit code 0 = ready, 1 = something needed is missing)")
    ap.add_argument("--port", metavar="SERIAL_PORT",
                    help="use this serial port instead of finding the Pico by its USB ID "
                         "(for example /dev/cu.usbmodem1131101 or COM5)")
    args = ap.parse_args()

    if args.check:
        return print_checks(args.port)

    from textual.app import App
    from screens.checks_screen import ChecksScreen

    class ProjectorIr(App):
        TITLE = "projector_ir"
        last_recording = None        # set by Record
        last_sequence = None         # set by Edit
        current_profile = None       # the profile being edited or replayed, None for a new one
        known_names = {}             # code -> key name from saved profiles, for Record
        saved_profile = ""           # name just saved, Profiles selects it
        going_home = False           # Save is popping back to Profiles: screens on the way stay offline

        async def action_quit(self) -> None:
            """q and ctrl+q: ignored while a screen builds, flashes or installs."""
            if getattr(self.screen, "keys_locked", False):
                return
            self.exit()

        def on_mount(self) -> None:
            self.push_screen(ChecksScreen(args.port))

    ProjectorIr().run()
    return 0


if __name__ == "__main__":
    sys.exit(main())
