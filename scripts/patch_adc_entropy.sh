#!/usr/bin/env bash
# Enable ADC1 in the pinned QMK STM32F103 board configuration.
# Usage: patch_adc_entropy.sh <qmk-firmware-dir> <python-command>

set -euo pipefail

if [ "$#" -ne 2 ]; then
  echo "Usage: $0 <qmk-firmware-dir> <python-command>" >&2
  exit 2
fi

QMK_DIR="$1"
PYTHON_BIN="$2"
MCUCONF="$QMK_DIR/platforms/chibios/boards/STM32_F103_STM32DUINO/configs/mcuconf.h"

"$PYTHON_BIN" - "$MCUCONF" <<'PY'
import re
import sys

path = sys.argv[1]
with open(path, encoding="utf-8") as source:
    config = source.read()

if "#define STM32F103_MCUCONF" not in config:
    raise SystemExit(f"Unexpected STM32F103 board configuration in {path}; refusing to patch")

pattern = re.compile(r"^([ \t]*#define[ \t]+STM32_ADC_USE_ADC1[ \t]+)(TRUE|FALSE)([ \t]*)$", re.MULTILINE)
matches = list(pattern.finditer(config))
if len(matches) != 1:
    raise SystemExit(f"Expected one STM32_ADC_USE_ADC1 definition in {path}; refusing to patch")

if matches[0].group(2) == "FALSE":
    config = pattern.sub(r"\g<1>TRUE\g<3>", config, count=1)
    with open(path, "w", encoding="utf-8", newline="\n") as destination:
        destination.write(config)

print(f"ADC1 enabled in {path}")
PY
