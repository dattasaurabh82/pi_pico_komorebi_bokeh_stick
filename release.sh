#!/bin/sh
# release.sh: test the firmware and build the release files, one .uf2 per projector.
# Usage and what it does: ./release.sh --help.
# macOS only, like flash.sh. It builds from temporary copies: the repo stays as it is.
set -e

# One .uf2 is built per name. The names are the files in projector_ir/profiles/
# without .json. Edit this list to add or drop a projector.
PROFILES="yg300-aliexpress yg300-kleinanzeigen"

FQBN="rp2040:rp2040:rpipico2w"
REPO="$(cd "$(dirname "$0")" && pwd)"
TESTS="settings_host portal_host schedule_host sky_host"

usage() {
  cat <<'USAGE'
release.sh: test the firmware and build the release files, one .uf2 per projector.

  ./release.sh                  build the release files into release/
  ./release.sh --out <folder>   build them into another folder
  ./release.sh --help           this text

Which projectors: the PROFILES list at the top of this script.

What it does:
  1. Checks that the tools it needs are installed.
  2. Reads the commit. Uncommitted changes give a warning, not a stop.
  3. Runs the four host test sets. A failed one stops here.
  4. Checks that main/page_data.h is what settings_page/ makes now.
  5. Builds main/ once per profile, in a temporary copy with that
     profile's keys in config.h. All builds must work, then the .uf2
     files are copied into the folder.
  6. Prints the SHA-256 lines and the commit for the release notes.

It never uploads, never tags and never edits release_notes.md.
USAGE
}

OUT="$REPO/release"
while [ $# -gt 0 ]; do
  case "$1" in
    -h|--help) usage; exit 0 ;;
    --out)
      [ $# -ge 2 ] && [ -n "$2" ] || { echo "--out needs a folder, for example /tmp/komorebi"; exit 2; }
      OUT="$2"; shift 2 ;;
    *) echo "unknown option: $1 (see --help)"; exit 2 ;;
  esac
done

# ---------- 1. tools ----------
echo "checking the tools"
for t in arduino-cli python3 clang++ shasum; do
  command -v "$t" >/dev/null 2>&1 || { echo "$t not found"; exit 1; }
done

WORK="$(mktemp -d /tmp/komorebi_release.XXXXXX)"
trap 'rm -rf "$WORK"' EXIT
trap 'exit 130' INT
trap 'exit 143' TERM
LOG="$WORK/log"
export PYTHONDONTWRITEBYTECODE=1      # no __pycache__ in the repo

# ---------- 2. the commit ----------
COMMIT="$(git -C "$REPO" rev-parse --short HEAD)" || { echo "cannot read the commit"; exit 1; }
CHANGED="$(git -C "$REPO" status --porcelain -- main settings_page projector_ir/profiles)" || { echo "git status failed"; exit 1; }
if [ -n "$CHANGED" ]; then
  COMMIT="$COMMIT-dirty"
  echo "WARNING: this build is from uncommitted changes. Do not publish it. Changed files:"
  echo "$CHANGED"
fi
echo "commit: $COMMIT"

# ---------- 3. host tests ----------
echo "running the host tests"
for t in $TESTS; do
  if ! "$REPO/tests/$t/run.sh" >"$LOG" 2>&1; then
    cat "$LOG"
    echo "the tests in tests/$t failed: nothing built"
    exit 1
  fi
  echo "  $t: $(tail -n 1 "$LOG")"
done

# ---------- 4. the settings page ----------
echo "checking that main/page_data.h is up to date"
# build.py writes ../main/page_data.h and may write zones.tsv. It runs in a copy,
# so the repo's own files are never touched.
mkdir -p "$WORK/page/main"
cp -R "$REPO/settings_page" "$WORK/page/settings_page"
if ! python3 "$WORK/page/settings_page/build.py" >"$LOG" 2>&1; then
  cat "$LOG"
  echo "settings_page/build.py failed: nothing built"
  exit 1
fi
if ! cmp -s "$WORK/page/main/page_data.h" "$REPO/main/page_data.h"; then
  echo "the page in the firmware is older than settings_page/: run python3 settings_page/build.py, commit, run this again"
  exit 1
fi

# ---------- 5. one build per profile ----------
for p in $PROFILES; do
  if [ ! -f "$REPO/projector_ir/profiles/$p.json" ]; then
    echo "no such profile: $p. These exist:"
    for f in "$REPO"/projector_ir/profiles/*.json; do echo "  $(basename "$f" .json)"; done
    exit 1
  fi
done

mkdir "$WORK/uf2"
for p in $PROFILES; do
  echo "building komorebi_$p.uf2"
  # The sketch folder must keep the name of main.ino.
  COPY="$WORK/$p/main"
  mkdir -p "$COPY"
  (cd "$REPO/main" && tar -cf "$WORK/main.tar" --exclude ./build .)
  tar -xf "$WORK/main.tar" -C "$COPY"
  if ! python3 - "$REPO/projector_ir" "$p" "$COPY/config.h" >"$LOG" 2>&1 <<'EOF'
import json, sys
from pathlib import Path
tool, name, config_h = sys.argv[1:]
sys.path.insert(0, tool)
import config_block, profiles
text = (profiles.FOLDER / f"{name}.json").read_text(encoding="utf-8")
config_block.write(Path(config_h), profiles.from_dict(json.loads(text), name))
EOF
  then
    cat "$LOG"
    echo "could not write profile $p into the copy of config.h: nothing released"
    exit 1
  fi
  # TMPDIR=/tmp: arduino-cli's ctags step trips over macOS's long TMPDIR.
  if ! TMPDIR=/tmp arduino-cli compile --fqbn "$FQBN" --export-binaries "$COPY" >"$LOG" 2>&1; then
    grep -E "error" "$LOG" || tail -20 "$LOG"
    echo "the build for $p failed: nothing released"
    exit 1
  fi
  grep -E "Sketch uses" "$LOG" || true
  UF2="$COPY/build/$(echo "$FQBN" | tr ':' '.')/main.ino.uf2"
  [ -f "$UF2" ] || { echo "the build for $p left no .uf2"; exit 1; }
  cp "$UF2" "$WORK/uf2/komorebi_$p.uf2"
done

mkdir -p "$OUT"
OUT="$(cd "$OUT" && pwd)"
for p in $PROFILES; do cp "$WORK/uf2/komorebi_$p.uf2" "$OUT/"; done
echo "release files are in $OUT"

# ---------- 6. for the release notes ----------
echo "for the release notes:"
echo
echo '```text'
for p in $PROFILES; do (cd "$OUT" && shasum -a 256 "komorebi_$p.uf2"); done
echo '```'
echo
echo "Built from commit \`$COMMIT\`."
