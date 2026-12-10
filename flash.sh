#!/usr/bin/env bash
# Flash the built firmware onto the DOIO KB16-01 (rev2).
#
# Enter the bootloader by holding the TOP-LEFT key while plugging in USB
# (the Maple bootloader auto-boots the app after a few seconds, so this
# script polls and flashes the instant it appears, so run it FIRST, then plug).
set -euo pipefail
BIN="${1:-$(dirname "$0")/doio_kb16_rev2_orba.bin}"
[ -f "$BIN" ] || { echo "no firmware at $BIN, run build.sh first"; exit 1; }

echo "waiting for bootloader (1eaf:0003)… hold top-left key and plug in now"
for _ in $(seq 1 60); do
  if lsusb -d 1eaf:0003 >/dev/null 2>&1; then
    dfu-util -a 2 -d 1EAF:0003 -D "$BIN"
    echo "flashed. Unplug and replug to boot."
    exit 0
  fi
  sleep 1
done
echo "timed out, try again"; exit 1
