"""The Edit screen (SPEC.md, "Edit"): the recorded sequence as a timeline in
two groups, Power and Input. People set the waits, delete stray keys,
rename keys and choose the Power key. Nothing is shortened by itself."""
from __future__ import annotations

from rich.console import Group
from rich.table import Table
from rich.text import Text
from textual import work
from textual.app import ComposeResult
from textual.binding import Binding
from textual.screen import ModalScreen, Screen
from textual.widgets import Input, Static

import link
from sequence import Sequence, Step
from screens.checks_screen import header


def seconds(t: float) -> str:
    return f"{t:.1f} s"


class AskName(ModalScreen[str | None]):
    """Asks for a new key name."""

    DEFAULT_CSS = """
    AskName { align: center middle; }
    AskName > Static, AskName > Input { width: 60; }
    #ask { height: auto; padding: 1 2 0 2; background: $surface; border-top: round $accent; border-left: round $accent; border-right: round $accent; }
    #name { border: round $accent; }
    """
    BINDINGS = [Binding("escape", "cancel", show=False)]

    def __init__(self, current: str, problem: str = ""):
        super().__init__()
        self.current, self.problem = current, problem

    def compose(self) -> ComposeResult:
        t = Text()
        t.append(f"New name for {self.current}\n", style="bold")
        if self.problem:
            t.append(self.problem + "\n", style="red")
        t.append("enter", style="bold"); t.append(": save   ")
        t.append("escape", style="bold"); t.append(": keep the old name")
        yield Static(t, id="ask")
        yield Input(value=self.current, id="name")

    def on_input_submitted(self, event: Input.Submitted) -> None:
        self.dismiss(event.value)

    def action_cancel(self) -> None:
        self.dismiss(None)


class ConfirmPower(ModalScreen[bool]):
    DEFAULT_CSS = """
    ConfirmPower { align: center middle; }
    ConfirmPower > Static { width: 70; height: auto; padding: 1 2; border: round $warning; background: $surface; }
    """
    BINDINGS = [Binding("y", "answer(True)", show=False), Binding("n", "answer(False)", show=False),
                Binding("escape", "answer(False)", show=False)]

    def __init__(self, name: str, dropped: int):
        super().__init__()
        self.name_, self.dropped = name, dropped

    def compose(self) -> ComposeResult:
        t = Text()
        t.append(f"Make {self.name_} the Power key?\n\n", style="bold")
        t.append(f"The {self.dropped} key{'s' if self.dropped != 1 else ''} before it will be dropped.\n\n")
        t.append("y", style="bold"); t.append(": yes\n")
        t.append("n", style="bold"); t.append(": no")
        yield Static(t)

    def action_answer(self, yes: bool) -> None:
        self.dismiss(yes)


class EditScreen(Screen):
    DEFAULT_CSS = """
    EditScreen { layout: vertical; }
    #head { background: $panel; height: 1; }
    #table { padding: 1 0 0 0; height: auto; }
    #detail { padding: 0 1; height: auto; }
    #status { padding: 1 1 0 1; height: auto; }
    #footer { dock: bottom; height: auto; border-top: solid $panel-lighten-2; padding: 0 1; }
    """
    BINDINGS = [
        Binding("up", "move(-1)", show=False, priority=True),
        Binding("down", "move(1)", show=False, priority=True),
        Binding("plus,equals_sign", "wait(0.5)", show=False, priority=True),
        Binding("minus,underscore", "wait(-0.5)", show=False, priority=True),
        Binding("greater_than_sign,full_stop", "wait(0.1)", show=False, priority=True),
        Binding("less_than_sign,comma", "wait(-0.1)", show=False, priority=True),
        Binding("d", "delete", show=False, priority=True),
        Binding("r", "rename", show=False, priority=True),
        Binding("w", "make_power", show=False, priority=True),
        Binding("t", "toggle", show=False, priority=True),
        Binding("h", "hold", show=False, priority=True),
        Binding("f", "off_presses", show=False, priority=True),
        Binding("x", "send", show=False, priority=True),
        Binding("enter", "continue", show=False, priority=True),
        Binding("escape", "back", show=False, priority=True),
        Binding("q", "app.quit", show=False, priority=True),
    ]

    def __init__(self, seq: Sequence, port_override: str | None = None):
        super().__init__()
        self.seq = seq
        self.port_override = port_override
        self.selected = 0
        self.link: link.LearningLink | None = None
        self.link_state = "connecting"     # connecting, ok, or why not
        self.connecting = False            # a connect worker is running
        self.note = ""                     # one-line feedback after an action

    def compose(self) -> ComposeResult:
        yield Static(header("Edit"), id="head")
        yield Static(id="table")
        yield Static(id="detail")
        yield Static(id="status")
        yield Static(id="footer")

    def on_mount(self) -> None:
        self.app.last_sequence = self.seq
        self.refresh_view()
        # no connect here: on_screen_resume runs on the first show as well

    def on_unmount(self) -> None:
        if self.link:
            self.link.close()

    # ---------- link, only for 'x' ----------

    def start_connect(self) -> None:
        """Opens the link unless one is open or being opened (only one may hold the port)."""
        if self.link or self.connecting:
            return
        self.connecting = True
        self.link_state = "connecting"
        self.connect()

    @work(thread=True, group="link")
    def connect(self) -> None:
        lk, why = link.open_learning(self.port_override,
                                   on_message=lambda m, t: self.app.call_from_thread(self.on_message, m),
                                   on_closed=lambda why: self.app.call_from_thread(self.on_lost, why))
        self.app.call_from_thread(self.connected, lk, why)

    def connected(self, lk, why: str) -> None:
        self.connecting = False
        if self.app.screen is not self:    # left the screen meanwhile: let go of the port
            if lk:
                lk.close()
            return
        self.link = lk
        self.link_state = "ok" if lk else why
        self.refresh_view()

    def on_message(self, msg: dict) -> None:
        if msg.get("t") == "sent":
            self.note = f"Sent ({msg.get('took_us', 0) / 1000:.0f} ms)."
            self.refresh_view()
        elif msg.get("t") == "error":
            self.note = "The Pico says: " + str(msg.get("msg", ""))
            self.refresh_view()

    def on_lost(self, why: str) -> None:
        self.link = None
        self.link_state = "lost"
        self.refresh_view()

    # ---------- view ----------

    def current(self) -> Step | None:
        steps = self.seq.steps()
        if not steps:
            return None
        self.selected = max(0, min(self.selected, len(steps) - 1))
        return steps[self.selected]

    def group_table(self, title: str, steps: list[Step], times: dict, sel: Step | None, wait_from: str) -> Table:
        t = Table(box=None, show_header=True, header_style="grey50", pad_edge=False, padding=(0, 2, 0, 0))
        t.add_column(" ", width=2)
        t.add_column(title, width=14)
        t.add_column("code", width=20)
        t.add_column(wait_from, width=14, justify="center")
        t.add_column("after power-on", width=15, justify="center")
        t.add_column("note", width=24)
        for s in steps:
            warns = self.seq.warnings(s)
            colour = "red" if any(c == "red" for c, _ in warns) else ("yellow" if warns else "green")
            notes = Text()
            for c, w in warns:
                notes.append(w + "  ", style=c)
            if s.key.toggle:
                notes.append("toggle  ", style="grey50")
            if s.held_s:
                notes.append(f"held {seconds(s.held_s)}" + ("" if s.keep_hold else ", dropped"), style="grey50")
            t.add_row(Text(" ●", style=colour), Text(s.key.name, style="bold"), Text(s.key.code_text, style="grey50"),
                      seconds(s.wait_s), Text(seconds(times[id(s)]), style="grey50"), notes,
                      style="on grey23" if s is sel else None)
        if not steps:
            t.add_row(Text(" ○", style="grey50"), Text("none", style="grey50"), "", "", "", "")
        return t

    def refresh_view(self) -> None:
        sel = self.current()
        times = {id(s): t for s, t in zip(self.seq.steps(), self.seq.at_times())}
        power = [self.seq.power] if self.seq.power else []
        tables = Group(
            self.group_table("Power", power, times, sel, "wait"),
            Text(""),
            self.group_table("Input", self.seq.inputs, times, sel, "wait"),
        )
        self.query_one("#table", Static).update(tables)

        detail = Text()
        if sel:
            detail.append("\n" + sel.key.name + "\n", style="bold")
            if sel is self.seq.power:
                detail.append(f"Sent once after a real power-on, {seconds(sel.wait_s)} after power-on.\n")
                detail.append(f"To switch off: {self.seq.off_text}.\n", style="grey50")
                if self.seq.assumed_power:
                    detail.append("Taken to be Power because it came first. Rename it or press 'w' on another key if not.\n",
                                  style="yellow")
            else:
                idx = self.seq.inputs.index(sel)
                before = "Power" if idx == 0 and self.seq.power else ("power-on" if idx == 0 else self.seq.inputs[idx - 1].key.name)
                detail.append(f"Sent {seconds(sel.wait_s)} after {before}.\n")
            for c, w in self.seq.warnings(sel):
                explain = {"short wait": "Projector menus often miss keys that come this fast.",
                           "long wait, needed?": "Often a pause while looking at the projector, not something it needs.",
                           "cannot be sent": "This raw frame is longer than the learning program can send."}[w]
                detail.append(f"{w}: {explain}\n", style=c)
            if sel.held_s:
                detail.append(f"Held {seconds(sel.held_s)} when recorded. "
                              + ("The hold is sent too." if sel.keep_hold else "Sent as one short press.") + "\n",
                              style="grey50")
        self.query_one("#detail", Static).update(detail)

        status = Text()
        steps = self.seq.steps()
        if not self.seq.power:
            status.append(" ● No Power key. Press 'w' on the key that switches the projector on.", style="bold red")
        elif any(not s.key.sendable for s in steps):
            status.append(" ● A key cannot be sent. Delete it or record again.", style="bold red")
        else:
            last = self.seq.at_times()[-1] if steps else 0
            n = len(self.seq.inputs)
            kind = "Power only" if n == 0 else f"Power and {n} input key{'s' if n != 1 else ''}"
            status.append(f" ● {kind}, last key {seconds(last)} after power-on.", style="bold green")
            if self.seq.runs:
                status.append(f"\n   Since the last change: {self.seq.tally}.",
                              style="green" if self.seq.good_runs == self.seq.runs else "yellow")
        if self.note:
            status.append("\n   " + self.note, style="grey50")
        if self.link_state not in ("ok", "connecting"):
            why = {"no_pico": "no Pico found", "busy": "the port is busy", "no_program": "the learning program does not answer",
                   "lost": "the Pico went away"}.get(self.link_state, self.link_state)
            status.append(f"\n   Sending keys from here is off: {why}.", style="grey50")
        self.query_one("#status", Static).update(status)

        keys = [("up/down", "select a key"),
                ("+/-", "wait 0.5 s longer or shorter"),
                (">/<", "wait 0.1 s longer or shorter")]
        if sel:
            keys += [("r", "rename the key"), ("d", "delete this row")]
            if sel is not self.seq.power:
                keys.append(("w", "make this the Power key"))
            else:
                keys.append(("t", "toggle: one code switches on and off, now " + ("yes" if sel.key.toggle else "no")))
                keys.append(("f", "off: the projector asks to confirm, so press twice, now "
                             + ("yes" if self.seq.off_presses == 2 else "no")))
            if sel.held_s:
                keys.append(("h", "send the hold too, now " + ("yes" if sel.keep_hold else "no")))
            if self.link and sel.key.sendable:
                keys.append(("x", "send this key now, to see what it does"))
        if self.seq.power and all(s.key.sendable for s in steps):
            keys.append(("enter", "continue to Replay"))
        keys += [("escape", "back, throws these changes away"), ("q", "quit")]
        foot = Text()
        for n, (k, what) in enumerate(keys):
            foot.append(k, style="bold"); foot.append(": " + what)
            if n < len(keys) - 1:
                foot.append("\n")
        self.query_one("#footer", Static).update(foot)

    # ---------- keys ----------

    def action_move(self, step: int) -> None:
        self.selected += step
        self.note = ""
        self.refresh_view()

    def action_wait(self, delta: float) -> None:
        sel = self.current()
        if sel:
            self.seq.change_wait(sel, delta)
            self.note = ""
            self.refresh_view()

    def action_delete(self) -> None:
        sel = self.current()
        if sel:
            self.seq.delete(sel)
            self.note = f"Deleted {sel.key.name}."
            self.refresh_view()

    def action_rename(self, problem: str = "") -> None:
        sel = self.current()
        if not sel:
            return

        def done(name: str | None) -> None:
            if name is None:
                return
            why = self.seq.rename(sel.key, name)
            if why:
                self.action_rename(why)
            else:
                self.note = ""
                self.refresh_view()

        self.app.push_screen(AskName(sel.key.name, problem), done)

    def action_make_power(self) -> None:
        sel = self.current()
        if not sel or sel is self.seq.power:
            return
        dropped = self.seq.steps().index(sel)

        def done(yes: bool | None) -> None:
            if yes:
                self.seq.make_power(sel)
                self.selected = 0
                self.note = f"{sel.key.name} is now the Power key."
                self.refresh_view()

        if dropped == 0:
            done(True)
        else:
            self.app.push_screen(ConfirmPower(sel.key.name, dropped), done)

    def action_toggle(self) -> None:
        sel = self.current()
        if sel and sel is self.seq.power:
            sel.key.toggle = not sel.key.toggle
            self.refresh_view()

    def action_off_presses(self) -> None:
        sel = self.current()
        if sel and sel is self.seq.power:
            self.seq.off_presses = 1 if self.seq.off_presses == 2 else 2
            self.note = f"To switch off: {self.seq.off_text}."
            self.refresh_view()

    def action_hold(self) -> None:
        sel = self.current()
        if sel and sel.held_s:
            sel.keep_hold = not sel.keep_hold
            self.seq.changed()
            self.refresh_view()

    def action_send(self) -> None:
        sel = self.current()
        if sel and self.link and sel.key.sendable:
            self.link.send(sel.key.send_message(sel.repeats))
            self.note = f"Sending {sel.key.name}."
            self.refresh_view()

    def action_continue(self) -> None:
        if not self.seq.power or not all(s.key.sendable for s in self.seq.steps()):
            return
        if self.link:                      # Replay opens its own link
            self.link.close()
            self.link = None
        from screens.replay_screen import ReplayScreen
        self.app.push_screen(ReplayScreen(self.seq, self.port_override))

    def on_screen_resume(self) -> None:
        """First show, or back from Replay: open the link for 'x'."""
        if getattr(self.app, "going_home", False):
            return                         # only passing through on the way to Profiles
        self.note = ""
        self.start_connect()
        self.refresh_view()

    def action_back(self) -> None:
        if self.link:
            self.link.close()
            self.link = None
        self.app.pop_screen()
