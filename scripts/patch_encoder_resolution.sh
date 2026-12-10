#!/usr/bin/env bash
# Override the physical large encoder's resolution in the pinned QMK checkout.
# Usage: patch_encoder_resolution.sh <qmk-firmware-dir> <python-command> <resolution>

set -euo pipefail

if [ "$#" -ne 3 ]; then
  echo "Usage: $0 <qmk-firmware-dir> <python-command> <resolution>" >&2
  exit 2
fi

QMK_DIR="$1"
PYTHON_BIN="$2"
RESOLUTION="$3"
if ! [[ "$RESOLUTION" =~ ^[1-9][0-9]*$ ]]; then
  echo "Resolution must be a positive integer; got: $RESOLUTION" >&2
  exit 2
fi
KEYBOARD_JSON="$QMK_DIR/keyboards/doio/kb16/rev2/keyboard.json"

"$PYTHON_BIN" - "$KEYBOARD_JSON" "$RESOLUTION" <<'PY'
import json
import sys

path = sys.argv[1]
resolution = int(sys.argv[2])
with open(path, encoding="utf-8") as source:
    keyboard = json.load(source)

rotary = keyboard.get("encoder", {}).get("rotary", [])
if len(rotary) < 3 or rotary[2].get("pin_a") != "A3" or rotary[2].get("pin_b") != "A4":
    raise SystemExit(f"Unexpected KB16 rev2 encoder layout in {path}; refusing to patch")

rotary[2]["resolution"] = resolution
with open(path, "w", encoding="utf-8", newline="\n") as destination:
    json.dump(keyboard, destination, indent=4)
    destination.write("\n")

print(f"Patched KB16 rev2 large encoder (index 2, A3/A4): resolution={resolution}")
PY
