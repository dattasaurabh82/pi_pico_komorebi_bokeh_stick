"""The Profiles screen (SPEC.md, "Profiles (home)") and the Save screen."""
from __future__ import annotations

import copy

from rich.table import Table
from rich.text import Text
from textual.app import ComposeResult
from textual.binding import Binding
from textual.screen import ModalScreen, Screen
from textual.widgets import Input, Static

import link
import profiles
from profiles import Profile
from sequence import Sequence, Step
from screens.checks_screen import header


def seconds(t: float) -> str:
    return f"{t:.1f} s"


def footer_text(keys: list[tuple[str, str]], working: bool = False) -> Text:
    """One key per line. While working, the keys are shown greyed out under a
    note: they do nothing until the work is done (quit included)."""
    foot = Text()
    if working:
        foot.append("Working, keys wait until it is done.\n", style="bold yellow")
    for n, (k, what) in enumerate(keys):
        foot.append(k, style="bold grey42" if working else "bold")
        foot.append(": " + what, style="grey42" if working else "")
        if n < len(keys) - 1:
            foot.append("\n")
    return foot


# ---------- Profiles ----------

class PickPowerKey(ModalScreen[int | None]):
    """For a Power-only profile: which Power key? (from saved profiles)"""

    DEFAULT_CSS = """
    PickPowerKey { align: center middle; }
    PickPowerKey > Static { width: 76; height: auto; padding: 1 2; border: round $accent; background: $surface; }
    """
    BINDINGS = [Binding("escape", "pick(-1)", show=False)] + [
        Binding(str(n), f"pick({n - 1})", show=False) for n in range(1, 10)]

    def __init__(self, choices: list[tuple]):
        super().__init__()
        self.choices = choices

    def compose(self) -> ComposeResult:
        t = Text()
        t.append("Which Power key does this projector's remote send?\n\n", style="bold")
        for n, (key, source) in enumerate(self.choices, 1):
            t.append(f"{n}", style="bold"); t.append(f": {key.name}, {key.code_text}")
            t.append(f"  (from {source})\n", style="grey50")
        t.append("\nNot listed? Press 'escape', then 'n' and record only the Power key.", style="grey50")
        yield Static(t)

    def action_pick(self, n: int) -> None:
        self.dismiss(n if 0 <= n < len(self.choices) else None)


class ProfilesScreen(Screen):
    DEFAULT_CSS = """
    ProfilesScreen { layout: vertical; }
    #head { background: $panel; height: 1; }
    #table { padding: 1 0 0 0; height: auto; }
    #detail { padding: 0 1; height: auto; }
    #footer { dock: bottom; height: auto; border-top: solid $panel-lighten-2; padding: 0 1; }
    """
    BINDINGS = [
        Binding("up", "move(-1)", show=False, priority=True),
        Binding("down", "move(1)", show=False, priority=True),
        Binding("n", "new_recording", show=False, priority=True),
        Binding("o", "new_power_only", show=False, priority=True),
        Binding("e", "edit", show=False, priority=True),
        Binding("enter", "replay", show=False, priority=True),
        Binding("b", "build", show=False, priority=True),
        Binding("l", "learning", show=False, priority=True),
        Binding("escape", "back", show=False, priority=True),
        Binding("q", "app.quit", show=False, priority=True),
    ]

    def __init__(self, port_override: str | None = None):
        super().__init__()
        self.port_override = port_override
        self.items: list[Profile] = []
        self.selected = 0
        self.select_name = ""

    def compose(self) -> ComposeResult:
        yield Static(header("Profiles"), id="head")
        yield Static(id="table")
        yield Static(id="detail")
        yield Static(id="footer")

    def on_screen_resume(self) -> None:
        """First show, or back from Save / Edit / Replay: read the files again."""
        link.close_all()                   # nothing holds the port on this screen
        self.app.going_home = False
        self.items = profiles.load_all()
        want = self.select_name or getattr(self.app, "saved_profile", "")
        if want:
            for n, p in enumerate(self.items):
                if p.name == want:
                    self.selected = n
        self.select_name = ""
        self.app.saved_profile = ""
        self.refresh_view()

    def current(self) -> Profile | None:
        if not self.items:
            return None
        self.selected = max(0, min(self.selected, len(self.items) - 1))
        return self.items[self.selected]

    def refresh_view(self) -> None:
        sel = self.current()
        t = Table(box=None, show_header=True, header_style="grey50", pad_edge=False, padding=(0, 2, 0, 0))
        t.add_column(" ", width=2)
        t.add_column("profile", width=22)
        t.add_column("projector", width=38)
        t.add_column("kind", width=16)
        t.add_column("Replay", width=16)
        for p in self.items:
            if p.problem:
                t.add_row(Text(" ●", style="red"), Text(p.name, style="bold"), Text(p.problem, style="red"), "", "",
                          style="on grey23" if p is sel else None)
                continue
            seq = p.seq
            replay = Text(f"{seq.good_runs} of {seq.runs} on HDMI", style="green" if seq.good_runs == seq.runs else "yellow") \
                if seq.runs else Text("not replayed", style="grey50")
            t.add_row(Text(" ●", style="green"), Text(p.name, style="bold"), p.projector, Text(p.kind, style="grey50"),
                      replay, style="on grey23" if p is sel else None)
        if not self.items:
            t.add_row(Text(" ○", style="grey50"), Text("no profiles yet", style="grey50"), "", "", "")
        self.query_one("#table", Static).update(t)

        detail = Text()
        if sel and not sel.problem:
            seq = sel.seq
            detail.append("\n" + sel.projector + "\n", style="bold")
            times = seq.at_times()
            for s, at in zip(seq.steps(), times):
                detail.append(f"  {s.key.name:<12}", style="bold")
                detail.append(f"{s.key.code_text:<22}", style="grey50")
                detail.append(f"at {seconds(at)} after power-on\n")
            if seq.power:
                detail.append(f"To switch off: {seq.off_text}.\n", style="grey50")
            if seq.last_good_on:
                detail.append(f"Last run on HDMI: {seq.last_good_on}.\n", style="grey50")
            if sel.notes:
                detail.append(sel.notes + "\n", style="grey50")
        self.query_one("#detail", Static).update(detail)

        keys = [("up/down", "select a profile"),
                ("n", "new profile by recording the remote"),
                ("o", "new Power-only profile, for a projector that finds HDMI by itself")]
        if sel and not sel.problem:
            keys += [("enter", "replay the selected profile"),
                     ("e", "edit the selected profile"),
                     ("b", "build komorebi with it and flash it")]
        keys += [("l", "flash the learning program onto the Pico (for Record and Replay)"),
                 ("escape", "back to Checks"), ("q", "quit")]
        self.query_one("#footer", Static).update(footer_text(keys))

    # ---------- keys ----------

    def action_move(self, step: int) -> None:
        self.selected += step
        self.refresh_view()

    def action_new_recording(self) -> None:
        from screens.record_screen import RecordScreen
        self.app.current_profile = None
        self.app.known_names = profiles.known_names(self.items)
        self.app.push_screen(RecordScreen(self.port_override))

    def action_new_power_only(self) -> None:
        choices = profiles.known_power_keys([p for p in self.items if not p.problem])
        if not choices:
            self.app.notify("No saved Power key yet: press 'n' and record only the Power key.", timeout=6)
            return

        def picked(n: int | None) -> None:
            if n is None:
                return
            key = copy.deepcopy(choices[n][0])
            seq = Sequence(Step(key, 3.0), [])
            self.app.current_profile = None
            from screens.edit_screen import EditScreen
            self.app.push_screen(EditScreen(seq, self.port_override))

        self.app.push_screen(PickPowerKey(choices), picked)

    def action_edit(self) -> None:
        sel = self.current()
        if not sel or sel.problem:
            return
        from screens.edit_screen import EditScreen
        self.app.current_profile = sel
        self.app.push_screen(EditScreen(copy.deepcopy(sel.seq), self.port_override))

    def action_replay(self) -> None:
        sel = self.current()
        if not sel or sel.problem:
            return
        from screens.replay_screen import ReplayScreen
        self.app.current_profile = sel
        self.app.push_screen(ReplayScreen(copy.deepcopy(sel.seq), self.port_override))

    def action_build(self) -> None:
        sel = self.current()
        if sel and not sel.problem:
            from screens.build_screen import BuildScreen
            self.app.push_screen(BuildScreen(sel, self.port_override))

    def action_learning(self) -> None:
        from screens.build_screen import BuildScreen
        self.app.push_screen(BuildScreen(None, self.port_override))

    def action_back(self) -> None:
        self.app.pop_screen()


# ---------- Save ----------

class SaveScreen(Screen):
    """Asks for the profile name and the projector's name, then writes the file."""

    DEFAULT_CSS = """
    SaveScreen { layout: vertical; }
    #head { background: $panel; height: 1; }
    #intro { padding: 1 1 0 1; height: auto; }
    .label { padding: 1 1 0 1; height: auto; color: $text-muted; }
    Input { margin: 0 1; width: 70; }
    #problem { padding: 1 1 0 1; height: auto; }
    #footer { dock: bottom; height: auto; border-top: solid $panel-lighten-2; padding: 0 1; }
    """
    BINDINGS = [Binding("escape", "back", show=False, priority=True)]

    def __init__(self, seq: Sequence):
        super().__init__()
        self.seq = seq
        self.editing: Profile | None = None       # set in compose, from app.current_profile

    def compose(self) -> ComposeResult:
        cur: Profile | None = self.app.current_profile
        self.editing = cur
        yield Static(header("Save"), id="head")
        n = len(self.seq.inputs)
        kind = "Power only" if n == 0 else f"Power and {n} input key{'s' if n != 1 else ''}"
        intro = Text()
        intro.append(kind, style="bold")
        if self.seq.runs:
            intro.append(f", {self.seq.tally}.")
        intro.append("\nThe profile is saved in projector_ir/profiles/ and can be shared.", style="grey50")
        yield Static(intro, id="intro")
        yield Static("Profile name (lower case and hyphens, it also names the built file)", classes="label")
        yield Input(value=cur.name if cur else "", placeholder="for example: yg300-aliexpress", id="name")
        yield Static("Projector, as people would say it", classes="label")
        yield Input(value=cur.projector if cur else "", placeholder="for example: YG300 mini projector (AliExpress)", id="projector")
        yield Static("Notes (optional)", classes="label")
        yield Input(value=cur.notes if cur else "", placeholder="for example: starts on the first input after a power loss", id="notes")
        yield Static(id="problem")
        yield Static(footer_text([("tab", "next field"), ("enter", "save"), ("escape", "back to Replay, nothing saved")]),
                     id="footer")

    def on_input_submitted(self, event: Input.Submitted) -> None:
        name = self.query_one("#name", Input).value.strip()
        projector = self.query_one("#projector", Input).value.strip()
        notes = self.query_one("#notes", Input).value.strip()
        taken = [p.name for p in profiles.load_all()]
        why = profiles.name_problem(name, taken, allowed_same=self.editing.name if self.editing else "")
        if not why and not projector:
            why = "Give the projector a name people would recognise."
        if why:
            self.query_one("#problem", Static).update(Text(" ● " + why, style="bold red"))
            return
        p = Profile(name, projector, self.seq, notes)
        profiles.save(p, old_name=self.editing.name if self.editing else "")
        self.app.saved_profile = name
        self.app.notify(f"Saved {name}.", timeout=4)
        # back to Profiles, whatever is in between (Edit, Replay); they must not
        # reconnect while they show for a moment on the way
        self.app.going_home = True
        stack = self.app.screen_stack
        home = max(n for n, s in enumerate(stack) if isinstance(s, ProfilesScreen))
        for _ in range(len(stack) - 1 - home):
            self.app.pop_screen()

    def action_back(self) -> None:
        self.app.pop_screen()
