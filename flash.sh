#!/bin/sh
# flash.sh: compile a sketch of this repo for the Pico 2 W and flash it.
# Usage and what it does: ./flash.sh --help, and "Build and flash" in the README.
# macOS only (/dev/cu.usbmodem*, /Volumes). On other systems projector_ir/ flashes.
set -e

FQBN="rp2040:rp2040:rpipico2w"
DRIVE="/Volumes/RP2350"          # the Pico 2 W in BOOTSEL
REPO="$(cd "$(dirname "$0")" && pwd)"

usage() {
  cat <<'USAGE'
flash.sh: compile a sketch for the Pico 2 W and flash it.

  ./flash.sh                                    main/, the piece
  ./flash.sh tests/hdmi_probe                   any sketch folder
  ./flash.sh main --port /dev/cu.usbmodem1101   one Pico out of several

  sketch folder   the folder that holds <name>.ino. Left out: main/.
  --port <port>   which Pico, when more than one is on USB.
  --help          this text.

What it does:
  1. Finds the Pico: the one in BOOTSEL, or the one serial port, or --port.
     More than one port and no --port: it stops and lists them.
  2. Compiles with arduino-cli. A failed build stops here: nothing is
     flashed, an older build is never used.
  3. Restarts the Pico into BOOTSEL (1200 baud touch on its serial port).
     A Pico already in BOOTSEL is taken as it is.
  4. Waits for the RP2350 drive and copies the .uf2 onto it. The Pico
     then restarts with the new program.
USAGE
}

SKETCH=""
PORT=""
while [ $# -gt 0 ]; do
  case "$1" in
    -h|--help) usage; exit 0 ;;
    --port)
      [ $# -ge 2 ] || { echo "--port needs a port, for example /dev/cu.usbmodem1101"; exit 2; }
      PORT="$2"; shift 2 ;;
    -*) echo "unknown option: $1 (see --help)"; exit 2 ;;
    *)
      [ -z "$SKETCH" ] || { echo "one sketch folder only (see --help)"; exit 2; }
      SKETCH="$1"; shift ;;
  esac
done

[ -n "$SKETCH" ] || SKETCH="$REPO/main"
[ -d "$SKETCH" ] || { echo "no such folder: $SKETCH"; exit 1; }
SKETCH="$(cd "$SKETCH" && pwd)"
NAME="$(basename "$SKETCH")"
[ -f "$SKETCH/$NAME.ino" ] || { echo "not a sketch folder: $SKETCH has no $NAME.ino"; exit 1; }
command -v arduino-cli >/dev/null 2>&1 || { echo "arduino-cli not found"; exit 1; }

# ---------- 1. which Pico ----------
BOOTSEL=0
if [ -d "$DRIVE" ]; then
  BOOTSEL=1
  echo "a Pico is in BOOTSEL already ($DRIVE): flashing that one"
else
  if [ -z "$PORT" ]; then
    set -- /dev/cu.usbmodem*
    [ -e "$1" ] || { echo "no Pico on USB and no $DRIVE drive: hold BOOTSEL, replug, run this again"; exit 1; }
    if [ $# -gt 1 ]; then
      echo "more than one USB serial port. Say which Pico with --port:"
      for p in "$@"; do echo "  $p"; done
      exit 1
    fi
    PORT="$1"
  fi
  [ -e "$PORT" ] || { echo "no such port: $PORT"; exit 1; }
fi

# ---------- 2. compile ----------
echo "compiling $NAME ($SKETCH)"
LOG="$(mktemp /tmp/komorebi_flash.XXXXXX)"
trap 'rm -f "$LOG"' EXIT
# TMPDIR=/tmp: arduino-cli's ctags step trips over macOS's long TMPDIR.
if ! TMPDIR=/tmp arduino-cli compile --fqbn "$FQBN" --export-binaries "$SKETCH" >"$LOG" 2>&1; then
  grep -E "error" "$LOG" || tail -20 "$LOG"
  echo "the build failed: nothing flashed"
  exit 1
fi
grep -E "Sketch uses" "$LOG" || true
UF2="$SKETCH/build/$(echo "$FQBN" | tr ':' '.')/$NAME.ino.uf2"
[ -f "$UF2" ] || { echo "the build left no .uf2 at $UF2"; exit 1; }

# ---------- 3. into BOOTSEL ----------
if [ "$BOOTSEL" = 0 ]; then
  echo "restarting the Pico on $PORT into BOOTSEL"
  # arduino-cli's own upload gives up before the drive mounts on macOS, so
  # the touch and the wait are done here.
  python3 - "$PORT" "$DRIVE" <<'EOF'
import os, sys, time, termios, fcntl
port, drive = sys.argv[1], sys.argv[2]
fd = os.open(port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
a = termios.tcgetattr(fd); a[4] = a[5] = termios.B1200; termios.tcsetattr(fd, termios.TCSANOW, a)
try: fcntl.ioctl(fd, 0x8004746b, (0x002).to_bytes(4, 'little'))   # clear DTR
except Exception: pass
os.close(fd)
for i in range(40):
    time.sleep(0.5)
    if os.path.isdir(drive): sys.exit(0)
print(drive + " did not appear: hold BOOTSEL, replug, run this again"); sys.exit(1)
EOF
fi

# ---------- 4. copy ----------
sleep 0.5
cp "$UF2" "$DRIVE/NEW.UF2"
echo "flashed $NAME.ino.uf2 at $(date +%T)"
