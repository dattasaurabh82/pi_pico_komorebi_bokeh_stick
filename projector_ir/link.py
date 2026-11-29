"""Serial link to the Pico: find it, open it, ask the learning program who it is.

The port is only ever opened at 115200. Opening and closing it at 1200 baud
is the signal that reboots a Pico into BOOTSEL, so that speed is never used
here (only build.py uses it, on purpose, to flash).
"""
from __future__ import annotations

import errno
import json
import os
import time
from dataclasses import dataclass

import serial
from serial.tools import list_ports

RASPBERRY_PI_VID = 0x2E8A
BAUD = 115200
HELLO_TIMEOUT_S = 2.0
LEARNING_PROGRAM = "projector_ir learning program"
OLD_PROGRAM_NAMES = ("projector_ir bridge",)   # what version 2 of the learning program said


@dataclass
class PicoPort:
    device: str      # /dev/cu.usbmodem1131101, COM5, /dev/ttyACM0
    product: str     # "Pico 2W", as the board reports itself


def find_picos() -> list[PicoPort]:
    """Every serial port with the Raspberry Pi USB vendor ID."""
    found = []
    for p in list_ports.comports():
        if p.vid == RASPBERRY_PI_VID:
            found.append(PicoPort(p.device, p.product or "Pico"))
    return sorted(found, key=lambda p: p.device)


def port_exists(device: str) -> bool:
    return any(p.device == device for p in list_ports.comports())


@dataclass
class Probe:
    """What opening the port and saying hello found out."""
    opened: bool
    error: str = ""          # "busy", "permission", or the OS message
    program: str = ""        # LEARNING_PROGRAM, or "" when nothing answered
    version: int = 0


def probe(device: str) -> Probe:
    """Open the port, send hello, wait up to 2 s for the learning program."""
    try:
        if os.name == "posix":
            # exclusive: fail instead of sharing the port with another program
            port = serial.Serial(device, BAUD, timeout=0.1, exclusive=True)
        else:
            port = serial.Serial(device, BAUD, timeout=0.1)   # Windows ports are always exclusive
    except serial.SerialException as e:
        no = getattr(e, "errno", None)
        text = str(e).lower()
        if os.name == "nt" and ("access is denied" in text or "permissionerror" in text):
            return Probe(False, "busy")      # Windows says "access denied" for a port in use
        if no == errno.EBUSY or "busy" in text or "exclusively lock" in text:
            return Probe(False, "busy")
        if no == errno.EACCES or "permission" in text:
            return Probe(False, "permission")
        return Probe(False, str(e))
    try:
        port.reset_input_buffer()
        port.write(b'{"c":"hello"}\n')
        end = time.monotonic() + HELLO_TIMEOUT_S
        buf = b""
        while time.monotonic() < end:
            buf += port.read(256)
            while b"\n" in buf:
                line, buf = buf.split(b"\n", 1)
                try:
                    msg = json.loads(line.decode("utf-8", "replace"))
                except ValueError:
                    continue            # komorebi log lines and the like
                if msg.get("t") == "hello" and msg.get("program") in (LEARNING_PROGRAM, *OLD_PROGRAM_NAMES):
                    return Probe(True, program=LEARNING_PROGRAM, version=int(msg.get("version", 0)))
        return Probe(True)
    finally:
        port.close()


_OPEN: set = set()          # every LearningLink that holds the port right now


def close_all() -> None:
    """Lets go of the port, whatever screen opened it. Profiles and Checks call
    this when they show: nothing should hold the port there."""
    for lk in list(_OPEN):
        lk.close()


class LearningLink:
    """An open connection to the learning program, for Record and Replay.

    A reader thread turns every line into a message and hands it to
    on_message(msg, t), t being time.monotonic() when the line arrived.
    That is the clock the space key (power-on) uses too.
    """

    def __init__(self, device: str, on_message, on_closed=lambda reason: None):
        import threading
        self.device = device
        self.on_message = on_message
        self.on_closed = on_closed
        self.port: serial.Serial | None = None
        self._stop = threading.Event()
        self._thread = threading.Thread(target=self._read, daemon=True, name="learning-reader")
        self._next_id = 0

    def open(self) -> Probe:
        """Opens the port and checks that the learning program answers."""
        pr = probe(self.device)            # same rules as the Checks screen
        if not pr.opened or pr.program != LEARNING_PROGRAM:
            return pr
        kwargs = {"exclusive": True} if os.name == "posix" else {}
        self.port = serial.Serial(self.device, BAUD, timeout=0.1, **kwargs)
        self.port.reset_input_buffer()
        _OPEN.add(self)
        self._thread.start()
        return pr

    def _read(self) -> None:
        buf = b""
        reason = "closed"
        while not self._stop.is_set():
            try:
                data = self.port.read(256)
            except (serial.SerialException, OSError):
                reason = "the Pico was unplugged"
                break
            if not data:
                continue
            t = time.monotonic()
            buf += data
            while b"\n" in buf:
                line, buf = buf.split(b"\n", 1)
                try:
                    msg = json.loads(line.decode("utf-8", "replace"))
                except ValueError:
                    continue
                if isinstance(msg, dict):
                    self.on_message(msg, t)
        if not self._stop.is_set():
            self.on_closed(reason)

    def send(self, msg: dict) -> int:
        """Sends one command; returns its id (the Pico answers with "sent" and that id)."""
        self._next_id += 1
        msg = dict(msg, id=self._next_id)
        self.port.write((json.dumps(msg, separators=(",", ":")) + "\n").encode())
        return self._next_id

    def close(self) -> None:
        _OPEN.discard(self)
        self._stop.set()
        if self._thread.is_alive():
            self._thread.join(timeout=1)
        if self.port:
            try:
                self.port.close()
            except (serial.SerialException, OSError):
                pass


def open_learning(port_override: str | None, on_message, on_closed) -> tuple["LearningLink | None", str]:
    """Finds the Pico and opens the learning program on it.
    Returns (link, "") or (None, why): "no_pico", "busy" or "no_program"."""
    device = port_override
    if not device:
        picos = find_picos()
        device = picos[0].device if picos else None
    if not device:
        return None, "no_pico"
    lk = LearningLink(device, on_message, on_closed)
    pr = lk.open()
    if pr.program != LEARNING_PROGRAM:
        return None, "busy" if pr.error == "busy" else "no_program"
    return lk, ""
