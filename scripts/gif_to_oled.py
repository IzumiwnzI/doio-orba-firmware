#!/usr/bin/env python3
"""Convert an animated GIF into a monochrome QMK OLED frame table.

The generated C header is designed for the 128x32 SSD1306 OLED used on the
DOIO KB16 Rev2. Each frame is represented as a page-major 512-byte bitmap in
which each byte stores 8 vertically stacked pixels.
"""

from __future__ import annotations

import argparse
from pathlib import Path

try:
    from PIL import Image, ImageSequence
except ImportError as exc:  # pragma: no cover - handled in build.sh
    raise SystemExit(
        "Pillow is required. Install it with: python -m pip install pillow"
    ) from exc

OLED_WIDTH = 128
OLED_CONTENT_WIDTH = 118
OLED_HEIGHT = 32
OLED_PAGE_BYTES = 128
OLED_PAGE_COUNT = 4
OLED_BYTES_PER_FRAME = OLED_PAGE_BYTES * OLED_PAGE_COUNT


def canonicalize_frame(frame: Image.Image, transparent: bool = True) -> Image.Image:
    if transparent:
        rgba = frame.convert("RGBA")
        canvas = Image.new("RGBA", rgba.size, (0, 0, 0, 255))
        canvas.paste(rgba, mask=rgba.getchannel("A"))
        grayscale = canvas.convert("L")
    else:
        grayscale = frame.convert("L")

    if grayscale.size == (OLED_CONTENT_WIDTH, OLED_HEIGHT):
        canvas = Image.new("L", (OLED_WIDTH, OLED_HEIGHT), 0)
        canvas.paste(grayscale, (0, 0))
        grayscale = canvas
    elif grayscale.size != (OLED_WIDTH, OLED_HEIGHT):
        grayscale = grayscale.resize((OLED_WIDTH, OLED_HEIGHT), Image.Resampling.LANCZOS)
    return grayscale


def frame_to_oled_bytes(frame: Image.Image) -> list[int]:
    grayscale = canonicalize_frame(frame, transparent=False)
    raw: list[int] = []

    for page in range(4):
        page_y = page * 8
        for x in range(OLED_WIDTH):
            byte = 0
            for offset in range(8):
                y = page_y + offset
                if y >= OLED_HEIGHT:
                    continue
                value = grayscale.getpixel((x, y))
                if value >= 128:
                    byte |= 1 << offset
            raw.append(byte)
    return raw


def load_gif(path: Path) -> tuple[list[list[int]], list[int]]:
    with Image.open(path) as src:
        frames: list[list[int]] = []
        delays: list[int] = []
        for frame in ImageSequence.Iterator(src):
            processed = canonicalize_frame(frame, transparent=True)
            frames.append(frame_to_oled_bytes(processed))
            delay_ms = frame.info.get("duration", 100)
            delays.append(int(delay_ms))

    if not frames:
        raise ValueError(f"No frames found in GIF: {path}")
    return frames, delays


def write_frame_binaries(frames: list[list[int]], output_dir: Path) -> list[bytes]:
    output_dir.mkdir(parents=True, exist_ok=True)
    binary_frames: list[bytes] = []

    for index, frame in enumerate(frames):
        frame_path = output_dir / f"{index:04d}.bin"
        frame_path.write_bytes(bytes(frame))
        binary_frame = frame_path.read_bytes()
        if len(binary_frame) != OLED_BYTES_PER_FRAME:
            raise ValueError(f"Invalid frame size in {frame_path}: {len(binary_frame)} bytes")
        binary_frames.append(binary_frame)

    return binary_frames


def write_header(frames: list[bytes], output_path: Path) -> None:
    output_path.parent.mkdir(parents=True, exist_ok=True)
    lines = [
        "#pragma once",
        "#include <stdint.h>",
        "",
        f"#define OLED_GIF_WIDTH {OLED_WIDTH}",
        f"#define OLED_GIF_HEIGHT {OLED_HEIGHT}",
        f"#define OLED_GIF_PAGE_BYTES {OLED_PAGE_BYTES}",
        f"#define OLED_GIF_PAGE_COUNT {OLED_PAGE_COUNT}",
        f"#define OLED_GIF_BYTES_PER_FRAME {OLED_BYTES_PER_FRAME}",
        f"#define OLED_GIF_FRAME_COUNT {len(frames)}",
        "",
    ]
    lines.append(f"static const uint8_t oled_gif_frames[OLED_GIF_FRAME_COUNT][OLED_GIF_PAGE_COUNT][OLED_GIF_PAGE_BYTES] = {{")

    for frame in frames:
        lines.append("    {")
        for page_index in range(OLED_PAGE_COUNT):
            start = page_index * OLED_PAGE_BYTES
            page = frame[start:start + OLED_PAGE_BYTES]
            lines.append("        {")
            for offset in range(0, len(page), 16):
                chunk = page[offset:offset + 16]
                values = ", ".join(f"0x{value:02X}" for value in chunk)
                lines.append(f"            {values},")
            lines.append("        },")
        lines.append("    },")
    lines.append("};")
    lines.append("")

    output_path.write_text("\n".join(lines) + "\n", encoding="utf-8")


def main() -> None:
    parser = argparse.ArgumentParser(description="Convert animated GIF to a QMK OLED frame header.")
    parser.add_argument("input", type=Path, help="Path to the source GIF.")
    parser.add_argument("output", type=Path, help="Path to the generated C header.")
    parser.add_argument(
        "--frames-dir",
        type=Path,
        help="Directory for numbered raw OLED frame files (default: <GIF directory>/oled_frames).",
    )
    args = parser.parse_args()

    frames, _ = load_gif(args.input)
    frames_dir = args.frames_dir or args.input.parent / "oled_frames"
    binary_frames = write_frame_binaries(frames, frames_dir)
    write_header(binary_frames, args.output)
    print(f"Generated {len(frames)} OLED frames to {args.output}")


if __name__ == "__main__":
    main()
