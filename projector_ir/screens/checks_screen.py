"""The Checks screen: the first screen of the tool (SPEC.md, "Checks")."""
from __future__ import annotations

import subprocess

from rich.console import Group
from rich.table import Table
from rich.text import Text
from textual import work
from textual.app import ComposeResult
from textual.binding import Binding
from textual.screen import ModalScreen, Screen
from textual.widgets import RichLog, Static

import checks

DOT = {
    "ok": ("●", "green"),
    "look": ("●", "yellow"),
    "bad": ("●", "red"),
    "none": ("○", "grey50"),
    "checking": ("◌", "grey50"),
}


def header(title: str) -> Table:
    t = Table.grid(expand=True)
    t.add_column(justify="left")
    t.add_column(justify="right")
    t.add_row(Text(" projector_ir", style="bold"), Text(title + " ", style="bold"))
    return t


class ConfirmInstall(ModalScreen[bool]):
    """Asks before running an install command."""

    DEFAULT_CSS = """
    ConfirmInstall { align: center middle; }
    ConfirmInstall > Static { width: 80; height: auto; padding: 1 2; border: round $warning; background: $surface; }
    """
    BINDINGS = [Binding("y", "answer(True)", show=False), Binding("n", "answer(False)", show=False),
                Binding("escape", "answer(False)", show=False)]

    def __init__(self, check: checks.Check):
        super().__init__()
        self.check = check

    def compose(self) -> ComposeResult:
        body = Text()
        body.append(f"Install now: {self.check.name}?\n\n", style="bold")
        body.append("The tool will run:\n")
        for cmd in self.check.install:
            body.append("  " + " ".join(cmd) + "\n", style="cyan")
        body.append("\n")
        body.append("y", style="bold"); body.append(": yes, run it\n")
        body.append("n", style="bold"); body.append(": no")
        yield Static(body)

    def action_answer(self, yes: bool) -> None:
        self.dismiss(yes)


class ChecksScreen(Screen):
    DEFAULT_CSS = """
    ChecksScreen { layout: vertical; }
    #head { background: $panel; height: 1; }
    #table { padding: 1 0 0 0; height: auto; }
    #detail { padding: 0 1; height: auto; }
    #log { height: 12; margin: 1 1 0 1; border: round $panel-lighten-2; display: none; }
    #status { padding: 1 1 0 1; height: auto; }
    #footer { dock: bottom; height: auto; border-top: solid $panel-lighten-2; padding: 0 1; }
    """
    # priority: the keys work whatever widget has focus (the output log scrolls with the mouse)
    BINDINGS = [
        Binding("up", "move(-1)", show=False, priority=True),
        Binding("down", "move(1)", show=False, priority=True),
        Binding("r", "recheck", show=False, priority=True),
        Binding("i", "install", show=False, priority=True),
        Binding("enter", "continue", show=False, priority=True),
        Binding("q", "app.quit", show=False, priority=True),
    ]

    def __init__(self, port_override: str | None = None):
        super().__init__()
        self.port_override = port_override
        self.items = checks.new_checks()
        self.selected = 0
        self.busy = False          # checking or installing: r and i wait
        self.installing = False

    def compose(self) -> ComposeResult:
        yield Static(header("Checks"), id="head")
        yield Static(id="table")
        yield Static(id="detail")
        log = RichLog(id="log", wrap=True, markup=False)
        log.can_focus = False
        yield log
        yield Static(id="status")
        yield Static(id="footer")

    def on_mount(self) -> None:
        self.refresh_view()
        # no run here: on_screen_resume runs on the first show as well

    # ---------- what is shown ----------

    def visible(self) -> list[checks.Check]:
        return [c for c in self.items if c.visible]

    def group_table(self, group: str, rows: list[checks.Check], sel: checks.Check | None) -> Table:
        t = Table(box=None, show_header=True, header_style="grey50", pad_edge=False,
                  padding=(0, 2, 0, 0), expand=False)
        t.add_column(" ", width=2)
        t.add_column(group, width=38)
        t.add_column("found", width=30)
        t.add_column("note", width=20)
        for c in rows:
            dot, colour = DOT[c.state]
            found_style = "bold " + colour if c.state in ("bad", "look") else ("grey50" if c.state in ("none", "checking") else "")
            t.add_row(Text(" " + dot, style=colour), Text(c.name), Text(c.found, style=found_style),
                      Text(c.note, style="grey50"), style="on grey23" if c is sel else None)
        return t

    def refresh_view(self) -> None:
        vis = self.visible()
        self.selected = max(0, min(self.selected, len(vis) - 1))
        sel = vis[self.selected] if vis else None
        groups = [self.group_table(g, [c for c in vis if c.group == g], sel) for g in ("Arduino", "Pico")]
        self.query_one("#table", Static).update(Group(groups[0], Text(""), groups[1]))

        detail = Text()
        if sel and (sel.detail or sel.install):
            detail.append("\n" + sel.name + "\n", style="bold")
            for line in sel.detail:
                detail.append(line + "\n", style="cyan" if line.startswith(("  sudo", "http")) else "")
            for cmd in sel.install:
                detail.append("  " + " ".join(cmd) + "\n", style="cyan")
            if sel.install and not self.busy:
                detail.append("Press 'i' to run this now. The output shows here while it runs.", style="grey50")
        self.query_one("#detail", Static).update(detail)

        blocking = checks.blocking(self.items)
        if self.installing:
            status = Text(" ◌ Installing, see the output above.", style="bold yellow")
        elif any(c.state == "checking" for c in vis):
            status = Text(" ◌ Checking.", style="grey50")
        elif blocking:
            n = len(blocking)
            status = Text(f" ● Not ready: {n} thing{'s' if n > 1 else ''} to fix first.", style="bold red")
        else:
            status = Text(" ● Ready: everything needed is in place.", style="bold green")
        self.query_one("#status", Static).update(status)

        keys = [("up/down", "select a line, its details show under the list")]
        if sel and sel.install and not self.busy:
            keys.append(("i", "install the selected item, asks first"))
        if not self.busy:
            keys.append(("r", "check again, takes a few seconds"))
        if not self.busy and not blocking:
            keys.append(("enter", "continue to Profiles"))
        keys.append(("q", "quit"))
        if self.installing:                # what comes back afterwards, greyed out meanwhile
            keys = [("up/down", "select a line, its details show under the list"),
                    ("r", "check again, takes a few seconds"), ("q", "quit")]
        from screens.profiles_screen import footer_text
        self.query_one("#footer", Static).update(footer_text(keys, working=self.installing))

    def select_first_problem(self) -> None:
        vis = self.visible()
        for n, c in enumerate(vis):
            if c.needed and c.state in ("bad", "look"):
                self.selected = n
                return

    # ---------- work ----------

    @work(thread=True, exclusive=True, group="checks")
    def run_checks(self) -> None:
        self.busy = True
        checks.run_all(self.items, self.port_override, changed=lambda: self.app.call_from_thread(self.refresh_view))
        self.busy = False
        self.app.call_from_thread(self.select_first_problem)
        self.app.call_from_thread(self.refresh_view)

    @work(thread=True, exclusive=True, group="install")
    def run_install(self, check: checks.Check) -> None:
        log = self.query_one("#log", RichLog)
        ok = True
        for cmd in check.install:
            self.app.call_from_thread(log.write, Text("$ " + " ".join(cmd), style="cyan"))
            try:
                p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, bufsize=1)
                for line in p.stdout:
                    self.app.call_from_thread(log.write, line.rstrip("\n"))
                code = p.wait()
            except OSError as e:
                self.app.call_from_thread(log.write, Text(str(e), style="red"))
                code = -1
            if code != 0:
                self.app.call_from_thread(log.write, Text(f"Stopped: the command ended with code {code}.", style="bold red"))
                ok = False
                break
        if ok:
            self.app.call_from_thread(log.write, Text("Done. Checking again.", style="bold green"))
        self.installing = False
        self.busy = False
        self.app.call_from_thread(self.run_checks)

    # ---------- keys ----------

    @property
    def keys_locked(self) -> bool:
        """The app's quit (q, ctrl+q) asks this: no quitting halfway through an install."""
        return self.installing

    def action_move(self, step: int) -> None:
        if self.installing:
            return
        self.selected += step
        self.refresh_view()

    def action_recheck(self) -> None:
        if not self.busy:
            self.run_checks()

    def action_install(self) -> None:
        vis = self.visible()
        sel = vis[self.selected] if vis else None
        if self.busy or not sel or not sel.install:
            return

        def answered(yes: bool | None) -> None:
            if not yes:
                return
            self.busy = self.installing = True
            log = self.query_one("#log", RichLog)
            log.clear()
            log.display = True
            self.refresh_view()
            self.run_install(sel)

        self.app.push_screen(ConfirmInstall(sel), answered)

    def action_continue(self) -> None:
        if self.busy or checks.blocking(self.items):
            return
        from screens.profiles_screen import ProfilesScreen
        self.app.push_screen(ProfilesScreen(self.port_override))

    def on_screen_resume(self) -> None:
        """First show, or back from Profiles: check (again)."""
        import link
        link.close_all()                   # the port check needs a free port
        if not self.busy:
            self.busy = True               # set before the worker starts: no second run
            self.run_checks()
