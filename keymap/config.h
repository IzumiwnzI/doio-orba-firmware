// Copyright 2026 (GPL-2.0-or-later)
#pragma once

// -----------------------------------------------------------------------------
// Official QMK configuration
// -----------------------------------------------------------------------------

// Enable QMK's advanced MIDI features (MIDI_ENABLE is set in rules.mk).
#define MIDI_ADVANCED

// Limit RGB Matrix output current so the board can run from a phone's USB-C OTG port.
#undef RGB_MATRIX_MAXIMUM_BRIGHTNESS
#define RGB_MATRIX_MAXIMUM_BRIGHTNESS 150

// Turn off per-key LEDs while USB is suspended.
#define RGB_MATRIX_SLEEP

// Keep the OLED on; brightness is the default level (0-255).
#define OLED_TIMEOUT 0
#define OLED_BRIGHTNESS 0

// 4×読み取りで方向転換時にパルスを取りこぼす場合に使う初期相設定。
// 0x3 (0b11) は停止時にA/B両相Highのノブ向け。感度やクリックあたりの入力数は変えない。
#define ENCODER_DEFAULT_POS 0x3

// Render at most this many dirty OLED blocks in one update pass.
#define OLED_UPDATE_PROCESS_LIMIT 16

// -----------------------------------------------------------------------------
// Official VIA configuration
// -----------------------------------------------------------------------------

// Reserve EEPROM bytes for this keymap's VIA custom configuration.
#define VIA_EEPROM_CUSTOM_CONFIG_SIZE 192

// Expose the firmware configuration version to VIA.
#define VIA_FIRMWARE_VERSION 0x0000000D

// -----------------------------------------------------------------------------
// Orba keymap-specific configuration (not QMK standard options)
// -----------------------------------------------------------------------------

// Legacy/keyboard-specific option; not referenced by this keymap's source.
#define OLED_LOGO_TIMEOUT 0

// OLED and RGB idle behavior implemented in keymap.c.
#define ORBA_OLED_IDLE_TIMEOUT_MS 240000
#define ORBA_RGB_IDLE_TIMEOUT_ENABLED 1
#define ORBA_RGB_IDLE_TIMEOUT_MS 360000

// Long-press threshold for the Orba RGB layer key, implemented in keymap.c.
#define ORBA_RGB_LONG_PRESS_MS 450

// Define the FPS levels to expose (ascending, unique values; up to 8).
#define OLED_ANIMATION_FPS_00 1
#define OLED_ANIMATION_FPS_01 2
#define OLED_ANIMATION_FPS_02 4
#define OLED_ANIMATION_FPS_03 8
#define OLED_ANIMATION_FPS_04 16
// #define OLED_ANIMATION_FPS_05 24
// #define OLED_ANIMATION_FPS_06 30
// #define OLED_ANIMATION_FPS_07 60

// Must match one of the defined levels; used after power-up.
#define OLED_ANIMATION_FPS 1
