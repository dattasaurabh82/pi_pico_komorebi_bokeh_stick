"""The Replay screen (SPEC.md, "Replay"): the Pico sends the sequence at its
times after power-on, with nobody touching the remote. After each run the
person says whether the projector shows the test picture."""
from __future__ import annotations

import datetime
import time

from rich.table import Table
from rich.text import Text
from textual import work
from textual.app import ComposeResult
from textual.binding import Binding
from textual.screen import Screen
from textual.widgets import Static

import link
from sequence import Sequence
from screens.checks_screen import header


def seconds(t: float) -> str:
    return f"{t:.1f} s"


class ReplayScreen(Screen):
    DEFAULT_CSS = """
    ReplayScreen { layout: vertical; }
    #head { background: $panel; height: 1; }
    #intro { padding: 1 1 0 1; height: auto; }
    #table { padding: 1 0 0 0; height: auto; }
    #status { padding: 1 1 0 1; height: auto; }
    #footer { dock: bottom; height: auto; border-top: solid $panel-lighten-2; padding: 0 1; }
    """
    BINDINGS = [
        Binding("space", "start", show=False, priority=True),
        Binding("y", "answer(True)", show=False, priority=True),
        Binding("n", "answer(False)", show=False, priority=True),
        Binding("escape", "back", show=False, priority=True),
        Binding("enter", "continue", show=False, priority=True),
        Binding("r", "reconnect", show=False, priority=True),
        Binding("up", "move(-1)", show=False, priority=True),
        Binding("down", "move(1)", show=False, priority=True),
        Binding("x", "send_one", show=False, priority=True),
        Binding("f", "switch_off", show=False, priority=True),
        Binding("q", "app.quit", show=False, priority=True),
    ]

    def __init__(self, seq: Sequence, port_override: str | None = None):
        super().__init__()
        self.seq = seq
        self.port_override = port_override
        self.link: link.LearningLink | None = None
        self.state = "connecting"   # connecting, no_link, ready, sending, asking, lost
        self.why = ""
        self.t0 = 0.0
        self.next = 0                # index of the next step to send
        self.sent_at: list[float | None] = []
        self.result: list[str] = []  # per step: "", "sending", "sent", "error"
        self.ids: dict[int, int] = {}   # message id -> step index
        self.timer = None
        self.error = ""
        self.selected = 0            # row for 'x'
        self.note = ""               # feedback after 'x'
        self.single_id = -1          # message id of the last 'x'

    def compose(self) -> ComposeResult:
        yield Static(header("Replay"), id="head")
        yield Static(id="intro")
        yield Static(id="table")
        yield Static(id="status")
        yield Static(id="footer")

    def on_mount(self) -> None:
        self.reset_run()
        self.refresh_view()
        self.connect()

    def on_unmount(self) -> None:
        self.stop_timer()
        if self.link:
            self.link.close()

    # ---------- link ----------

    @work(thread=True, exclusive=True, group="link")
    def connect(self) -> None:
        lk, why = link.open_learning(self.port_override,
                                   on_message=lambda m, t: self.app.call_from_thread(self.on_message, m),
                                   on_closed=lambda w: self.app.call_from_thread(self.on_lost, w))
        self.app.call_from_thread(self.connected, lk, why)

    def connected(self, lk, why: str) -> None:
        if self.app.screen is not self:    # left the screen meanwhile: let go of the port
            if lk:
                lk.close()
            return
        self.link = lk
        self.why = why
        self.set_state("ready" if lk else "no_link")

    def set_state(self, state: str) -> None:
        self.state = state
        self.refresh_view()

    def on_lost(self, why: str) -> None:
        self.stop_timer()
        self.link = None
        self.why = why
        self.set_state("lost")

    def on_message(self, msg: dict) -> None:
        if msg.get("id") == self.single_id and self.state == "ready":
            self.note = (f"Sent ({msg.get('took_us', 0) / 1000:.0f} ms)." if msg.get("t") == "sent"
                         else "The Pico says: " + str(msg.get("msg", "")))
            self.refresh_view()
            return
        idx = self.ids.get(msg.get("id", -1))
        if msg.get("t") == "sent" and idx is not None:
            self.result[idx] = "sent"
        elif msg.get("t") == "error":
            if idx is not None:
                self.result[idx] = "error"
            self.error = str(msg.get("msg", ""))
        else:
            return
        if self.state == "sending" and self.next >= len(self.seq.steps()) and all(r in ("sent", "error") for r in self.result):
            self.stop_timer()
            self.state = "asking"
        self.refresh_view()

    # ---------- the run ----------

    def reset_run(self) -> None:
        n = len(self.seq.steps())
        self.next = 0
        self.sent_at = [None] * n
        self.result = [""] * n
        self.ids = {}
        self.error = ""

    def stop_timer(self) -> None:
        if self.timer:
            self.timer.stop()
            self.timer = None

    def tick(self) -> None:
        """Every 20 ms: send each key when its time after power-on has come."""
        now = time.monotonic() - self.t0
        times = self.seq.at_times()
        steps = self.seq.steps()
        while self.next < len(steps) and now >= times[self.next] and self.link:
            step = steps[self.next]
            mid = self.link.send(step.key.send_message(step.repeats))
            self.ids[mid] = self.next
            self.sent_at[self.next] = now
            self.result[self.next] = "sending"
            self.next += 1
        self.refresh_view()

    # ---------- view ----------

    def steps_table(self) -> Table:
        t = Table(box=None, show_header=True, header_style="grey50", pad_edge=False, padding=(0, 2, 0, 0))
        t.add_column(" ", width=2)
        t.add_column("key", width=14)
        t.add_column("planned", width=12, justify="center")
        t.add_column("sent", width=12, justify="center")
        t.add_column("note", width=26)
        dots = {"": ("○", "grey50"), "sending": ("◌", "yellow"), "sent": ("●", "green"), "error": ("●", "red")}
        for n, (step, at) in enumerate(zip(self.seq.steps(), self.seq.at_times())):
            d, c = dots[self.result[n] if n < len(self.result) else ""]
            sent = seconds(self.sent_at[n]) if n < len(self.sent_at) and self.sent_at[n] is not None else ""
            note = "Power key" if step is self.seq.power and step.key.name != "Power" else ""
            if self.result[n] == "error":
                note = Text(self.error, style="red")
            t.add_row(Text(" " + d, style=c), Text(step.key.name, style="bold"), seconds(at),
                      Text(sent, style="grey50"), note,
                      style="on grey23" if self.state == "ready" and n == self.selected else None)
        return t

    def refresh_view(self) -> None:
        intro, status = Text(), Text()
        keys: list[tuple[str, str]] = []
        st = self.state
        if st == "connecting":
            status.append(" ◌ Connecting to the learning program.", style="grey50")
            keys = [("escape", "back")]
        elif st in ("no_link", "lost"):
            why = {"no_pico": "No Pico found.", "busy": "Another program holds the Pico's port.",
                   "no_program": "The learning program does not answer ('l' on Profiles flashes it)."}.get(self.why, f"Connection lost: {self.why}.")
            status.append(f" ● {why} Fix it, then press 'r'.", style="bold red")
            keys = [("r", "connect again"), ("escape", "back")]
        elif st == "ready":
            intro.append("1. Switch the projector off at the wall.\n")
            intro.append("2. Press 'space' at the moment you switch it back on. The Pico sends the keys below at their times.\n")
            intro.append("3. Hands off the remote. When the last key is sent, look at the projector: does it show the test picture \"HDMI OK\"?")
            if self.seq.power and self.seq.power.key.toggle:
                intro.append(f"\n\nPower is a toggle: if the projector was already on, this run switches it off.", style="yellow")
            status.append(" ● Ready to replay.", style="bold green")
            if self.note:
                status.append("\n   " + self.note, style="grey50")
            keys = [("space", "start: the projector gets power now"),
                    ("up/down", "select a key"),
                    ("x", "send the selected key now, to check it alone"),
                    ("f", "switch off: " + self.seq.off_text),
                    ("escape", "back")]
        elif st == "sending":
            now = time.monotonic() - self.t0
            intro.append("Hands off the remote. The Pico is sending.")
            status.append(f" ◌ Replaying, {seconds(now)} since power-on.", style="bold yellow")
            keys = [("escape", "stop this run and go back")]
        elif st == "asking":
            intro.append("All keys are sent.")
            if self.error:
                intro.append(f"\nThe Pico reported a problem: {self.error}", style="red")
            status.append(" ● Does the projector show the test picture \"HDMI OK\"? Press 'y' or 'n'.", style="bold")
            keys = [("y", "yes, the test picture is on the wall"), ("n", "no")]
        if self.seq.runs:
            status.append(f"\n   Since the last change: {self.seq.tally}.",
                          style="green" if self.seq.good_runs == self.seq.runs else "yellow")
        if st == "ready":
            keys.insert(1, ("enter", "continue to Save"))
        keys.append(("q", "quit"))

        self.query_one("#intro", Static).update(intro)
        self.query_one("#table", Static).update(self.steps_table())
        self.query_one("#status", Static).update(status)
        foot = Text()
        for n, (k, what) in enumerate(keys):
            foot.append(k, style="bold"); foot.append(": " + what)
            if n < len(keys) - 1:
                foot.append("\n")
        self.query_one("#footer", Static).update(foot)

    # ---------- keys ----------

    def action_start(self) -> None:
        if self.state != "ready" or not self.link:
            return
        self.reset_run()
        self.t0 = time.monotonic()
        self.state = "sending"
        self.timer = self.set_interval(0.02, self.tick)
        self.tick()

    def action_answer(self, on_hdmi: bool) -> None:
        if self.state != "asking":
            return
        self.seq.record_run(on_hdmi, datetime.date.today().isoformat())
        self.reset_run()
        self.state = "ready"
        if not on_hdmi:
            self.app.notify("Adjust the waits in Edit ('escape'), or try once more.", timeout=6)
        self.refresh_view()

    def action_move(self, step: int) -> None:
        if self.state == "ready":
            self.selected = max(0, min(self.selected + step, len(self.seq.steps()) - 1))
            self.note = ""
            self.refresh_view()

    def action_send_one(self) -> None:
        if self.state != "ready" or not self.link:
            return
        step = self.seq.steps()[self.selected]
        self.single_id = self.link.send(step.key.send_message(step.repeats))
        self.note = f"Sending {step.key.name}."
        self.refresh_view()

    def action_switch_off(self) -> None:
        """The off presses, as komorebi sends them at the off time: check the projector goes off."""
        if self.state != "ready" or not self.link or not self.seq.power:
            return
        msg = self.seq.power.key.send_message(0)
        self.single_id = self.link.send(msg)
        if self.seq.off_presses == 2:
            def second() -> None:
                if self.state == "ready" and self.link:
                    self.single_id = self.link.send(msg)
                    self.note = f"Sent {self.seq.power.key.name} the second time."
                    self.refresh_view()
            self.set_timer(self.seq.off_gap_s, second)
        self.note = f"Switching off: {self.seq.off_text}."
        self.refresh_view()

    def action_reconnect(self) -> None:
        if self.state in ("no_link", "lost"):
            self.set_state("connecting")
            self.connect()

    def action_continue(self) -> None:
        if self.state != "ready":
            return
        if self.link:                      # Save does not need the port
            self.link.close()
            self.link = None
        from screens.profiles_screen import SaveScreen
        self.app.push_screen(SaveScreen(self.seq))

    def on_screen_resume(self) -> None:
        """Back from Save without saving: connect again (not on the first show, on_mount does that)."""
        if getattr(self.app, "going_home", False):
            return                         # only passing through on the way to Profiles
        if self.state != "connecting" and not self.link and self.state not in ("no_link", "lost"):
            self.set_state("connecting")
            self.connect()

    def action_back(self) -> None:
        self.stop_timer()
        if self.link:
            self.link.close()
            self.link = None
        self.app.pop_screen()
