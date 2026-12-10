#!/usr/bin/env bash
# Build the custom DOIO KB16-01 (rev2) firmware from the vendored keymap.
#
# Reproducible: pins QMK to a known commit and builds with SKIP_VERSION=yes
# (no embedded build timestamp), so the output is byte-identical every time:
#   sha256 = see checksums.txt
#
# Requires: arm-none-eabi-gcc, dfu-util (apt), uv (for the qmk CLI).
# Usage: ./build.sh [--life-game | --gif [gif-filename-in-assets/gifs] | --langton-ant]
BIN_NAME="20261210_01_doio_kb16_rev2_orba_USBsuspend_LightOFF.bin"
LARGE_ENCODER_RESOLUTION=4 # 4=1click1input, 2=1click2input : 4 is default
OLED_MODE="lifegame"
# OLED_MODE="gif"
LANGTON_ANT_COUNT=3
GIF_NAME="test-pattern-right-inset-10px-8step-fill.gif"

set -euo pipefail

QMK_PIN="f34bc9a6bc8934ade1b221bda23f5736caa72d73"   # pinned to a known-good QMK master commit1111
QMK_DIR="${QMK_DIR:-$HOME/.cache/orba-qmk/qmk_firmware}"
SCRIPT_DIR="${0%/*}"
if [ "$SCRIPT_DIR" = "$0" ]; then SCRIPT_DIR="."; fi
HERE="$(cd "$SCRIPT_DIR" && pwd)"
PYTHON_BIN="${PYTHON_BIN:-$(command -v python3 || command -v python || printf '%s' '/c/QMK_MSYS/mingw64/bin/python.exe')}"

POSITIONAL_ARGS=()
while [ "$#" -gt 0 ]; do
  case "$1" in
    --life-game)
      OLED_MODE="lifegame"
      shift
      ;;
    --gif)
      OLED_MODE="gif"
      shift
      ;;
    --langton-ant)
      OLED_MODE="langton-ant"
      shift
      ;;
    --*)
      echo "Unknown option: $1" >&2
      echo "Usage: $0 [--life-game | --gif [gif-filename-in-assets/gifs] | --langton-ant]" >&2
      exit 2
      ;;
    *)
      POSITIONAL_ARGS+=("$1")
      shift
      ;;
  esac
done

if [ "${#POSITIONAL_ARGS[@]}" -gt 1 ] || { [ "$OLED_MODE" != "gif" ] && [ "${#POSITIONAL_ARGS[@]}" -gt 0 ]; }; then
  echo "Usage: $0 [--life-game | --gif [gif-filename-in-assets/gifs] | --langton-ant]" >&2
  exit 2
fi
if [ "${#POSITIONAL_ARGS[@]}" -eq 1 ]; then
  GIF_NAME="${POSITIONAL_ARGS[0]}"
fi

if [ "$OLED_MODE" = "langton-ant" ]; then
  if ! [[ "$LANGTON_ANT_COUNT" =~ ^[1-9][0-9]*$ ]] || [ "$LANGTON_ANT_COUNT" -gt 255 ]; then
    echo "LANGTON_ANT_COUNT must be an integer from 1 to 255." >&2
    exit 2
  fi
fi

if [ "$OLED_MODE" = "gif" ]; then
  case "$GIF_NAME" in
    */*|*\\*)
      echo "Pass only a GIF filename located in assets/gifs/." >&2
      exit 2
      ;;
  esac
  GIF_PATH="$HERE/assets/gifs/$GIF_NAME"
  if [ ! -f "$GIF_PATH" ]; then
    echo "GIF not found: $GIF_PATH" >&2
    exit 1
  fi
fi

echo "Binary name       : ${BIN_NAME}"
echo "OLED Display mode : ${OLED_MODE}"
if [ "$OLED_MODE" = "gif" ]; then
  echo "GIF name          : ${GIF_NAME}"
elif [ "$OLED_MODE" = "langton-ant" ]; then
  echo "Langton ants      : ${LANGTON_ANT_COUNT}"
fi
read -p "Hit enter :"

# --- QMK checkout, pinned ---
if [ ! -d "$QMK_DIR/.git" ]; then
  mkdir -p "$(dirname "$QMK_DIR")"
  git init -q "$QMK_DIR"
  git -C "$QMK_DIR" remote add origin https://github.com/qmk/qmk_firmware
fi
if ! git -C "$QMK_DIR" cat-file -e "$QMK_PIN" 2>/dev/null; then
  git -C "$QMK_DIR" fetch --depth 1 origin "$QMK_PIN"
fi
git -C "$QMK_DIR" checkout -q "$QMK_PIN"
git -C "$QMK_DIR" submodule update --init --depth 1 lib/chibios lib/chibios-contrib lib/printf lib/lufa



# Optional encoder-resolution override. Comment out this line to keep QMK defaults.
echo
echo "=== patch apply ==="
echo "= large encoder resolution override: 4=1click1input, 2=1click2input : 4 is default ="
echo "setting large encoder resolution to $LARGE_ENCODER_RESOLUTION"
bash "$HERE/scripts/patch_encoder_resolution.sh" "$QMK_DIR" "$PYTHON_BIN" "$LARGE_ENCODER_RESOLUTION"
if [ "$OLED_MODE" = "lifegame" ]; then
  echo "enabling ADC1 for Life Game random seed"
  bash "$HERE/scripts/patch_adc_entropy.sh" "$QMK_DIR" "$PYTHON_BIN"
fi



# --- qmk CLI (uv-managed) ---
export PATH="$HOME/.local/bin:$HOME/.cargo/bin:$PATH"
if ! command -v qmk >/dev/null 2>&1; then
  if ! command -v uv >/dev/null 2>&1; then
    "$PYTHON_BIN" -m ensurepip --upgrade >/dev/null 2>&1 || true
    "$PYTHON_BIN" -m pip install --disable-pip-version-check --quiet uv
  fi
  uv tool install qmk --with-requirements "$QMK_DIR/requirements.txt"
fi

# --- build the animated OLED asset into C source ---
if [ "$OLED_MODE" = "gif" ]; then
  echo
  echo "=== gif_to_oled.py ==="
  echo "Converting GIF to C source for OLED animation..."
  echo "GIF path: $GIF_PATH"
  echo "Output path: $HERE/keymap/oled_animation.h"
  echo "Frames dir: $HERE/assets/oled_frames"
  "$PYTHON_BIN" "$HERE/scripts/gif_to_oled.py" "$GIF_PATH" "$HERE/keymap/oled_animation.h" --frames-dir "$HERE/assets/oled_frames"
fi

# --- drop in the vendored keymap and build ---
echo
echo "=== build ==="
KM="$QMK_DIR/keyboards/doio/kb16/keymaps/orba"
mkdir -p "$KM"
cp "$HERE"/keymap/{keymap.c,config.h,rules.mk} "$KM/"
if [ "$OLED_MODE" = "gif" ]; then
  cp "$HERE/keymap/oled_animation.h" "$KM/"
fi
if [ "$OLED_MODE" = "langton-ant" ]; then
  make -C "$QMK_DIR" doio/kb16/rev2:orba SKIP_VERSION=yes OLED_MODE="$OLED_MODE" LANGTON_ANT_COUNT="$LANGTON_ANT_COUNT"
else
  make -C "$QMK_DIR" doio/kb16/rev2:orba SKIP_VERSION=yes OLED_MODE="$OLED_MODE"
fi

mkdir -p "$HERE/bin"
cp "$QMK_DIR/doio_kb16_rev2_orba.bin" "$HERE/bin/$BIN_NAME"
echo
sha256sum "$HERE/bin/$BIN_NAME"
echo "expected:"
cat "$HERE/checksums.txt"
