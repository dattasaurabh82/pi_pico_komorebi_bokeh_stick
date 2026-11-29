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
BRIDGE_PROGRAM = "projector_ir bridge"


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
    program: str = ""        # BRIDGE_PROGRAM, or "" when nothing answered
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
                if msg.get("t") == "hello" and msg.get("program") == BRIDGE_PROGRAM:
                    return Probe(True, program=BRIDGE_PROGRAM, version=int(msg.get("version", 0)))
        return Probe(True)
    finally:
        port.close()
