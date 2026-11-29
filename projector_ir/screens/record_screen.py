"""The Record screen (SPEC.md, "Record"): the person switches the projector on
and uses the real remote; every key shows up with its time since power-on."""
from __future__ import annotations

import time

from rich.console import Group
from rich.table import Table
from rich.text import Text
from textual import work
from textual.app import ComposeResult
from textual.binding import Binding
from textual.screen import Screen
from textual.widgets import Static

import link
from recording import Recording, Row
from screens.checks_screen import header


def seconds(t: float) -> str:
    return f"{t:.1f} s"


class RecordScreen(Screen):
    DEFAULT_CSS = """
    RecordScreen { layout: vertical; }
    #head { background: $panel; height: 1; }
    #intro { padding: 1 1 0 1; height: auto; }
    #live { padding: 1 1 0 1; height: auto; }
    #table { padding: 1 0 0 0; height: auto; }
    #status { padding: 1 1 0 1; height: auto; }
    #footer { dock: bottom; height: auto; border-top: solid $panel-lighten-2; padding: 0 1; }
    """
    BINDINGS = [
        Binding("space", "start_or_stop", show=False, priority=True),
        Binding("r", "again", show=False, priority=True),
        Binding("escape", "back", show=False, priority=True),
        Binding("q", "app.quit", show=False, priority=True),
    ]

    def __init__(self, port_override: str | None = None):
        super().__init__()
        self.port_override = port_override
        self.link: link.BridgeLink | None = None
        self.state = "connecting"    # connecting, no_pico, no_program, ready, recording, stopped, lost
        self.problem = ""
        self.rec = Recording()
        self.t0 = 0.0
        self.heard: Row | None = None   # last key heard before the start, as a receiver test
        self.clock = None

    def compose(self) -> ComposeResult:
        yield Static(header("Record"), id="head")
        yield Static(id="intro")
        yield Static(id="live")
        yield Static(id="table")
        yield Static(id="status")
        yield Static(id="footer")

    def on_mount(self) -> None:
        self.rec = Recording(getattr(self.app, "known_names", {}) or {})   # keys known from saved profiles keep their names
        self.refresh_view()
        self.connect()

    def on_unmount(self) -> None:
        if self.link:
            self.link.close()

    # ---------- connection ----------

    @work(thread=True, exclusive=True, group="link")
    def connect(self) -> None:
        if self.link:
            self.link.close()
            self.link = None
        device = self.port_override
        if not device:
            picos = link.find_picos()
            device = picos[0].device if picos else None
        if not device:
            self.app.call_from_thread(self.set_state, "no_pico")
            return
        lk = link.BridgeLink(device,
                             on_message=lambda m, t: self.app.call_from_thread(self.on_message, m, t),
                             on_closed=lambda why: self.app.call_from_thread(self.on_lost, why))
        pr = lk.open()
        if pr.program == link.BRIDGE_PROGRAM and not self.is_current:
            lk.close()                     # left the screen meanwhile: let go of the port
            return
        if pr.program != link.BRIDGE_PROGRAM:
            self.problem = {"busy": "Another program holds the Pico's port, often the Arduino IDE serial monitor. Close it."}.get(
                pr.error, pr.error) if not pr.opened else ""
            self.app.call_from_thread(self.set_state, "no_program")
            return
        self.link = lk
        self.app.call_from_thread(self.set_state, "ready")

    def set_state(self, state: str) -> None:
        self.state = state
        self.refresh_view()

    def on_lost(self, why: str) -> None:
        if self.clock:
            self.clock.stop()
        self.problem = why
        self.set_state("lost")

    def on_message(self, msg: dict, t: float) -> None:
        if msg.get("t") != "rx":
            return
        if self.state == "ready":
            probe = Recording(self.rec.names)
            row = probe.feed(msg, 0.0)
            if row:
                self.heard = row
                self.refresh_view()
        elif self.state == "recording":
            if self.rec.feed(msg, t - self.t0) is not None or msg.get("protocol") == "RAW":
                self.refresh_view()

    # ---------- view ----------

    def rows_table(self) -> Table:
        t = Table(box=None, show_header=True, header_style="grey50", pad_edge=False, padding=(0, 2, 0, 0))
        t.add_column(" ", width=1)
        t.add_column("after power-on", width=16, justify="center")
        t.add_column("key", width=14)
        t.add_column("code", width=24)
        t.add_column("held", width=10, justify="center")
        for r in self.rec.rows:
            held = seconds(r.held_s) if r.held_s else ""
            t.add_row("", seconds(r.t), Text(r.name, style="bold"), Text(r.code_text, style="grey50"), held)
        return t

    def refresh_view(self) -> None:
        intro, live, status = Text(), Text(), Text()
        keys: list[tuple[str, str]] = []
        st = self.state
        if st == "connecting":
            status.append(" ◌ Connecting to the learning program.", style="grey50")
            keys = [("escape", "back to Profiles")]
        elif st == "no_pico":
            status.append(" ● No Pico found. Plug it in, then press 'r'.", style="bold red")
            keys = [("r", "try again"), ("escape", "back to Profiles")]
        elif st == "no_program":
            status.append(" ● The learning program does not answer.", style="bold red")
            intro.append(self.problem + "\n" if self.problem else
                         "Record needs the learning program on the Pico (projector_ir/bridge).\n"
                         "Flashing it from here comes with build step 8. Until then, upload it with the Arduino IDE.\n")
            intro.append("Then press 'r'.", style="grey50")
            keys = [("r", "try again"), ("escape", "back to Profiles")]
        elif st == "lost":
            status.append(f" ● Connection lost: {self.problem}. Plug the Pico back in, then press 'r'.", style="bold red")
            keys = [("r", "connect again"), ("escape", "back to Profiles")]
        elif st == "ready":
            intro.append("1. Switch the projector off at the wall.\n")
            intro.append("2. Press 'space' at the moment you switch it back on.\n")
            intro.append("3. Use the remote as you normally would: Power first, then the keys that pick HDMI.\n")
            intro.append("4. Press 'space' again when the projector shows the test picture \"HDMI OK\".")
            if self.heard:
                live.append(" ● ", style="green")
                live.append("Receiver hears: ")
                live.append(self.heard.code_text, style="bold")
                live.append("  (only a test, not recorded yet)", style="grey50")
            else:
                live.append(" ○ Receiver test: press any key on the remote, it shows here.", style="grey50")
            status.append(" ● Ready to record.", style="bold green")
            keys = [("space", "start: the projector gets power now"), ("escape", "back to Profiles")]
        elif st == "recording":
            now = time.monotonic() - self.t0
            intro.append("Use the remote now: Power first, then the keys that pick HDMI.\n"
                         "Press 'space' again when the projector shows the test picture \"HDMI OK\".")
            status.append(f" ◌ Recording, {seconds(now)} since power-on.", style="bold yellow")
            keys = [("space", "stop: the test picture is on the wall, go to Edit"), ("escape", "back to Profiles, throws this recording away")]
        elif st == "stopped":
            status.append(" ● No keys recorded.", style="bold red")
            intro.append("The receiver heard no key between start and stop. Point the remote at the receiver and try again.",
                         style="grey50")
            keys = [("r", "record again"), ("escape", "back to Profiles")]
        if self.rec.noise and st in ("recording", "stopped"):
            status.append(f"\n   IR noise ignored: {self.rec.noise}", style="grey50")
        keys.append(("q", "quit"))

        self.query_one("#intro", Static).update(intro)
        self.query_one("#live", Static).update(live)
        show_rows = st in ("recording", "stopped") and (self.rec.rows or st == "stopped")
        self.query_one("#table", Static).update(self.rows_table() if show_rows else Text(""))
        self.query_one("#status", Static).update(status)
        foot = Text()
        for n, (k, what) in enumerate(keys):
            foot.append(k, style="bold"); foot.append(": " + what)
            if n < len(keys) - 1:
                foot.append("\n")
        self.query_one("#footer", Static).update(foot)

    # ---------- keys ----------

    def action_start_or_stop(self) -> None:
        """'space' starts a recording, and 'space' again stops it."""
        if self.state == "recording":
            self.action_stop()
        elif self.state == "ready":
            self.action_start()

    def action_start(self) -> None:
        if self.state != "ready":
            return
        self.rec = Recording(self.rec.names)
        self.t0 = time.monotonic()
        self.state = "recording"
        self.clock = self.set_interval(0.1, self.refresh_view)
        self.refresh_view()

    def action_stop(self) -> None:
        if self.state != "recording":
            return
        if self.clock:
            self.clock.stop()
        self.app.last_recording = self.rec
        if not self.rec.rows:
            self.set_state("stopped")             # nothing to edit: offer to record again
            return
        if self.link:                              # Edit opens its own link
            self.link.close()
            self.link = None
        from screens.edit_screen import EditScreen
        from sequence import Sequence
        self.app.switch_screen(EditScreen(Sequence.from_recording(self.rec), self.port_override))

    def action_again(self) -> None:
        if self.state == "stopped":
            self.heard = None
            self.set_state("ready")
        elif self.state in ("no_pico", "no_program", "lost"):
            self.set_state("connecting")
            self.connect()

    def action_back(self) -> None:
        if self.clock:
            self.clock.stop()
        if self.link:
            self.link.close()
            self.link = None
        self.app.pop_screen()
