"""The Build and flash screen (SPEC.md, "Build and flash"): builds komorebi with
a profile (in a temporary copy of main/), or the learning program, and
flashes the result onto the Pico."""
from __future__ import annotations

import difflib

from rich.text import Text
from textual import work
from textual.app import ComposeResult
from textual.binding import Binding
from textual.screen import ModalScreen, Screen
from textual.widgets import RichLog, Static

import build
import config_block
from profiles import Profile
from screens.checks_screen import header
from screens.profiles_screen import footer_text


class ConfirmDefault(ModalScreen[bool]):
    """Shows what changes in main/config.h before writing it."""

    DEFAULT_CSS = """
    ConfirmDefault { align: center middle; }
    ConfirmDefault > Static { width: 100; height: auto; max-height: 90%; padding: 1 2; border: round $warning; background: $surface; }
    """
    BINDINGS = [Binding("y", "answer(True)", show=False), Binding("n", "answer(False)", show=False),
                Binding("escape", "answer(False)", show=False)]

    def __init__(self, name: str, old: str, new: str):
        super().__init__()
        self.name_, self.old, self.new = name, old, new

    def compose(self) -> ComposeResult:
        t = Text()
        t.append(f"Make {self.name_} the default in main/config.h?\n\n", style="bold")
        diff = list(difflib.unified_diff(self.old.splitlines(), self.new.splitlines(), lineterm="", n=1))[2:]
        if not diff:
            t.append("main/config.h already has this profile. Nothing would change.\n\n", style="grey50")
        for line in diff:
            style = "green" if line.startswith("+") else "red" if line.startswith("-") else "grey50"
            t.append(line + "\n", style=style)
        t.append("\nOnly the lines between the projector_ir markers change. Commit the file yourself afterwards.\n\n",
                 style="grey50")
        t.append("y", style="bold"); t.append(": yes, write it\n")
        t.append("n", style="bold"); t.append(": no")
        yield Static(t)

    def action_answer(self, yes: bool) -> None:
        self.dismiss(yes)


class BuildScreen(Screen):
    DEFAULT_CSS = """
    BuildScreen { layout: vertical; }
    #head { background: $panel; height: 1; }
    #intro { padding: 1 1 0 1; height: auto; }
    #steps { padding: 1 1 0 1; height: auto; }
    #log { height: 1fr; margin: 1 1 0 1; border: round $panel-lighten-2; }
    #status { padding: 1 1 0 1; height: auto; }
    #footer { dock: bottom; height: auto; border-top: solid $panel-lighten-2; padding: 0 1; }
    """
    BINDINGS = [
        Binding("f", "flash", show=False, priority=True),
        Binding("w", "write_default", show=False, priority=True),
        Binding("r", "rebuild", show=False, priority=True),
        Binding("escape", "back", show=False, priority=True),
        Binding("q", "app.quit", show=False, priority=True),
    ]

    def __init__(self, profile: Profile | None = None, port_override: str | None = None):
        super().__init__()
        self.profile = profile            # None: the learning program
        self.port_override = port_override
        self.state = {"block": "", "build": "", "flash": ""}   # "", running, ok, bad
        self.uf2 = None
        self.problem = ""
        self.done_note = ""

    @property
    def what(self) -> str:
        return f"komorebi with {self.profile.name}" if self.profile else "the learning program"

    def compose(self) -> ComposeResult:
        yield Static(header("Build and flash"), id="head")
        yield Static(id="intro")
        yield Static(id="steps")
        log = RichLog(id="log", wrap=True, markup=False)
        log.can_focus = False
        yield log
        yield Static(id="status")
        yield Static(id="footer")

    def on_mount(self) -> None:
        self.refresh_view()
        self.run_build()

    def busy(self) -> bool:
        return "running" in self.state.values()

    @property
    def keys_locked(self) -> bool:
        """The app's quit (q, ctrl+q) asks this: no quitting halfway through a flash."""
        return self.busy()

    # ---------- view ----------

    def refresh_view(self) -> None:
        intro = Text()
        if self.profile:
            intro.append(f"Builds komorebi (main/) with the profile {self.profile.name} ", style="")
            intro.append(f"({self.profile.projector})", style="grey50")
            intro.append(" and flashes it onto the Pico.\nThe profile goes into a copy of main/: the repo's own config.h stays as it is.",
                         style="")
        else:
            intro.append("Builds the learning program (projector_ir/ir_learning) and flashes it onto the Pico.\n"
                         "Record and Replay need it; komorebi is flashed again from a profile ('b' on Profiles).")
        self.query_one("#intro", Static).update(intro)

        dots = {"": ("○", "grey50"), "running": ("◌", "yellow"), "ok": ("●", "green"), "bad": ("●", "red")}
        rows = []
        if self.profile:
            rows.append(("block", "main/config.h has the projector_ir block"))
        rows += [("build", f"build {self.what}"), ("flash", "flash it onto the Pico")]
        steps = Text()
        for key, label in rows:
            d, c = dots[self.state[key]]
            steps.append(f" {d} ", style=c)
            steps.append(label + "\n", style="" if self.state[key] else "grey50")
        if self.uf2:
            steps.append(f"   built file: builds/{self.uf2.name}\n", style="grey50")
        self.query_one("#steps", Static).update(steps)

        status = Text()
        if self.problem:
            status.append(" ● " + self.problem, style="bold red")
        elif self.busy():
            status.append(" ◌ Working, see the output above.", style="bold yellow")
        elif self.state["flash"] == "ok":
            status.append(" ● " + self.done_note, style="bold green")
        elif self.state["build"] == "ok":
            status.append(" ● Built. Press 'f' to flash it onto the Pico.", style="bold green")
        self.query_one("#status", Static).update(status)

        # the keys that work when idle; while working they show greyed out
        working = self.busy()
        built = self.state["build"] == "ok" or (working and self.state["flash"] == "running")
        keys = []
        if built:
            keys.append(("f", "flash it onto the Pico now"))
        keys.append(("r", "build again"))
        if self.profile and self.state["block"] != "bad":
            keys.append(("w", "make this profile the default in main/config.h, shows the change first"))
        keys += [("escape", "back to Profiles"), ("q", "quit")]
        self.query_one("#footer", Static).update(footer_text(keys, working=working))

    def say(self, line: str) -> None:
        self.app.call_from_thread(self.query_one("#log", RichLog).write, line)

    def set(self, key: str, value: str, problem: str = "") -> None:
        self.state[key] = value
        if problem:
            self.problem = problem
        self.refresh_view()

    # ---------- work ----------

    @work(thread=True, exclusive=True, group="build")
    def run_build(self) -> None:
        call = self.app.call_from_thread
        self.problem = ""
        self.state = {"block": "", "build": "", "flash": ""}
        if self.profile:
            call(self.set, "block", "running")
            try:
                config_block.current()
                config_block.render(self.profile)
                call(self.set, "block", "ok")
            except (config_block.BlockError, OSError) as e:
                call(self.set, "block", "bad", str(e))
                return
        call(self.set, "build", "running")
        try:
            self.uf2 = build.build_komorebi(self.profile, self.say) if self.profile else build.build_learning(self.say)
            call(self.set, "build", "ok")
        except (build.BuildError, OSError) as e:
            call(self.set, "build", "bad", str(e))

    @work(thread=True, exclusive=True, group="build")
    def run_flash(self) -> None:
        call = self.app.call_from_thread
        call(self.set, "flash", "running")
        try:
            build.flash(self.uf2, self.port_override, self.say)
            self.done_note = ("Komorebi is on the Pico. The restart after flashing is not a power-on: the IR keys go out "
                              "the next time Pico and projector are switched on together."
                              if self.profile else
                              "The learning program is on the Pico. Record and Replay can use it now.")
            call(self.set, "flash", "ok")
        except (build.BuildError, OSError) as e:
            call(self.set, "flash", "bad", str(e))

    # ---------- keys ----------

    def action_flash(self) -> None:
        if not self.busy() and self.state["build"] == "ok" and self.uf2:
            self.problem = ""
            self.run_flash()

    def action_rebuild(self) -> None:
        if not self.busy():
            self.uf2 = None
            self.query_one("#log", RichLog).clear()
            self.run_build()

    def action_write_default(self) -> None:
        if self.busy() or not self.profile or self.state["block"] != "ok":
            return
        old = config_block.current()
        new = config_block.render(self.profile)

        def answered(yes: bool | None) -> None:
            if yes:
                config_block.write(config_block.MAIN_DIR / "config.h", self.profile)
                self.app.notify(f"main/config.h now has {self.profile.name}.", timeout=5)

        self.app.push_screen(ConfirmDefault(self.profile.name, old, new), answered)

    def action_back(self) -> None:
        if not self.busy():
            self.app.pop_screen()
