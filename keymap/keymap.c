/* Copyright 2022 DOIO
 * Copyright 2022 HorrorTroll <https://github.com/HorrorTroll>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include QMK_KEYBOARD_H
#include <string.h>
#include "color.h"
#ifdef VIA_ENABLE
#include "raw_hid.h"
#endif
#ifdef ORBA_OLED_LIFE_GAME
#include "analog.h"
#endif

// OLED animation
#include "lib/layer_status/layer_status.h"
#if !defined(ORBA_OLED_LIFE_GAME) && !defined(ORBA_OLED_LANGTON_ANT)
#include "oled_animation.h"
#endif

enum layer_names {
    _BASE,
    _FN,
    _FN1,
    _FN2
};

enum custom_keycodes {
    ORBA_LED_CLEAR = QK_KB,
    ORBA_SELECT_LED_00,
    ORBA_SELECT_LED_01,
    ORBA_SELECT_LED_02,
    ORBA_SELECT_LED_03,
    ORBA_SELECT_LED_04,
    ORBA_SELECT_LED_05,
    ORBA_SELECT_LED_06,
    ORBA_SELECT_LED_07,
    ORBA_SELECT_LED_08,
    ORBA_SELECT_LED_09,
    ORBA_SELECT_LED_10,
    ORBA_SELECT_LED_11,
    ORBA_SELECT_LED_12,
    ORBA_SELECT_LED_13,
    ORBA_SELECT_LED_14,
    ORBA_SELECT_LED_15,
    ORBA_COLOR_00,
    ORBA_COLOR_01,
    ORBA_COLOR_02,
    ORBA_COLOR_03,
    ORBA_COLOR_04,
    ORBA_COLOR_05,
    ORBA_COLOR_06,
    ORBA_COLOR_07,
    ORBA_LED_TOGGLE,
    ORBA_SEQUENCE_00,
    ORBA_SEQUENCE_01,
    ORBA_SEQUENCE_02,
    ORBA_SEQUENCE_03,
    ORBA_RGB_LAYER_KEY,
    ORBA_OLED_FPS_DOWN,
    ORBA_OLED_FPS_UP
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
                TO(_BASE), TO(_FN), TO(_FN1), TO(_FN2), MC_2,
                KC_ESC, KC_TAB, KC_BSPC, KC_DEL, C(KC_W),
                KC_LALT, KC_UP, KC_LSFT, KC_LCTL, MS_BTN3,
                KC_LEFT, KC_DOWN, KC_RGHT, KC_ENT
            ),
    [_FN] = LAYOUT(
                TO(_BASE), TO(_FN), TO(_FN1), TO(_FN2), MC_2,
                C(KC_X), C(KC_C), C(KC_V), S(C(KC_V)), C(KC_W),
                C(KC_F), C(KC_H), MC_3, C(KC_T), KC_TRNS,
                C(KC_Z), C(KC_Y), C(KC_SLSH), C(KC_S)
            ),
    [_FN1] = LAYOUT(
                TO(_BASE), TO(_FN), TO(_FN1), TO(_FN2), MC_2,
                KC_NO, KC_NO, KC_NO, KC_H, KC_TRNS,
                KC_LALT, KC_NO, KC_LSFT, KC_LCTL, KC_TRNS,
                C(KC_Z), C(KC_Y), KC_NO, KC_NO
            ),
    [_FN2] = LAYOUT(
                TO(_BASE), TO(_FN), TO(_FN1), TO(_FN2), MC_2,
                KC_F1, KC_F2, KC_F5, KC_F11, C(KC_W),
                KC_F6, KC_F7, KC_F8, KC_NO, KC_TRNS,
                KC_NO, KC_NO, ORBA_OLED_FPS_DOWN, ORBA_OLED_FPS_UP
            ),
};

#ifdef OLED_ENABLE
// Host-pushed OLED text (via raw HID below). 4 lines x 21 chars fits 128x32.
#define OLED_LINES 4
#define OLED_LINE_CHARS 21
#define ORBA_OLED_PAGE_COUNT 4
#define ORBA_OLED_PAGE_BYTES 128
#define ORBA_OLED_FPS_DEFAULT OLED_ANIMATION_FPS
#if !defined(OLED_ANIMATION_FPS_00) && !defined(OLED_ANIMATION_FPS_01) && \
    !defined(OLED_ANIMATION_FPS_02) && !defined(OLED_ANIMATION_FPS_03) && \
    !defined(OLED_ANIMATION_FPS_04) && !defined(OLED_ANIMATION_FPS_05) && \
    !defined(OLED_ANIMATION_FPS_06) && !defined(OLED_ANIMATION_FPS_07)
#    error "Define at least one OLED_ANIMATION_FPS_00 through OLED_ANIMATION_FPS_07"
#endif
#if !((defined(OLED_ANIMATION_FPS_00) && OLED_ANIMATION_FPS == OLED_ANIMATION_FPS_00) || \
     (defined(OLED_ANIMATION_FPS_01) && OLED_ANIMATION_FPS == OLED_ANIMATION_FPS_01) || \
     (defined(OLED_ANIMATION_FPS_02) && OLED_ANIMATION_FPS == OLED_ANIMATION_FPS_02) || \
     (defined(OLED_ANIMATION_FPS_03) && OLED_ANIMATION_FPS == OLED_ANIMATION_FPS_03) || \
     (defined(OLED_ANIMATION_FPS_04) && OLED_ANIMATION_FPS == OLED_ANIMATION_FPS_04) || \
     (defined(OLED_ANIMATION_FPS_05) && OLED_ANIMATION_FPS == OLED_ANIMATION_FPS_05) || \
     (defined(OLED_ANIMATION_FPS_06) && OLED_ANIMATION_FPS == OLED_ANIMATION_FPS_06) || \
     (defined(OLED_ANIMATION_FPS_07) && OLED_ANIMATION_FPS == OLED_ANIMATION_FPS_07))
#    error "OLED_ANIMATION_FPS must match a defined OLED_ANIMATION_FPS_00 through OLED_ANIMATION_FPS_07"
#endif
static const uint8_t orba_oled_fps_levels[] = {
#ifdef OLED_ANIMATION_FPS_00
    OLED_ANIMATION_FPS_00,
#endif
#ifdef OLED_ANIMATION_FPS_01
    OLED_ANIMATION_FPS_01,
#endif
#ifdef OLED_ANIMATION_FPS_02
    OLED_ANIMATION_FPS_02,
#endif
#ifdef OLED_ANIMATION_FPS_03
    OLED_ANIMATION_FPS_03,
#endif
#ifdef OLED_ANIMATION_FPS_04
    OLED_ANIMATION_FPS_04,
#endif
#ifdef OLED_ANIMATION_FPS_05
    OLED_ANIMATION_FPS_05,
#endif
#ifdef OLED_ANIMATION_FPS_06
    OLED_ANIMATION_FPS_06,
#endif
#ifdef OLED_ANIMATION_FPS_07
    OLED_ANIMATION_FPS_07,
#endif
};
#define ORBA_OLED_FPS_LEVEL_COUNT (sizeof(orba_oled_fps_levels) / sizeof(orba_oled_fps_levels[0]))
static char oled_text[OLED_LINES][OLED_LINE_CHARS + 1];
static bool oled_text_active = false;
static bool oled_content_dirty = true;
static uint8_t orba_oled_brightness = OLED_BRIGHTNESS;
static uint8_t orba_oled_animation_fps = ORBA_OLED_FPS_DEFAULT;

static uint8_t orba_oled_fps_level_index(uint8_t fps) {
    uint8_t closest = 0;
    uint8_t closest_distance = UINT8_MAX;
    for (uint8_t i = 0; i < ORBA_OLED_FPS_LEVEL_COUNT; i++) {
        uint8_t level = orba_oled_fps_levels[i];
        uint8_t distance = fps > level ? fps - level : level - fps;
        if (distance < closest_distance) {
            closest = i;
            closest_distance = distance;
        }
    }
    return closest;
}

static uint8_t orba_normalize_oled_fps(uint8_t fps) {
    return orba_oled_fps_levels[orba_oled_fps_level_index(fps)];
}

#if !defined(ORBA_OLED_LIFE_GAME) && !defined(ORBA_OLED_LANGTON_ANT)
static uint8_t oled_frame_index = 0;
#endif

#ifdef ORBA_OLED_LIFE_GAME
static uint32_t life_random_state;

static uint32_t orba_life_random_seed(void) {
    uint32_t seed = timer_read32() ^ 0xA341316Cu;
    (void)analogReadPin(A0);
    for (uint8_t i = 0; i < 16; i++) {
        uint32_t sample = (uint16_t)analogReadPin(A0);
        seed ^= sample + 0x9E3779B9u + (seed << 6) + (seed >> 2);
    }
    return seed == 0 ? 1 : seed;
}

static uint32_t orba_life_random(void) {
    if (life_random_state == 0) {
        life_random_state = orba_life_random_seed();
    }
    life_random_state ^= life_random_state << 13;
    life_random_state ^= life_random_state >> 17;
    life_random_state ^= life_random_state << 5;
    return life_random_state;
}

#define ORBA_LIFE_WIDTH 118
#define ORBA_LIFE_HEIGHT 32
#define ORBA_LIFE_ROW_BYTES ((ORBA_LIFE_WIDTH + 7) / 8)
#define ORBA_LIFE_LAST_BYTE_MASK ((1u << (ORBA_LIFE_WIDTH % 8)) - 1)

static uint8_t life_cells[ORBA_LIFE_HEIGHT][ORBA_LIFE_ROW_BYTES];
static uint8_t life_next_cells[ORBA_LIFE_HEIGHT][ORBA_LIFE_ROW_BYTES];
static uint8_t life_display[ORBA_OLED_PAGE_BYTES];
static uint16_t life_alive_count;
static bool life_initialized;

static bool orba_life_cell(uint8_t x, uint8_t y) {
    return (life_cells[y][x / 8] & (1u << (x % 8))) != 0;
}

static void orba_life_set_cell(uint8_t x, uint8_t y) {
    life_cells[y][x / 8] |= 1u << (x % 8);
}

static void orba_life_initialize(void) {
    for (uint8_t y = 0; y < ORBA_LIFE_HEIGHT; y++) {
        for (uint8_t x = 0; x < ORBA_LIFE_WIDTH; x++) {
            if (orba_life_random() % 100 < 22) {
                orba_life_set_cell(x, y);
                life_alive_count++;
            }
        }
    }
    life_initialized = true;
}

static inline uint8_t orba_life_west(const uint8_t *row, uint8_t byte_index) {
    uint8_t shifted = row[byte_index] << 1;
    if (byte_index == 0) {
        return shifted | ((row[ORBA_LIFE_ROW_BYTES - 1] >> ((ORBA_LIFE_WIDTH - 1) % 8)) & 1u);
    }
    return shifted | (row[byte_index - 1] >> 7);
}

static inline uint8_t orba_life_east(const uint8_t *row, uint8_t byte_index) {
    uint8_t shifted = row[byte_index] >> 1;
    if (byte_index == ORBA_LIFE_ROW_BYTES - 1) {
        return shifted | ((row[0] & 1u) << ((ORBA_LIFE_WIDTH - 1) % 8));
    }
    return shifted | ((row[byte_index + 1] & 1u) << 7);
}

static uint8_t orba_life_popcount(uint8_t value) {
    value -= (value >> 1) & 0x55;
    value = (value & 0x33) + ((value >> 2) & 0x33);
    return (value + (value >> 4)) & 0x0F;
}

static void orba_life_step(void) {
    uint8_t refill_count;
    if (life_alive_count * 100 < ORBA_LIFE_WIDTH * ORBA_LIFE_HEIGHT * 12) {
        refill_count = 8;
    } else if (life_alive_count * 100 < ORBA_LIFE_WIDTH * ORBA_LIFE_HEIGHT * 20) {
        refill_count = 5;
    } else if (life_alive_count * 100 <= ORBA_LIFE_WIDTH * ORBA_LIFE_HEIGHT * 42) {
        refill_count = 2;
    } else {
        refill_count = 0;
    }

    for (uint8_t refill = 0; refill < refill_count; refill++) {
        uint8_t x = orba_life_random() % ORBA_LIFE_WIDTH;
        uint8_t y = orba_life_random() % ORBA_LIFE_HEIGHT;
        if (!orba_life_cell(x, y)) {
            orba_life_set_cell(x, y);
            life_alive_count++;
        }
    }

    uint16_t next_alive_count = 0;
    for (uint8_t y = 0; y < ORBA_LIFE_HEIGHT; y++) {
        uint8_t above = y == 0 ? ORBA_LIFE_HEIGHT - 1 : y - 1;
        uint8_t below = y == ORBA_LIFE_HEIGHT - 1 ? 0 : y + 1;
        for (uint8_t byte_index = 0; byte_index < ORBA_LIFE_ROW_BYTES; byte_index++) {
            uint8_t upper_west = orba_life_west(life_cells[above], byte_index);
            uint8_t upper = life_cells[above][byte_index];
            uint8_t upper_east = orba_life_east(life_cells[above], byte_index);
            uint8_t middle_west = orba_life_west(life_cells[y], byte_index);
            uint8_t middle_east = orba_life_east(life_cells[y], byte_index);
            uint8_t lower_west = orba_life_west(life_cells[below], byte_index);
            uint8_t lower = life_cells[below][byte_index];
            uint8_t lower_east = orba_life_east(life_cells[below], byte_index);
            uint8_t ones = 0;
            uint8_t twos = 0;
            uint8_t fours = 0;
            uint8_t eights = 0;
            uint8_t carry;
            uint8_t neighbor;

#define ORBA_LIFE_ADD_NEIGHBOR(bits) \
            do { \
                carry = ones & (bits); \
                ones ^= (bits); \
                neighbor = twos & carry; \
                twos ^= carry; \
                carry = fours & neighbor; \
                fours ^= neighbor; \
                eights ^= carry; \
            } while (0)
            ORBA_LIFE_ADD_NEIGHBOR(upper_west);
            ORBA_LIFE_ADD_NEIGHBOR(upper);
            ORBA_LIFE_ADD_NEIGHBOR(upper_east);
            ORBA_LIFE_ADD_NEIGHBOR(middle_west);
            ORBA_LIFE_ADD_NEIGHBOR(middle_east);
            ORBA_LIFE_ADD_NEIGHBOR(lower_west);
            ORBA_LIFE_ADD_NEIGHBOR(lower);
            ORBA_LIFE_ADD_NEIGHBOR(lower_east);
#undef ORBA_LIFE_ADD_NEIGHBOR

            uint8_t alive = life_cells[y][byte_index];
            uint8_t next = twos & (uint8_t)~fours & (uint8_t)~eights & (ones | alive);
            if (byte_index == ORBA_LIFE_ROW_BYTES - 1) {
                next &= ORBA_LIFE_LAST_BYTE_MASK;
            }
            life_next_cells[y][byte_index] = next;
            next_alive_count += orba_life_popcount(next);
        }
    }

    memcpy(life_cells, life_next_cells, sizeof(life_cells));
    life_alive_count = next_alive_count;
}

static inline uint64_t orba_life_transpose_tile(uint64_t tile) {
    tile = (tile & 0xAA55AA55AA55AA55ULL) | ((tile & 0x00AA00AA00AA00AAULL) << 7) | ((tile >> 7) & 0x00AA00AA00AA00AAULL);
    tile = (tile & 0xCCCC3333CCCC3333ULL) | ((tile & 0x0000CCCC0000CCCCULL) << 14) | ((tile >> 14) & 0x0000CCCC0000CCCCULL);
    tile = (tile & 0xF0F0F0F00F0F0F0FULL) | ((tile & 0x00000000F0F0F0F0ULL) << 28) | ((tile >> 28) & 0x00000000F0F0F0F0ULL);
    return tile;
}

static void orba_life_render(void) {
    for (uint8_t page = 0; page < ORBA_OLED_PAGE_COUNT; page++) {
        for (uint8_t tile_x = 0; tile_x < ORBA_LIFE_ROW_BYTES; tile_x++) {
            uint64_t tile = 0;
            for (uint8_t bit = 0; bit < 8; bit++) {
                tile |= (uint64_t)life_cells[page * 8 + bit][tile_x] << (bit * 8);
            }
            tile = orba_life_transpose_tile(tile);
            for (uint8_t column = 0; column < 8; column++) {
                life_display[tile_x * 8 + column] = tile >> (column * 8);
            }
        }
        oled_set_cursor(0, page);
        oled_write_raw((const char *)life_display, sizeof(life_display));
    }
}
#elif defined(ORBA_OLED_LANGTON_ANT)
#ifndef ORBA_LANGTON_ANT_COUNT
#define ORBA_LANGTON_ANT_COUNT 1
#endif
#if ORBA_LANGTON_ANT_COUNT < 1 || ORBA_LANGTON_ANT_COUNT > 255
#error "ORBA_LANGTON_ANT_COUNT must be between 1 and 255"
#endif
#define ORBA_ANT_WIDTH 118
#define ORBA_ANT_HEIGHT 32

typedef struct {
    uint8_t x;
    uint8_t y;
    uint8_t direction;
} orba_ant_t;

static uint8_t ant_cells[ORBA_OLED_PAGE_COUNT][ORBA_OLED_PAGE_BYTES];
static uint8_t ant_display[ORBA_OLED_PAGE_COUNT][ORBA_OLED_PAGE_BYTES];
static orba_ant_t ants[ORBA_LANGTON_ANT_COUNT];
static bool ants_initialized;

// A clear display bit represents a white simulation cell, keeping the initial board dark.
static bool orba_ant_cell(uint8_t x, uint8_t y) {
    return (ant_cells[y / 8][x] & (1u << (y % 8))) == 0;
}

static void orba_ant_toggle_cell(uint8_t x, uint8_t y) {
    ant_cells[y / 8][x] ^= 1u << (y % 8);
}

static void orba_ant_initialize(void) {
    for (uint16_t i = 0; i < ORBA_LANGTON_ANT_COUNT; i++) {
        uint16_t cell = ORBA_LANGTON_ANT_COUNT == 1
            ? (ORBA_ANT_HEIGHT / 2) * ORBA_ANT_WIDTH + ORBA_ANT_WIDTH / 2
            : ((uint32_t)i * ORBA_ANT_WIDTH * ORBA_ANT_HEIGHT) / ORBA_LANGTON_ANT_COUNT;
        ants[i].x = cell % ORBA_ANT_WIDTH;
        ants[i].y = cell / ORBA_ANT_WIDTH;
        ants[i].direction = i % 4;
    }
    ants_initialized = true;
}

static void orba_ant_step(void) {
    for (uint16_t i = 0; i < ORBA_LANGTON_ANT_COUNT; i++) {
        orba_ant_t *ant = &ants[i];
        bool was_white = orba_ant_cell(ant->x, ant->y);

        ant->direction = (ant->direction + (was_white ? 1 : 3)) % 4;
        orba_ant_toggle_cell(ant->x, ant->y);

        switch (ant->direction) {
            case 0:
                ant->y = ant->y == 0 ? ORBA_ANT_HEIGHT - 1 : ant->y - 1;
                break;
            case 1:
                ant->x = ant->x == ORBA_ANT_WIDTH - 1 ? 0 : ant->x + 1;
                break;
            case 2:
                ant->y = ant->y == ORBA_ANT_HEIGHT - 1 ? 0 : ant->y + 1;
                break;
            default:
                ant->x = ant->x == 0 ? ORBA_ANT_WIDTH - 1 : ant->x - 1;
                break;
        }
    }
}

static void orba_ant_render(void) {
    memcpy(ant_display, ant_cells, sizeof(ant_display));
    for (uint16_t i = 0; i < ORBA_LANGTON_ANT_COUNT; i++) {
        uint8_t x = ants[i].x;
        uint8_t y = ants[i].y;
        uint8_t mask = 1u << (y % 8);
        if (orba_ant_cell(x, y)) {
            ant_display[y / 8][x] |= mask;
        } else {
            ant_display[y / 8][x] &= ~mask;
        }
    }
    for (uint8_t page = 0; page < ORBA_OLED_PAGE_COUNT; page++) {
        oled_set_cursor(0, page);
        oled_write_raw((const char *)ant_display[page], ORBA_OLED_PAGE_BYTES);
    }
}
#endif

#define OLED_ANIMATION_INTERVAL_MS (1000UL / orba_oled_animation_fps)

bool oled_task_user(void) {
    static uint32_t last_frame_tick = 0;
    uint32_t now = timer_read32();

    if (last_input_activity_elapsed() >= ORBA_OLED_IDLE_TIMEOUT_MS) {
        if (is_oled_on()) oled_off();
        return false;
    }

    if (!is_oled_on()) oled_on();

    if (oled_get_brightness() != orba_oled_brightness) {
        oled_set_brightness(orba_oled_brightness);
    }

    if ((uint32_t)(now - last_frame_tick) >= OLED_ANIMATION_INTERVAL_MS) {
        last_frame_tick = now;

#ifdef ORBA_OLED_LIFE_GAME
        if (!life_initialized) orba_life_initialize();
        orba_life_step();
        orba_life_render();
#elif defined(ORBA_OLED_LANGTON_ANT)
        if (!ants_initialized) orba_ant_initialize();
        orba_ant_step();
        orba_ant_render();
#else
        for (uint8_t page = 0; page < OLED_GIF_PAGE_COUNT; page++) {
            oled_set_cursor(0, page);
            oled_write_raw((const char *)oled_gif_frames[oled_frame_index][page], OLED_GIF_PAGE_BYTES);
        }

        oled_frame_index++;
        if (oled_frame_index >= OLED_GIF_FRAME_COUNT) {
            oled_frame_index = 0;
        }
#endif
    }

    return false;
}
#endif

#ifdef ENCODER_MAP_ENABLE
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [_BASE] = {
        ENCODER_CCW_CW(MC_0, MC_1),
        ENCODER_CCW_CW(C(KC_PGUP), C(KC_PGDN)),
        ENCODER_CCW_CW(MS_WHLU, MS_WHLD)
    },
    [_FN] = {
        ENCODER_CCW_CW(MC_0, MC_1),
        ENCODER_CCW_CW(C(KC_PGUP), C(KC_PGDN)),
        ENCODER_CCW_CW(KC_TRNS, KC_TRNS)
    },
    [_FN1] = {
        ENCODER_CCW_CW(MC_0, MC_1),
        ENCODER_CCW_CW(KC_BSLS, KC_RBRC),
        ENCODER_CCW_CW(MS_WHLU, MS_WHLD)
    },
    [_FN2] = {
        ENCODER_CCW_CW(MC_0, MC_1),
        ENCODER_CCW_CW(C(KC_PGUP), C(KC_PGDN)),
        ENCODER_CCW_CW(KC_TRNS, KC_TRNS)
    },
};
#endif

/* ──────────────────────────────────────────────────────────────────
 * Host-controlled per-key LEDs over the VIA raw-HID channel.
 *
 * Custom VIA channel 0x42 ("Orba"). 32-byte VIA reports:
 *   [0x07, 0x42, 0x01, led, r, g, b]   set one LED override
 *   [0x07, 0x42, 0x02, led]            clear one LED override
 *   [0x07, 0x42, 0x03]                 clear all overrides
 *   [0x07, 0x42, 0x04, n, led,r,g,b, led,r,g,b, ...]  bulk set (n ≤ 7)
 *   [0x08, 0x42, 0x05, led]            get one saved LED (enabled,r,g,b reply)
 *   [0x07, 0x42, 0x30, slot, h, s]     set color-code hue/saturation
 *   [0x07, 0x42, 0x32, slot, v]        set color-code brightness
 *   [0x07, 0x42, 0x10, line, len, chars...]  set OLED line text (len ≤ 21)
 *   [0x07, 0x42, 0x11]                 clear OLED text (back to layer art)
 *
 * Overrides are painted every frame after the active RGB effect, so
 * they coexist with stock effects and with usevia.app's lighting tab.
 * ────────────────────────────────────────────────────────────────── */

#define ORBA_CHANNEL 0x42
#define ORBA_LAYER_COUNT 4
#define ORBA_LAYER_INDICATOR_LED_COUNT 4
#define ORBA_LAYER_INDICATOR_FPS_COUNT 6
#define ORBA_LAYER_LED_NONE UINT8_MAX
#define ORBA_COLOR_COUNT 8
#define ORBA_RGB_KEY_TAP_NONE 0
#define ORBA_RGB_KEY_TAP_LAYER_TOGGLE 1
#define ORBA_RGB_KEY_HOLD_NONE 0
#define ORBA_RGB_KEY_HOLD_MATRIX_TOGGLE 1
#define ORBA_VALUE_RGB_KEY_TAP_ACTION 0x62
#define ORBA_VALUE_RGB_KEY_HOLD_ACTION 0x64

static uint8_t override_rgb[RGB_MATRIX_LED_COUNT][3];
static bool    override_on[RGB_MATRIX_LED_COUNT];
static uint8_t persisted_override_rgb[RGB_MATRIX_LED_COUNT][3];
static bool    persisted_override_on[RGB_MATRIX_LED_COUNT];
static uint8_t persisted_oled_animation_fps = ORBA_OLED_FPS_DEFAULT;
// Migration saves use the decoded working state before persistent snapshots are initialized.
static bool    orba_loading_config;
static bool    orba_rgb_disabled_by_idle;
static bool    orba_rgb_forced_off;
static uint8_t color_codes[ORBA_COLOR_COUNT][3];
static uint8_t orba_rgb_key_tap_action = ORBA_RGB_KEY_TAP_LAYER_TOGGLE;
static uint8_t orba_rgb_key_hold_action = ORBA_RGB_KEY_HOLD_MATRIX_TOGGLE;
static uint32_t orba_rgb_layer_key_pressed_at;
static bool orba_rgb_layer_key_pressed;

static const uint8_t default_layer_led_for_layer[ORBA_LAYER_COUNT][ORBA_LAYER_INDICATOR_LED_COUNT] = {
    {ORBA_LAYER_LED_NONE, ORBA_LAYER_LED_NONE, ORBA_LAYER_LED_NONE, 12},
    {ORBA_LAYER_LED_NONE, ORBA_LAYER_LED_NONE, ORBA_LAYER_LED_NONE, 13},
    {ORBA_LAYER_LED_NONE, ORBA_LAYER_LED_NONE, ORBA_LAYER_LED_NONE, 14},
    {ORBA_LAYER_LED_NONE, ORBA_LAYER_LED_NONE, ORBA_LAYER_LED_NONE, 15},
};
static uint8_t layer_led_for_layer[ORBA_LAYER_COUNT][ORBA_LAYER_INDICATOR_LED_COUNT];
static const uint8_t default_layer_led_color_code_by_fps[ORBA_LAYER_INDICATOR_FPS_COUNT] = {0, 1, 2, 3, 4, 5};
static uint8_t layer_led_color_code_by_fps[ORBA_LAYER_INDICATOR_FPS_COUNT] = {0, 1, 2, 3, 4, 5};
static uint8_t layer_led_brightness = 31;

static void orba_set_layer_indicator_color_codes(uint8_t color_code) {
    for (uint8_t i = 0; i < sizeof(layer_led_color_code_by_fps); i++) {
        layer_led_color_code_by_fps[i] = color_code;
    }
}

static uint8_t orba_apply_brightness(uint8_t channel, uint8_t brightness) {
    return ((uint16_t)channel * brightness + 127) / 255;
}

static void orba_get_layer_indicator_rgb(uint8_t rgb[3]) {
    uint8_t color_code = layer_led_color_code_by_fps[orba_oled_fps_level_index(orba_oled_animation_fps)];
    rgb[0] = orba_apply_brightness(color_codes[color_code][0], layer_led_brightness);
    rgb[1] = orba_apply_brightness(color_codes[color_code][1], layer_led_brightness);
    rgb[2] = orba_apply_brightness(color_codes[color_code][2], layer_led_brightness);
}

#define ORBA_SEQUENCE_COUNT 4
#define ORBA_SEQUENCE_STEPS 4
#define ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE 0x54
#define ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE_2FPS 0x6A
#define ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE_4FPS 0x6B
#define ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE_8FPS 0x6C
#define ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE_16FPS 0x6D
#define ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE_24FPS 0x6E
#define ORBA_VALUE_LAYER_INDICATOR_BRIGHTNESS 0x52
#define ORBA_VALUE_LAYER_INDICATOR_LED_BASE 0x70
#define ORBA_VALUE_OLED_BRIGHTNESS 0x56
#define ORBA_VALUE_OLED_FPS 0x58
#define ORBA_VALUE_OLED_BRIGHTNESS_LABEL 0x5A
#define ORBA_VALUE_OLED_FPS_LABEL 0x5C
#define ORBA_VALUE_LED_RGB_RED_LABEL 0x66
#define ORBA_VALUE_LED_RGB_GREEN_LABEL 0x67
#define ORBA_VALUE_LED_RGB_BLUE_LABEL 0x68
#define ORBA_CONFIG_VERSION 16
#define ORBA_VIA_SYNC_BRIGHTNESS_LABEL 0x01
#define ORBA_VIA_SYNC_FPS_LABEL 0x02
#define ORBA_VIA_SYNC_LED_RGB_LABELS 0x04
static uint8_t orba_via_sync_pending;

enum orba_sequence_choice {
    ORBA_SEQUENCE_NONE = 0,
    ORBA_SEQUENCE_TO_0,
    ORBA_SEQUENCE_TO_1,
    ORBA_SEQUENCE_TO_2,
    ORBA_SEQUENCE_TO_3,
    ORBA_SEQUENCE_LED_CLEAR,
    ORBA_SEQUENCE_SELECT_LED_00,
    ORBA_SEQUENCE_SELECT_LED_15 = ORBA_SEQUENCE_SELECT_LED_00 + 15,
    ORBA_SEQUENCE_COLOR_00,
    ORBA_SEQUENCE_COLOR_07 = ORBA_SEQUENCE_COLOR_00 + 7,
    ORBA_SEQUENCE_LED_TOGGLE,
    ORBA_SEQUENCE_KC_A,
    ORBA_SEQUENCE_KC_B,
    ORBA_SEQUENCE_KC_C,
    ORBA_SEQUENCE_KC_1,
    ORBA_SEQUENCE_KC_ENTER,
    ORBA_SEQUENCE_KC_ESCAPE,
    ORBA_SEQUENCE_KC_TAB,
    ORBA_SEQUENCE_KC_BACKSPACE,
    ORBA_SEQUENCE_KC_SPACE,
    ORBA_SEQUENCE_KC_LEFT,
    ORBA_SEQUENCE_KC_RIGHT,
    ORBA_SEQUENCE_KC_UP,
    ORBA_SEQUENCE_KC_DOWN,
};

enum orba_sequence_action {
    ORBA_ACTION_NONE,
    ORBA_ACTION_LAYER,
    ORBA_ACTION_SELECT_LED,
    ORBA_ACTION_APPLY_COLOR,
    ORBA_ACTION_TOGGLE_LED,
    ORBA_ACTION_CLEAR_LEDS,
    ORBA_ACTION_TAP_KEYCODE
};

typedef struct {
    uint8_t action;
    uint8_t argument;
    uint8_t keycode_hi;
    uint8_t keycode_lo;
} orba_sequence_step_t;

static uint8_t selected_led;
static orba_sequence_step_t sequences[ORBA_SEQUENCE_COUNT][ORBA_SEQUENCE_STEPS];
static uint8_t sequence_depth;

#define ORBA_RGB_FROM_HEX(hex) { (uint8_t)((hex) >> 16), (uint8_t)((hex) >> 8), (uint8_t)(hex) }
static const uint8_t default_color_codes[ORBA_COLOR_COUNT][3] = {
    ORBA_RGB_FROM_HEX(0xC0FFEE), // coffee
    ORBA_RGB_FROM_HEX(0xFFFF00), // yellow
    ORBA_RGB_FROM_HEX(0xFF3904), // orange
    ORBA_RGB_FROM_HEX(0xFF0000), // Red
    ORBA_RGB_FROM_HEX(0x4E00FF), // purple
    ORBA_RGB_FROM_HEX(0x0000FF), // Blue
    ORBA_RGB_FROM_HEX(0x008080), // Teal
    ORBA_RGB_FROM_HEX(0x00FF00), // Green
};
#undef ORBA_RGB_FROM_HEX

#define ORBA_CONFIG_V1_SIZE 65
#define ORBA_CONFIG_V2_SIZE 89
#define ORBA_CONFIG_V3_SIZE 153
#define ORBA_CONFIG_V4_SIZE 153
#define ORBA_CONFIG_V5_SIZE 157
#define ORBA_CONFIG_V6_SIZE 157
#define ORBA_CONFIG_V7_SIZE 158
#define ORBA_CONFIG_V8_SIZE 158
#define ORBA_CONFIG_COLOR_OFFSET (1 + RGB_MATRIX_LED_COUNT * 4)
#define ORBA_CONFIG_SEQUENCE_OFFSET (ORBA_CONFIG_COLOR_OFFSET + ORBA_COLOR_COUNT * 3)
#define ORBA_CONFIG_LAYER_INDICATOR_OFFSET (ORBA_CONFIG_SEQUENCE_OFFSET + sizeof(sequences))
#define ORBA_CONFIG_LAYER_INDICATOR_LED_OFFSET (ORBA_CONFIG_LAYER_INDICATOR_OFFSET + 2)
#define ORBA_CONFIG_OLED_FPS_OFFSET (ORBA_CONFIG_LAYER_INDICATOR_LED_OFFSET + ORBA_LAYER_COUNT * ORBA_LAYER_INDICATOR_LED_COUNT)
#define ORBA_CONFIG_OLED_BRIGHTNESS_OFFSET (ORBA_CONFIG_OLED_FPS_OFFSET + 1)
#define ORBA_CONFIG_RGB_KEY_TAP_ACTION_OFFSET (ORBA_CONFIG_OLED_BRIGHTNESS_OFFSET + 1)
#define ORBA_CONFIG_RGB_KEY_HOLD_ACTION_OFFSET (ORBA_CONFIG_RGB_KEY_TAP_ACTION_OFFSET + 1)
#define ORBA_CONFIG_LAYER_INDICATOR_COLOR_CODES_OFFSET (ORBA_CONFIG_RGB_KEY_HOLD_ACTION_OFFSET + 1)
#define ORBA_CONFIG_V15_SIZE (ORBA_CONFIG_LAYER_INDICATOR_COLOR_CODES_OFFSET + 4)
#define ORBA_CONFIG_SIZE (ORBA_CONFIG_LAYER_INDICATOR_COLOR_CODES_OFFSET + ORBA_LAYER_INDICATOR_FPS_COUNT)

static void orba_save_led_config(void) {
#ifdef VIA_ENABLE
    uint8_t config[ORBA_CONFIG_SIZE] = {ORBA_CONFIG_VERSION};
    const uint8_t (*led_rgb)[3] = orba_loading_config ? override_rgb : persisted_override_rgb;
    const bool *led_on = orba_loading_config ? override_on : persisted_override_on;
    for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
        uint8_t offset = 1 + led * 4;
        config[offset]     = led_rgb[led][0];
        config[offset + 1] = led_rgb[led][1];
        config[offset + 2] = led_rgb[led][2];
        config[offset + 3] = led_on[led];
    }
    memcpy(&config[ORBA_CONFIG_COLOR_OFFSET], color_codes, sizeof(color_codes));
    memcpy(&config[ORBA_CONFIG_SEQUENCE_OFFSET], sequences, sizeof(sequences));
    config[ORBA_CONFIG_LAYER_INDICATOR_OFFSET + 1] = layer_led_brightness;
    memcpy(&config[ORBA_CONFIG_LAYER_INDICATOR_LED_OFFSET], layer_led_for_layer, sizeof(layer_led_for_layer));
    config[ORBA_CONFIG_OLED_FPS_OFFSET] = orba_loading_config ? orba_oled_animation_fps : persisted_oled_animation_fps;
    config[ORBA_CONFIG_OLED_BRIGHTNESS_OFFSET] = orba_oled_brightness;
    config[ORBA_CONFIG_RGB_KEY_TAP_ACTION_OFFSET] = orba_rgb_key_tap_action;
    config[ORBA_CONFIG_RGB_KEY_HOLD_ACTION_OFFSET] = orba_rgb_key_hold_action;
    memcpy(&config[ORBA_CONFIG_LAYER_INDICATOR_COLOR_CODES_OFFSET], layer_led_color_code_by_fps, sizeof(layer_led_color_code_by_fps));
    via_update_custom_config(config, 0, sizeof(config));
#endif
}

static uint8_t orba_sequence_choice_from_keycode(uint16_t keycode) {
    if (keycode >= QK_TO && keycode <= QK_TO_MAX) {
        uint8_t layer = QK_TO_GET_LAYER(keycode);
        return layer < 4 ? ORBA_SEQUENCE_TO_0 + layer : ORBA_SEQUENCE_NONE;
    }
    if (keycode == ORBA_LED_CLEAR) return ORBA_SEQUENCE_LED_CLEAR;
    if (keycode >= ORBA_SELECT_LED_00 && keycode <= ORBA_SELECT_LED_15) return ORBA_SEQUENCE_SELECT_LED_00 + keycode - ORBA_SELECT_LED_00;
    if (keycode >= ORBA_COLOR_00 && keycode <= ORBA_COLOR_07) return ORBA_SEQUENCE_COLOR_00 + keycode - ORBA_COLOR_00;
    if (keycode == ORBA_LED_TOGGLE) return ORBA_SEQUENCE_LED_TOGGLE;
    if (keycode == KC_A) return ORBA_SEQUENCE_KC_A;
    if (keycode == KC_B) return ORBA_SEQUENCE_KC_B;
    if (keycode == KC_C) return ORBA_SEQUENCE_KC_C;
    if (keycode == KC_1) return ORBA_SEQUENCE_KC_1;
    if (keycode == KC_ENTER) return ORBA_SEQUENCE_KC_ENTER;
    if (keycode == KC_ESCAPE) return ORBA_SEQUENCE_KC_ESCAPE;
    if (keycode == KC_TAB) return ORBA_SEQUENCE_KC_TAB;
    if (keycode == KC_BACKSPACE) return ORBA_SEQUENCE_KC_BACKSPACE;
    if (keycode == KC_SPACE) return ORBA_SEQUENCE_KC_SPACE;
    if (keycode == KC_LEFT) return ORBA_SEQUENCE_KC_LEFT;
    if (keycode == KC_RIGHT) return ORBA_SEQUENCE_KC_RIGHT;
    if (keycode == KC_UP) return ORBA_SEQUENCE_KC_UP;
    if (keycode == KC_DOWN) return ORBA_SEQUENCE_KC_DOWN;
    return ORBA_SEQUENCE_NONE;
}

static uint8_t orba_sequence_choice_from_legacy(const orba_sequence_step_t *step) {
    switch (step->action) {
        case ORBA_ACTION_LAYER:
            return step->argument < 4 ? ORBA_SEQUENCE_TO_0 + step->argument : ORBA_SEQUENCE_NONE;
        case ORBA_ACTION_SELECT_LED:
            return step->argument < RGB_MATRIX_LED_COUNT ? ORBA_SEQUENCE_SELECT_LED_00 + step->argument : ORBA_SEQUENCE_NONE;
        case ORBA_ACTION_APPLY_COLOR:
            return step->argument < ORBA_COLOR_COUNT ? ORBA_SEQUENCE_COLOR_00 + step->argument : ORBA_SEQUENCE_NONE;
        case ORBA_ACTION_TOGGLE_LED:
            return ORBA_SEQUENCE_LED_TOGGLE;
        case ORBA_ACTION_CLEAR_LEDS:
            return ORBA_SEQUENCE_LED_CLEAR;
        case ORBA_ACTION_TAP_KEYCODE:
            return orba_sequence_choice_from_keycode(((uint16_t)step->keycode_hi << 8) | step->keycode_lo);
        default:
            return ORBA_SEQUENCE_NONE;
    }
}

static void orba_load_led_config(void) {
#ifdef VIA_ENABLE
    orba_loading_config = true;
    uint8_t version = 0;
    bool valid = via_read_custom_config(&version, 0, 1) == 1;
    if (valid) memcpy(layer_led_for_layer, default_layer_led_for_layer, sizeof(layer_led_for_layer));

    if (valid && version == 1) {
        uint8_t old_config[ORBA_CONFIG_V1_SIZE];
        valid = via_read_custom_config(old_config, 0, sizeof(old_config)) == sizeof(old_config);
        if (valid) {
            for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
                uint8_t offset = 1 + led * 4;
                override_rgb[led][0] = old_config[offset];
                override_rgb[led][1] = old_config[offset + 1];
                override_rgb[led][2] = old_config[offset + 2];
                override_on[led]     = old_config[offset + 3] != 0;
            }
        }
        memcpy(color_codes, default_color_codes, sizeof(color_codes));
        if (valid) orba_save_led_config();
    } else if (valid && version == 2) {
        uint8_t old_config[ORBA_CONFIG_V2_SIZE];
        valid = via_read_custom_config(old_config, 0, sizeof(old_config)) == sizeof(old_config);
        if (valid) {
            for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
                uint8_t offset = 1 + led * 4;
                override_rgb[led][0] = old_config[offset];
                override_rgb[led][1] = old_config[offset + 1];
                override_rgb[led][2] = old_config[offset + 2];
                override_on[led]     = old_config[offset + 3] != 0;
            }
            memcpy(color_codes, &old_config[ORBA_CONFIG_COLOR_OFFSET], sizeof(color_codes));
            memset(sequences, 0, sizeof(sequences));
            orba_save_led_config();
        }
    } else if (valid && version == 3) {
        uint8_t old_config[ORBA_CONFIG_V3_SIZE];
        valid = via_read_custom_config(old_config, 0, sizeof(old_config)) == sizeof(old_config);
        if (valid) {
            for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
                uint8_t offset = 1 + led * 4;
                override_rgb[led][0] = old_config[offset];
                override_rgb[led][1] = old_config[offset + 1];
                override_rgb[led][2] = old_config[offset + 2];
                override_on[led]     = old_config[offset + 3] != 0;
            }
            memcpy(color_codes, &old_config[ORBA_CONFIG_COLOR_OFFSET], sizeof(color_codes));

            uint8_t old_sequence_offset = ORBA_CONFIG_SEQUENCE_OFFSET;
            for (uint8_t sequence = 0; sequence < ORBA_SEQUENCE_COUNT; sequence++) {
                for (uint8_t step = 0; step < ORBA_SEQUENCE_STEPS; step++) {
                    uint8_t offset = old_sequence_offset + (sequence * ORBA_SEQUENCE_STEPS + step) * 4;
                    uint8_t action = old_config[offset];
                    uint8_t argument = old_config[offset + 1];
                    uint16_t keycode = ((uint16_t)old_config[offset + 2] << 8) | old_config[offset + 3];

                    switch (action) {
                        case ORBA_ACTION_LAYER:
                            keycode = QK_TO | (argument & 0x1F);
                            break;
                        case ORBA_ACTION_SELECT_LED:
                            keycode = argument < RGB_MATRIX_LED_COUNT ? ORBA_SELECT_LED_00 + argument : KC_NO;
                            break;
                        case ORBA_ACTION_APPLY_COLOR:
                            keycode = argument < ORBA_COLOR_COUNT ? ORBA_COLOR_00 + argument : KC_NO;
                            break;
                        case ORBA_ACTION_TOGGLE_LED:
                            keycode = ORBA_LED_TOGGLE;
                            break;
                        case ORBA_ACTION_CLEAR_LEDS:
                            keycode = ORBA_LED_CLEAR;
                            break;
                        case ORBA_ACTION_TAP_KEYCODE:
                            break;
                        default:
                            keycode = KC_NO;
                            break;
                    }

                    sequences[sequence][step].action = ORBA_ACTION_NONE;
                    sequences[sequence][step].argument = 0;
                    sequences[sequence][step].keycode_hi = keycode >> 8;
                    sequences[sequence][step].keycode_lo = keycode & 0xFF;
                }
            }
            orba_save_led_config();
        }
    } else if (valid && version == 3) {
        uint8_t old_config[ORBA_CONFIG_V3_SIZE];
        valid = via_read_custom_config(old_config, 0, sizeof(old_config)) == sizeof(old_config);
        if (valid) {
            for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
                uint8_t offset = 1 + led * 4;
                override_rgb[led][0] = old_config[offset];
                override_rgb[led][1] = old_config[offset + 1];
                override_rgb[led][2] = old_config[offset + 2];
                override_on[led]     = old_config[offset + 3] != 0;
            }
            memcpy(color_codes, &old_config[ORBA_CONFIG_COLOR_OFFSET], sizeof(color_codes));
            for (uint8_t sequence = 0; sequence < ORBA_SEQUENCE_COUNT; sequence++) {
                for (uint8_t step = 0; step < ORBA_SEQUENCE_STEPS; step++) {
                    uint8_t offset = ORBA_CONFIG_SEQUENCE_OFFSET + (sequence * ORBA_SEQUENCE_STEPS + step) * sizeof(orba_sequence_step_t);
                    orba_sequence_step_t old_step;
                    memcpy(&old_step, &old_config[offset], sizeof(old_step));
                    sequences[sequence][step].action = orba_sequence_choice_from_legacy(&old_step);
                    sequences[sequence][step].argument = 0;
                    sequences[sequence][step].keycode_hi = 0;
                    sequences[sequence][step].keycode_lo = 0;
                }
            }
            orba_save_led_config();
        }
    } else if (valid && version == 4) {
        uint8_t old_config[ORBA_CONFIG_V4_SIZE];
        valid = via_read_custom_config(old_config, 0, sizeof(old_config)) == sizeof(old_config);
        if (valid) {
            for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
                uint8_t offset = 1 + led * 4;
                override_rgb[led][0] = old_config[offset];
                override_rgb[led][1] = old_config[offset + 1];
                override_rgb[led][2] = old_config[offset + 2];
                override_on[led]     = old_config[offset + 3] != 0;
            }
            memcpy(color_codes, &old_config[ORBA_CONFIG_COLOR_OFFSET], sizeof(color_codes));
            memcpy(sequences, &old_config[ORBA_CONFIG_SEQUENCE_OFFSET], sizeof(sequences));
            orba_save_led_config();
        }
    } else if (valid && (version == ORBA_CONFIG_VERSION || version == 15 || version == 14 || version == 12 || version == 11 || version == 10 || version == 9)) {
        uint8_t config[ORBA_CONFIG_SIZE] = {0};
        uint8_t config_size = version == ORBA_CONFIG_VERSION ? ORBA_CONFIG_SIZE : ORBA_CONFIG_V15_SIZE;
        valid = via_read_custom_config(config, 0, config_size) == config_size;
        if (valid) {
            for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
                uint8_t offset = 1 + led * 4;
                override_rgb[led][0] = config[offset];
                override_rgb[led][1] = config[offset + 1];
                override_rgb[led][2] = config[offset + 2];
                override_on[led]     = config[offset + 3] != 0;
            }
            memcpy(color_codes, &config[ORBA_CONFIG_COLOR_OFFSET], sizeof(color_codes));
            memcpy(sequences, &config[ORBA_CONFIG_SEQUENCE_OFFSET], sizeof(sequences));
            memcpy(layer_led_for_layer, &config[ORBA_CONFIG_LAYER_INDICATOR_LED_OFFSET], sizeof(layer_led_for_layer));
            uint8_t old_layer_led_color_code = config[ORBA_CONFIG_LAYER_INDICATOR_OFFSET];
            if (old_layer_led_color_code >= ORBA_COLOR_COUNT) old_layer_led_color_code = 0;
            layer_led_brightness = config[ORBA_CONFIG_LAYER_INDICATOR_OFFSET + 1];
            if (version == ORBA_CONFIG_VERSION || version == 15) {
                memcpy(layer_led_color_code_by_fps, default_layer_led_color_code_by_fps, sizeof(layer_led_color_code_by_fps));
                uint8_t saved_fps_count = version == ORBA_CONFIG_VERSION ? ORBA_LAYER_INDICATOR_FPS_COUNT : 4;
                memcpy(layer_led_color_code_by_fps, &config[ORBA_CONFIG_LAYER_INDICATOR_COLOR_CODES_OFFSET], saved_fps_count);
                for (uint8_t i = 0; i < sizeof(layer_led_color_code_by_fps); i++) {
                    if (layer_led_color_code_by_fps[i] >= ORBA_COLOR_COUNT) {
                        layer_led_color_code_by_fps[i] = default_layer_led_color_code_by_fps[i];
                    }
                }
            } else {
                orba_set_layer_indicator_color_codes(old_layer_led_color_code);
            }
            orba_oled_brightness = config[ORBA_CONFIG_OLED_BRIGHTNESS_OFFSET];
            orba_oled_animation_fps = config[ORBA_CONFIG_OLED_FPS_OFFSET];
            if (version == 9) {
                // Version 9 stored tenths of an FPS; round before snapping to a supported level.
                orba_oled_animation_fps = (orba_oled_animation_fps + 5) / 10;
            }
            orba_oled_animation_fps = orba_normalize_oled_fps(orba_oled_animation_fps);
            orba_rgb_key_tap_action = config[ORBA_CONFIG_RGB_KEY_TAP_ACTION_OFFSET];
            if (orba_rgb_key_tap_action > ORBA_RGB_KEY_TAP_LAYER_TOGGLE) {
                orba_rgb_key_tap_action = ORBA_RGB_KEY_TAP_LAYER_TOGGLE;
            }
            orba_rgb_key_hold_action = config[ORBA_CONFIG_RGB_KEY_HOLD_ACTION_OFFSET];
            if (orba_rgb_key_hold_action > ORBA_RGB_KEY_HOLD_MATRIX_TOGGLE) {
                orba_rgb_key_hold_action = ORBA_RGB_KEY_HOLD_MATRIX_TOGGLE;
            }
            if (version != ORBA_CONFIG_VERSION) orba_save_led_config();
        }
    } else if (valid && version == 8) {
        uint8_t old_config[ORBA_CONFIG_V8_SIZE];
        valid = via_read_custom_config(old_config, 0, sizeof(old_config)) == sizeof(old_config);
        if (valid) {
            for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
                uint8_t offset = 1 + led * 4;
                override_rgb[led][0] = old_config[offset];
                override_rgb[led][1] = old_config[offset + 1];
                override_rgb[led][2] = old_config[offset + 2];
                override_on[led]     = old_config[offset + 3] != 0;
            }
            memcpy(color_codes, &old_config[ORBA_CONFIG_COLOR_OFFSET], sizeof(color_codes));
            memcpy(sequences, &old_config[ORBA_CONFIG_SEQUENCE_OFFSET], sizeof(sequences));
            memcpy(layer_led_for_layer, default_layer_led_for_layer, sizeof(layer_led_for_layer));
            uint8_t old_layer_led_color_code = old_config[ORBA_CONFIG_LAYER_INDICATOR_OFFSET];
            if (old_layer_led_color_code >= ORBA_COLOR_COUNT) old_layer_led_color_code = 0;
            orba_set_layer_indicator_color_codes(old_layer_led_color_code);
            layer_led_brightness = old_config[ORBA_CONFIG_LAYER_INDICATOR_OFFSET + 1];
            orba_oled_brightness = old_config[ORBA_CONFIG_OLED_BRIGHTNESS_OFFSET];
            orba_oled_animation_fps = orba_normalize_oled_fps((old_config[ORBA_CONFIG_OLED_FPS_OFFSET] + 5) / 10);
            orba_rgb_key_tap_action = ORBA_RGB_KEY_TAP_LAYER_TOGGLE;
            orba_rgb_key_hold_action = ORBA_RGB_KEY_HOLD_MATRIX_TOGGLE;
            orba_save_led_config();
        }
    } else if (valid && version == 7) {
        uint8_t old_config[ORBA_CONFIG_V7_SIZE];
        valid = via_read_custom_config(old_config, 0, sizeof(old_config)) == sizeof(old_config);
        if (valid) {
            for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
                uint8_t offset = 1 + led * 4;
                override_rgb[led][0] = old_config[offset];
                override_rgb[led][1] = old_config[offset + 1];
                override_rgb[led][2] = old_config[offset + 2];
                override_on[led]     = old_config[offset + 3] != 0;
            }
            memcpy(color_codes, &old_config[ORBA_CONFIG_COLOR_OFFSET], sizeof(color_codes));
            memcpy(sequences, &old_config[ORBA_CONFIG_SEQUENCE_OFFSET], sizeof(sequences));
            memcpy(layer_led_for_layer, default_layer_led_for_layer, sizeof(layer_led_for_layer));
            uint8_t old_layer_led_color_code = old_config[ORBA_CONFIG_LAYER_INDICATOR_OFFSET];
            if (old_layer_led_color_code >= ORBA_COLOR_COUNT) old_layer_led_color_code = 0;
            orba_set_layer_indicator_color_codes(old_layer_led_color_code);
            layer_led_brightness = old_config[ORBA_CONFIG_LAYER_INDICATOR_OFFSET + 1];
            orba_oled_brightness = old_config[ORBA_CONFIG_OLED_BRIGHTNESS_OFFSET];
            orba_oled_animation_fps = ORBA_OLED_FPS_DEFAULT;
            orba_save_led_config();
        }
    } else if (valid && version == 6) {
        uint8_t old_config[ORBA_CONFIG_V6_SIZE];
        valid = via_read_custom_config(old_config, 0, sizeof(old_config)) == sizeof(old_config);
        if (valid) {
            for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
                uint8_t offset = 1 + led * 4;
                override_rgb[led][0] = old_config[offset];
                override_rgb[led][1] = old_config[offset + 1];
                override_rgb[led][2] = old_config[offset + 2];
                override_on[led]     = old_config[offset + 3] != 0;
            }
            memcpy(color_codes, &old_config[ORBA_CONFIG_COLOR_OFFSET], sizeof(color_codes));
            memcpy(sequences, &old_config[ORBA_CONFIG_SEQUENCE_OFFSET], sizeof(sequences));
            memcpy(layer_led_for_layer, default_layer_led_for_layer, sizeof(layer_led_for_layer));
            uint8_t old_layer_led_color_code = old_config[ORBA_CONFIG_LAYER_INDICATOR_OFFSET];
            if (old_layer_led_color_code >= ORBA_COLOR_COUNT) old_layer_led_color_code = 0;
            orba_set_layer_indicator_color_codes(old_layer_led_color_code);
            layer_led_brightness = old_config[ORBA_CONFIG_LAYER_INDICATOR_OFFSET + 1];
            orba_oled_brightness = OLED_BRIGHTNESS;
            orba_save_led_config();
        }
    } else if (valid && version == 5) {
        uint8_t old_config[ORBA_CONFIG_V5_SIZE];
        valid = via_read_custom_config(old_config, 0, sizeof(old_config)) == sizeof(old_config);
        if (valid) {
            for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
                uint8_t offset = 1 + led * 4;
                override_rgb[led][0] = old_config[offset];
                override_rgb[led][1] = old_config[offset + 1];
                override_rgb[led][2] = old_config[offset + 2];
                override_on[led]     = old_config[offset + 3] != 0;
            }
            memcpy(color_codes, &old_config[ORBA_CONFIG_COLOR_OFFSET], sizeof(color_codes));
            memcpy(sequences, &old_config[ORBA_CONFIG_SEQUENCE_OFFSET], sizeof(sequences));

            uint8_t old_indicator_rgb[3];
            memcpy(old_indicator_rgb, &old_config[ORBA_CONFIG_LAYER_INDICATOR_OFFSET], sizeof(old_indicator_rgb));
            uint32_t closest_distance = UINT32_MAX;
            uint8_t old_layer_led_color_code = 0;
            for (uint8_t color_code = 0; color_code < ORBA_COLOR_COUNT; color_code++) {
                int16_t red_delta = (int16_t)old_indicator_rgb[0] - color_codes[color_code][0];
                int16_t green_delta = (int16_t)old_indicator_rgb[1] - color_codes[color_code][1];
                int16_t blue_delta = (int16_t)old_indicator_rgb[2] - color_codes[color_code][2];
                uint32_t distance = red_delta * red_delta + green_delta * green_delta + blue_delta * blue_delta;
                if (distance < closest_distance) {
                    closest_distance = distance;
                    old_layer_led_color_code = color_code;
                }
            }
            orba_set_layer_indicator_color_codes(old_layer_led_color_code);
            layer_led_brightness = old_config[ORBA_CONFIG_LAYER_INDICATOR_OFFSET + 3];
            orba_save_led_config();
        }
    } else {
        valid = false;
    }

    if (!valid) {
        memset(override_rgb, 0, sizeof(override_rgb));
        memset(override_on, 0, sizeof(override_on));
        memcpy(color_codes, default_color_codes, sizeof(color_codes));
        memset(sequences, 0, sizeof(sequences));
        memcpy(layer_led_for_layer, default_layer_led_for_layer, sizeof(layer_led_for_layer));
        memcpy(layer_led_color_code_by_fps, default_layer_led_color_code_by_fps, sizeof(layer_led_color_code_by_fps));
        layer_led_brightness = 31;
        orba_oled_brightness = OLED_BRIGHTNESS;
        orba_oled_animation_fps = ORBA_OLED_FPS_DEFAULT;
        orba_save_led_config();
    }

    memcpy(persisted_override_rgb, override_rgb, sizeof(persisted_override_rgb));
    memcpy(persisted_override_on, override_on, sizeof(persisted_override_on));
    persisted_oled_animation_fps = orba_oled_animation_fps;
    orba_loading_config = false;

    for (uint8_t led = 0; led < RGB_MATRIX_LED_COUNT; led++) {
        if (override_on[led] && !rgb_matrix_is_enabled()) {
            rgb_matrix_enable_noeeprom();
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(0, 0, 0);
            break;
        }
    }
#endif
}

static void orba_set_led(uint8_t led, uint8_t r, uint8_t g, uint8_t b) {
    if (led < RGB_MATRIX_LED_COUNT) {
        override_on[led]     = true;
        override_rgb[led][0] = r;
        override_rgb[led][1] = g;
        override_rgb[led][2] = b;
        // If lighting is "off", overrides would never render, so
        // wake the matrix with a black background (runtime only, not saved).
        if (!rgb_matrix_is_enabled()) {
            rgb_matrix_enable_noeeprom();
            rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
            rgb_matrix_sethsv_noeeprom(0, 0, 0);
        }
    }
}

static void orba_persist_led_override(uint8_t led) {
    if (led >= RGB_MATRIX_LED_COUNT) return;

    memcpy(persisted_override_rgb[led], override_rgb[led], sizeof(override_rgb[led]));
    persisted_override_on[led] = override_on[led];
}

static void orba_set_persisted_led(uint8_t led, uint8_t r, uint8_t g, uint8_t b) {
    orba_set_led(led, r, g, b);
    orba_persist_led_override(led);
}

static void orba_clear_all_leds_runtime(void) {
    memset(override_on, 0, sizeof(override_on));
    rgb_matrix_reload_from_eeprom();
}

static void orba_clear_all_leds(void) {
    memset(override_on, 0, sizeof(override_on));
    memset(persisted_override_on, 0, sizeof(persisted_override_on));
    orba_save_led_config();
    rgb_matrix_reload_from_eeprom();  // restore saved lighting (incl. off-state)
}

static void orba_toggle_led(uint8_t led) {
    if (led >= RGB_MATRIX_LED_COUNT) return;

    if (override_on[led]) {
        override_on[led] = false;
        return;
    }

    override_on[led] = true;
    if (!rgb_matrix_is_enabled()) {
        rgb_matrix_enable_noeeprom();
        rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
        rgb_matrix_sethsv_noeeprom(0, 0, 0);
    }
}

static void orba_set_led_value(uint8_t led, uint8_t value_id, uint8_t value) {
    if (led >= RGB_MATRIX_LED_COUNT) return;

    switch (value_id) {
        case 0x20:
            override_rgb[led][0] = value;
            persisted_override_rgb[led][0] = value;
            break;
        case 0x21:
            override_rgb[led][1] = value;
            persisted_override_rgb[led][1] = value;
            break;
        case 0x22:
            override_rgb[led][2] = value;
            persisted_override_rgb[led][2] = value;
            break;
        case 0x23:
            override_on[led] = value != 0;
            persisted_override_on[led] = override_on[led];
            if (!override_on[led]) return;
            break;
        default:
            return;
    }

    override_on[led] = true;
    persisted_override_on[led] = true;
    if (!rgb_matrix_is_enabled()) {
        rgb_matrix_enable_noeeprom();
        rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
        rgb_matrix_sethsv_noeeprom(0, 0, 0);
    }
}

static void orba_apply_color_code(uint8_t color_code) {
    if (selected_led >= RGB_MATRIX_LED_COUNT || color_code >= ORBA_COLOR_COUNT) return;

    orba_set_led(selected_led, color_codes[color_code][0], color_codes[color_code][1], color_codes[color_code][2]);
}

static void orba_run_sequence(uint8_t sequence);

static void orba_execute_sequence_keycode(uint16_t keycode) {
    if (keycode == KC_NO) return;

    if (keycode >= QK_TO && keycode <= QK_TO_MAX) {
        uint8_t layer = QK_TO_GET_LAYER(keycode);
        if (layer < sizeof(keymaps) / sizeof(keymaps[0])) layer_move(layer);
        return;
    }

    if (keycode == ORBA_LED_CLEAR) {
        orba_clear_all_leds_runtime();
        return;
    }
    if (keycode >= ORBA_SELECT_LED_00 && keycode <= ORBA_SELECT_LED_15) {
        selected_led = keycode - ORBA_SELECT_LED_00;
        return;
    }
    if (keycode >= ORBA_COLOR_00 && keycode <= ORBA_COLOR_07) {
        orba_apply_color_code(keycode - ORBA_COLOR_00);
        return;
    }
    if (keycode == ORBA_LED_TOGGLE) {
        orba_toggle_led(selected_led);
        return;
    }
    if (keycode >= ORBA_SEQUENCE_00 && keycode <= ORBA_SEQUENCE_03) {
        if (sequence_depth < ORBA_SEQUENCE_COUNT) {
            sequence_depth++;
            orba_run_sequence(keycode - ORBA_SEQUENCE_00);
            sequence_depth--;
        }
        return;
    }

    if (keycode <= QK_BASIC_MAX || (keycode >= QK_MODS && keycode <= QK_MODS_MAX)) {
        tap_code16(keycode);
    }
}

static uint16_t orba_sequence_choice_to_keycode(uint8_t choice) {
    if (choice >= ORBA_SEQUENCE_TO_0 && choice <= ORBA_SEQUENCE_TO_3) {
        return QK_TO | (choice - ORBA_SEQUENCE_TO_0);
    }
    if (choice == ORBA_SEQUENCE_LED_CLEAR) return ORBA_LED_CLEAR;
    if (choice >= ORBA_SEQUENCE_SELECT_LED_00 && choice <= ORBA_SEQUENCE_SELECT_LED_15) {
        return ORBA_SELECT_LED_00 + choice - ORBA_SEQUENCE_SELECT_LED_00;
    }
    if (choice >= ORBA_SEQUENCE_COLOR_00 && choice <= ORBA_SEQUENCE_COLOR_07) {
        return ORBA_COLOR_00 + choice - ORBA_SEQUENCE_COLOR_00;
    }
    if (choice == ORBA_SEQUENCE_LED_TOGGLE) return ORBA_LED_TOGGLE;
    if (choice == ORBA_SEQUENCE_KC_A) return KC_A;
    if (choice == ORBA_SEQUENCE_KC_B) return KC_B;
    if (choice == ORBA_SEQUENCE_KC_C) return KC_C;
    if (choice == ORBA_SEQUENCE_KC_1) return KC_1;
    if (choice == ORBA_SEQUENCE_KC_ENTER) return KC_ENTER;
    if (choice == ORBA_SEQUENCE_KC_ESCAPE) return KC_ESCAPE;
    if (choice == ORBA_SEQUENCE_KC_TAB) return KC_TAB;
    if (choice == ORBA_SEQUENCE_KC_BACKSPACE) return KC_BACKSPACE;
    if (choice == ORBA_SEQUENCE_KC_SPACE) return KC_SPACE;
    if (choice == ORBA_SEQUENCE_KC_LEFT) return KC_LEFT;
    if (choice == ORBA_SEQUENCE_KC_RIGHT) return KC_RIGHT;
    if (choice == ORBA_SEQUENCE_KC_UP) return KC_UP;
    if (choice == ORBA_SEQUENCE_KC_DOWN) return KC_DOWN;
    return KC_NO;
}

static void orba_run_sequence(uint8_t sequence) {
    if (sequence >= ORBA_SEQUENCE_COUNT) return;

    if (sequence_depth == 0) sequence_depth = 1;

    for (uint8_t step = 0; step < ORBA_SEQUENCE_STEPS; step++) {
        orba_sequence_step_t *command = &sequences[sequence][step];
        if (command->action != ORBA_SEQUENCE_NONE) {
            uint16_t keycode = orba_sequence_choice_to_keycode(command->action);
            orba_execute_sequence_keycode(keycode);
            continue;
        }

        // Keep sequences recorded by firmware v3 working until they are edited.
        switch (command->action) {
            case ORBA_ACTION_NONE:
                break;
            case ORBA_ACTION_LAYER:
                if (command->argument < sizeof(keymaps) / sizeof(keymaps[0])) {
                    layer_move(command->argument);
                }
                break;
            case ORBA_ACTION_SELECT_LED:
                if (command->argument < RGB_MATRIX_LED_COUNT) {
                    selected_led = command->argument;
                }
                break;
            case ORBA_ACTION_APPLY_COLOR:
                orba_apply_color_code(command->argument);
                break;
            case ORBA_ACTION_TOGGLE_LED:
                orba_toggle_led(selected_led);
                break;
            case ORBA_ACTION_CLEAR_LEDS:
                orba_clear_all_leds_runtime();
                break;
            case ORBA_ACTION_TAP_KEYCODE: {
                uint16_t keycode = ((uint16_t)command->keycode_hi << 8) | command->keycode_lo;
                if (keycode != KC_NO && !(keycode >= QK_KB && keycode <= QK_KB_MAX)) {
                    tap_code16(keycode);
                }
                break;
            }
        }
    }

    if (sequence_depth == 1) sequence_depth = 0;
}

static hsv_t orba_rgb_to_hsv(const uint8_t rgb[3]) {
    uint8_t max_value = rgb[0] > rgb[1] ? rgb[0] : rgb[1];
    if (rgb[2] > max_value) max_value = rgb[2];
    uint8_t min_value = rgb[0] < rgb[1] ? rgb[0] : rgb[1];
    if (rgb[2] < min_value) min_value = rgb[2];
    uint8_t delta = max_value - min_value;

    hsv_t hsv = {.h = 0, .s = 0, .v = max_value};
    if (max_value == 0 || delta == 0) return hsv;

    hsv.s = ((uint16_t)delta * 255) / max_value;
    int16_t hue;
    if (max_value == rgb[0]) {
        hue = 43 * ((int16_t)rgb[1] - rgb[2]) / delta;
    } else if (max_value == rgb[1]) {
        hue = 85 + 43 * ((int16_t)rgb[2] - rgb[0]) / delta;
    } else {
        hue = 170 + 43 * ((int16_t)rgb[0] - rgb[1]) / delta;
    }
    if (hue < 0) hue += 255;
    hsv.h = (uint8_t)hue;
    return hsv;
}

static void orba_set_color_code_hs(uint8_t color_code, uint8_t hue, uint8_t sat) {
    if (color_code >= ORBA_COLOR_COUNT) return;

    hsv_t hsv = orba_rgb_to_hsv(color_codes[color_code]);
    hsv.h     = hue;
    hsv.s     = sat;
    rgb_t rgb = hsv_to_rgb_nocie(hsv);
    color_codes[color_code][0] = rgb.r;
    color_codes[color_code][1] = rgb.g;
    color_codes[color_code][2] = rgb.b;
}

static void orba_set_color_code_value(uint8_t color_code, uint8_t value) {
    if (color_code >= ORBA_COLOR_COUNT) return;

    hsv_t hsv = orba_rgb_to_hsv(color_codes[color_code]);
    hsv.v     = value;
    rgb_t rgb = hsv_to_rgb_nocie(hsv);
    color_codes[color_code][0] = rgb.r;
    color_codes[color_code][1] = rgb.g;
    color_codes[color_code][2] = rgb.b;
}

static void orba_set_layer_indicator_color_code(uint8_t fps_index, uint8_t color_code) {
    if (fps_index >= sizeof(layer_led_color_code_by_fps) || color_code >= ORBA_COLOR_COUNT) return;

    layer_led_color_code_by_fps[fps_index] = color_code;
    orba_save_led_config();
}

static bool orba_layer_indicator_fps_index(uint8_t value_id, uint8_t *fps_index) {
    switch (value_id) {
        case ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE: *fps_index = 0; return true;
        case ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE_2FPS: *fps_index = 1; return true;
        case ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE_4FPS: *fps_index = 2; return true;
        case ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE_8FPS: *fps_index = 3; return true;
        case ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE_16FPS: *fps_index = 4; return true;
        case ORBA_VALUE_LAYER_INDICATOR_COLOR_CODE_24FPS: *fps_index = 5; return true;
        default: return false;
    }
}

static void orba_set_layer_indicator_led(uint8_t slot, uint8_t selection) {
    if (slot >= ORBA_LAYER_COUNT * ORBA_LAYER_INDICATOR_LED_COUNT || selection > RGB_MATRIX_LED_COUNT) return;

    uint8_t layer = slot / ORBA_LAYER_INDICATOR_LED_COUNT;
    uint8_t led_index = slot % ORBA_LAYER_INDICATOR_LED_COUNT;
    layer_led_for_layer[layer][led_index] = selection == 0 ? ORBA_LAYER_LED_NONE : selection - 1;
    orba_save_led_config();
}

static void orba_set_layer_indicator_brightness(uint8_t brightness) {
    layer_led_brightness = brightness;
    orba_save_led_config();
}

static void orba_set_oled_brightness(uint8_t brightness) {
    orba_oled_brightness = brightness;
    oled_set_brightness(brightness);
    orba_save_led_config();
#ifdef VIA_ENABLE
    orba_via_sync_pending |= ORBA_VIA_SYNC_BRIGHTNESS_LABEL;
#endif
}

static void orba_set_oled_animation_fps(uint8_t fps) {
    if (fps != orba_normalize_oled_fps(fps)) return;

    orba_oled_animation_fps = fps;
#ifdef VIA_ENABLE
    orba_via_sync_pending |= ORBA_VIA_SYNC_FPS_LABEL;
#endif
}

static void orba_set_persisted_oled_animation_fps(uint8_t fps) {
    if (fps != orba_normalize_oled_fps(fps)) return;

    orba_set_oled_animation_fps(fps);
    persisted_oled_animation_fps = fps;
    orba_save_led_config();
}

static void orba_write_via_label(uint8_t *data, uint8_t length, const char *text) {
    if (length <= 3) return;

    uint8_t available = length - 3;
    uint8_t index = 0;
    while (index + 1 < available && text[index] != '\0') {
        data[3 + index] = text[index];
        index++;
    }
    data[3 + index] = '\0';
}

static void orba_write_led_rgb_label(uint8_t *data, uint8_t length, uint8_t channel) {
    uint8_t led = data[3];
    if (led >= RGB_MATRIX_LED_COUNT) return;

    uint8_t value = override_rgb[led][channel];
    char label[4];
    uint8_t index = 0;
    if (value >= 100) label[index++] = '0' + value / 100;
    if (value >= 10) label[index++] = '0' + (value / 10) % 10;
    label[index++] = '0' + value % 10;
    label[index] = '\0';

    // Keep the LED index in data[3] so the response still echoes the request.
    uint8_t available = length > 4 ? length - 4 : 0;
    index = 0;
    while (index + 1 < available && label[index] != '\0') {
        data[4 + index] = label[index];
        index++;
    }
    if (available > 0) data[4 + index] = '\0';
}

static void orba_write_oled_brightness_label(uint8_t *data, uint8_t length) {
    char label[4];
    uint8_t value = orba_oled_brightness;
    uint8_t index = 0;

    if (value >= 100) label[index++] = '0' + value / 100;
    if (value >= 10) label[index++] = '0' + (value / 10) % 10;
    label[index++] = '0' + value % 10;
    label[index] = '\0';
    orba_write_via_label(data, length, label);
}

static void orba_write_oled_fps_label(uint8_t *data, uint8_t length) {
    char label[10];
    uint8_t value = orba_oled_animation_fps;
    uint8_t index = 0;

    if (value >= 10) {
        label[index++] = '0' + value / 10;
        label[index++] = '0' + value % 10;
    } else {
        label[index++] = '0' + value;
    }
    label[index++] = ' ';
    label[index++] = 'F';
    label[index++] = 'P';
    label[index++] = 'S';
    label[index] = '\0';
    orba_write_via_label(data, length, label);
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
#ifdef OLED_ENABLE
    if (record->event.pressed) {
        if (keycode == ORBA_OLED_FPS_UP) {
            uint8_t level = orba_oled_fps_level_index(orba_oled_animation_fps);
            if (level + 1 < ORBA_OLED_FPS_LEVEL_COUNT) orba_set_oled_animation_fps(orba_oled_fps_levels[level + 1]);
            return false;
        }
        if (keycode == ORBA_OLED_FPS_DOWN) {
            uint8_t level = orba_oled_fps_level_index(orba_oled_animation_fps);
            if (level > 0) orba_set_oled_animation_fps(orba_oled_fps_levels[level - 1]);
            return false;
        }
    }
#endif

#ifdef RGB_MATRIX_ENABLE
    if (record->event.pressed && !rgb_matrix_is_enabled() && (orba_rgb_disabled_by_idle || orba_rgb_forced_off)) {
        orba_rgb_disabled_by_idle = false;
        orba_rgb_forced_off = false;
        rgb_matrix_enable_noeeprom();
    }
#endif

    if (keycode == ORBA_RGB_LAYER_KEY) {
        if (record->event.pressed) {
            orba_rgb_layer_key_pressed_at = timer_read32();
            orba_rgb_layer_key_pressed = true;
            return false;
        }

        if (orba_rgb_layer_key_pressed) {
            orba_rgb_layer_key_pressed = false;
            if ((uint32_t)(timer_read32() - orba_rgb_layer_key_pressed_at) >= ORBA_RGB_LONG_PRESS_MS) {
#ifdef RGB_MATRIX_ENABLE
                if (orba_rgb_key_hold_action == ORBA_RGB_KEY_HOLD_MATRIX_TOGGLE) {
                    if (orba_rgb_forced_off) {
                        orba_rgb_forced_off = false;
                        orba_rgb_disabled_by_idle = false;
                        rgb_matrix_enable_noeeprom();
                    } else {
                        rgb_matrix_disable_noeeprom();
                        orba_rgb_forced_off = true;
                        orba_rgb_disabled_by_idle = false;
                    }
                }
#endif
            } else if (orba_rgb_key_tap_action == ORBA_RGB_KEY_TAP_LAYER_TOGGLE) {
                if (get_highest_layer(layer_state) == _FN2) {
                    layer_move(_BASE);
                } else {
                    layer_move(_FN2);
                }
            }
        }
        return false;
    }

    if (!record->event.pressed) return true;

    if (keycode == ORBA_LED_CLEAR) {
        orba_clear_all_leds_runtime();
        return false;
    }

    if (keycode >= ORBA_SELECT_LED_00 && keycode <= ORBA_SELECT_LED_15) {
        selected_led = keycode - ORBA_SELECT_LED_00;
        return false;
    }

    if (keycode >= ORBA_COLOR_00 && keycode <= ORBA_COLOR_07) {
        orba_apply_color_code(keycode - ORBA_COLOR_00);
        return false;
    }

    if (keycode == ORBA_LED_TOGGLE) {
        orba_toggle_led(selected_led);
        return false;
    }

    if (keycode >= ORBA_SEQUENCE_00 && keycode <= ORBA_SEQUENCE_03) {
        orba_run_sequence(keycode - ORBA_SEQUENCE_00);
        return false;
    }

    return true;
}

bool rgb_matrix_indicators_user(void) {
    for (uint8_t i = 0; i < RGB_MATRIX_LED_COUNT; i++) {
        rgb_matrix_set_color(i, 0, 0, 0);
        if (override_on[i]) {
            rgb_matrix_set_color(i, override_rgb[i][0], override_rgb[i][1], override_rgb[i][2]);
        }
    }

    uint8_t current_layer = get_highest_layer(layer_state);
    if (current_layer < ORBA_LAYER_COUNT) {
        uint8_t layer_rgb[3];
        orba_get_layer_indicator_rgb(layer_rgb);
        for (uint8_t i = 0; i < ORBA_LAYER_INDICATOR_LED_COUNT; i++) {
            uint8_t led = layer_led_for_layer[current_layer][i];
            if (led != ORBA_LAYER_LED_NONE && led < RGB_MATRIX_LED_COUNT) {
                rgb_matrix_set_color(led, layer_rgb[0], layer_rgb[1], layer_rgb[2]);
            }
        }
    }
    return true;
}

#ifdef VIA_ENABLE
void via_custom_value_command_kb(uint8_t *data, uint8_t length) {
    // data = [command_id, channel_id, value_id, value_data...]
    uint8_t *command_id = &(data[0]);
    uint8_t *channel_id = &(data[1]);

    if (length < 3 || *channel_id != ORBA_CHANNEL) {
        *command_id = id_unhandled;
        return;
    }

    if (*command_id == id_custom_set_value) {
        uint8_t  value_id = data[2];
        uint8_t *d        = &(data[3]);
        uint8_t fps_index;
        if (orba_layer_indicator_fps_index(value_id, &fps_index)) {
            if (length < 6 || d[2] >= ORBA_COLOR_COUNT) {
                *command_id = id_unhandled;
                return;
            }
            orba_set_layer_indicator_color_code(fps_index, d[2]);
            return;
        }
        if (value_id >= ORBA_VALUE_LAYER_INDICATOR_LED_BASE &&
            value_id < ORBA_VALUE_LAYER_INDICATOR_LED_BASE + ORBA_LAYER_COUNT * ORBA_LAYER_INDICATOR_LED_COUNT) {
            if (length < 6 || d[2] > RGB_MATRIX_LED_COUNT) {
                *command_id = id_unhandled;
                return;
            }
            orba_set_layer_indicator_led(value_id - ORBA_VALUE_LAYER_INDICATOR_LED_BASE, d[2]);
            return;
        }
        switch (value_id) {
            case 0x01:
                if (length < 7) {
                    *command_id = id_unhandled;
                    break;
                }
                orba_set_persisted_led(d[0], d[1], d[2], d[3]);
                orba_save_led_config();
                break;
            case 0x02:
                if (length < 4) {
                    *command_id = id_unhandled;
                    break;
                }
                if (d[0] < RGB_MATRIX_LED_COUNT) {
                    override_on[d[0]] = false;
                    persisted_override_on[d[0]] = false;
                    orba_save_led_config();
                }
                break;
            case 0x03:
                orba_clear_all_leds();
                break;
            case 0x04: {
                if (length < 4) break;
                uint8_t n = d[0];
                if (n > 7) n = 7;
                if (length < 4 + n * 4) break;
                for (uint8_t i = 0; i < n; i++) {
                    uint8_t *e = &(d[1 + i * 4]);
                    orba_set_persisted_led(e[0], e[1], e[2], e[3]);
                }
                orba_save_led_config();
                break;
            }
            case 0x20:
            case 0x21:
            case 0x22:
            case 0x23:
                if (length < 5) {
                    *command_id = id_unhandled;
                    break;
                }
                orba_set_led_value(d[0], value_id, d[1]);
                if (value_id <= 0x22) orba_via_sync_pending |= ORBA_VIA_SYNC_LED_RGB_LABELS;
                break;
            case 0x30:
                if (length < 6 || d[0] >= ORBA_COLOR_COUNT) {
                    *command_id = id_unhandled;
                    break;
                }
                orba_set_color_code_hs(d[0], d[1], d[2]);
                break;
            case 0x32:
                if (length < 5 || d[0] >= ORBA_COLOR_COUNT) {
                    *command_id = id_unhandled;
                    break;
                }
                orba_set_color_code_value(d[0], d[1]);
                break;
            case ORBA_VALUE_LAYER_INDICATOR_BRIGHTNESS:
                if (length < 5) {
                    *command_id = id_unhandled;
                    break;
                }
                orba_set_layer_indicator_brightness(d[1]);
                break;
            case ORBA_VALUE_OLED_BRIGHTNESS:
                if (length < 5) {
                    *command_id = id_unhandled;
                    break;
                }
                orba_set_oled_brightness(d[1]);
                break;
            case ORBA_VALUE_OLED_FPS:
                if (length < 5 || d[1] >= ORBA_OLED_FPS_LEVEL_COUNT) {
                    *command_id = id_unhandled;
                    break;
                }
                orba_set_persisted_oled_animation_fps(orba_oled_fps_levels[d[1]]);
                break;
            case ORBA_VALUE_RGB_KEY_TAP_ACTION:
                if (length < 5 || d[1] > ORBA_RGB_KEY_TAP_LAYER_TOGGLE) {
                    *command_id = id_unhandled;
                    break;
                }
                orba_rgb_key_tap_action = d[1];
                orba_save_led_config();
                break;
            case ORBA_VALUE_RGB_KEY_HOLD_ACTION:
                if (length < 5 || d[1] > ORBA_RGB_KEY_HOLD_MATRIX_TOGGLE) {
                    *command_id = id_unhandled;
                    break;
                }
                orba_rgb_key_hold_action = d[1];
                orba_save_led_config();
                break;
            case 0x40:
            case 0x41:
                if (length < 6 || d[0] >= ORBA_SEQUENCE_COUNT || d[1] >= ORBA_SEQUENCE_STEPS) {
                    *command_id = id_unhandled;
                    break;
                }
                if (value_id == 0x40) {
                    if (d[2] > ORBA_ACTION_TAP_KEYCODE) {
                        *command_id = id_unhandled;
                        break;
                    }
                    sequences[d[0]][d[1]].action = d[2];
                } else {
                    sequences[d[0]][d[1]].argument = d[2];
                }
                break;
            case 0x42:
                if (length < 7 || d[0] >= ORBA_SEQUENCE_COUNT || d[1] >= ORBA_SEQUENCE_STEPS) {
                    *command_id = id_unhandled;
                    break;
                }
                sequences[d[0]][d[1]].keycode_hi = d[2];
                sequences[d[0]][d[1]].keycode_lo = d[3];
                sequences[d[0]][d[1]].action = ORBA_ACTION_NONE;
                sequences[d[0]][d[1]].argument = 0;
                break;
            case 0x43:
                if (length < 6 || d[0] >= ORBA_SEQUENCE_COUNT || d[1] >= ORBA_SEQUENCE_STEPS || d[2] > ORBA_SEQUENCE_KC_DOWN) {
                    *command_id = id_unhandled;
                    break;
                }
                sequences[d[0]][d[1]].action = d[2];
                sequences[d[0]][d[1]].argument = 0;
                sequences[d[0]][d[1]].keycode_hi = 0;
                sequences[d[0]][d[1]].keycode_lo = 0;
                break;
#ifdef OLED_ENABLE
            case 0x10: {
                if (length < 5) {
                    *command_id = id_unhandled;
                    break;
                }
                uint8_t line = d[0];
                uint8_t len  = d[1];
                if (line < OLED_LINES) {
                    if (len > OLED_LINE_CHARS) len = OLED_LINE_CHARS;
                    memcpy(oled_text[line], &(d[2]), len);
                    oled_text[line][len] = '\0';
                    oled_text_active = true;
                    oled_content_dirty = true;
                }
                break;
            }
            case 0x11:
                memset(oled_text, 0, sizeof(oled_text));
                oled_text_active = false;
                oled_content_dirty = true;
                break;
#endif
            default:
                *command_id = id_unhandled;
                break;
        }
    } else if (*command_id == id_custom_get_value) {
        uint8_t fps_index;
        if (orba_layer_indicator_fps_index(data[2], &fps_index)) {
            if (length >= 6) {
                data[5] = layer_led_color_code_by_fps[fps_index];
            } else {
                *command_id = id_unhandled;
            }
        } else if (data[2] >= ORBA_VALUE_LAYER_INDICATOR_LED_BASE &&
                   data[2] < ORBA_VALUE_LAYER_INDICATOR_LED_BASE + ORBA_LAYER_COUNT * ORBA_LAYER_INDICATOR_LED_COUNT) {
            if (length >= 6) {
                uint8_t slot = data[2] - ORBA_VALUE_LAYER_INDICATOR_LED_BASE;
                uint8_t led = layer_led_for_layer[slot / ORBA_LAYER_INDICATOR_LED_COUNT][slot % ORBA_LAYER_INDICATOR_LED_COUNT];
                data[5] = led == ORBA_LAYER_LED_NONE ? 0 : led + 1;
            } else {
                *command_id = id_unhandled;
            }
        } else if (data[2] == 0x05 && length >= 7) {
            uint8_t led = data[3];
            if (led >= RGB_MATRIX_LED_COUNT) {
                *command_id = id_unhandled;
                return;
            }
            data[3] = override_on[led];
            data[4] = override_rgb[led][0];
            data[5] = override_rgb[led][1];
            data[6] = override_rgb[led][2];
        } else if (data[2] >= 0x20 && data[2] <= 0x23 && length >= 5) {
            uint8_t led = data[3];
            if (led >= RGB_MATRIX_LED_COUNT) {
                *command_id = id_unhandled;
                return;
            }
            data[4] = data[2] == 0x23 ? override_on[led] : override_rgb[led][data[2] - 0x20];
        } else if (data[2] == 0x30 && length >= 6 && data[3] < ORBA_COLOR_COUNT) {
            hsv_t hsv = orba_rgb_to_hsv(color_codes[data[3]]);
            data[4]  = hsv.h;
            data[5]  = hsv.s;
        } else if (data[2] == 0x32 && length >= 5 && data[3] < ORBA_COLOR_COUNT) {
            data[4] = orba_rgb_to_hsv(color_codes[data[3]]).v;
        } else if (data[2] >= ORBA_VALUE_LED_RGB_RED_LABEL && data[2] <= ORBA_VALUE_LED_RGB_BLUE_LABEL && length >= 4 && data[3] < RGB_MATRIX_LED_COUNT) {
            orba_write_led_rgb_label(data, length, data[2] - ORBA_VALUE_LED_RGB_RED_LABEL);
        } else if (data[2] == ORBA_VALUE_LAYER_INDICATOR_BRIGHTNESS && length >= 5) {
            data[4] = layer_led_brightness;
        } else if (data[2] == ORBA_VALUE_OLED_BRIGHTNESS && length >= 5) {
            data[4] = orba_oled_brightness;
        } else if (data[2] == ORBA_VALUE_OLED_FPS && length >= 5) {
            data[4] = orba_oled_fps_level_index(orba_oled_animation_fps);
        } else if (data[2] == ORBA_VALUE_RGB_KEY_TAP_ACTION && length >= 5) {
            data[4] = orba_rgb_key_tap_action;
        } else if (data[2] == ORBA_VALUE_RGB_KEY_HOLD_ACTION && length >= 5) {
            data[4] = orba_rgb_key_hold_action;
        } else if (data[2] == ORBA_VALUE_OLED_BRIGHTNESS_LABEL && length >= 4) {
            orba_write_oled_brightness_label(data, length);
        } else if (data[2] == ORBA_VALUE_OLED_FPS_LABEL && length >= 4) {
            orba_write_oled_fps_label(data, length);
        } else if (data[2] == 0x42 && length >= 7 && data[3] < ORBA_SEQUENCE_COUNT && data[4] < ORBA_SEQUENCE_STEPS) {
            if (sequences[data[3]][data[4]].keycode_hi == 0 && sequences[data[3]][data[4]].keycode_lo == 0 && sequences[data[3]][data[4]].action != ORBA_ACTION_NONE) {
                uint16_t legacy_keycode = KC_NO;
                uint8_t argument = sequences[data[3]][data[4]].argument;
                switch (sequences[data[3]][data[4]].action) {
                    case ORBA_ACTION_LAYER: legacy_keycode = QK_TO | (argument & 0x1F); break;
                    case ORBA_ACTION_SELECT_LED: if (argument < RGB_MATRIX_LED_COUNT) legacy_keycode = ORBA_SELECT_LED_00 + argument; break;
                    case ORBA_ACTION_APPLY_COLOR: if (argument < ORBA_COLOR_COUNT) legacy_keycode = ORBA_COLOR_00 + argument; break;
                    case ORBA_ACTION_TOGGLE_LED: legacy_keycode = ORBA_LED_TOGGLE; break;
                    case ORBA_ACTION_CLEAR_LEDS: legacy_keycode = ORBA_LED_CLEAR; break;
                }
                data[5] = legacy_keycode >> 8;
                data[6] = legacy_keycode & 0xFF;
            } else {
                data[5] = sequences[data[3]][data[4]].keycode_hi;
                data[6] = sequences[data[3]][data[4]].keycode_lo;
            }
        } else if (data[2] == 0x43 && length >= 6 && data[3] < ORBA_SEQUENCE_COUNT && data[4] < ORBA_SEQUENCE_STEPS) {
            data[5] = sequences[data[3]][data[4]].action;
        } else {
            *command_id = id_unhandled;
        }
    } else if (*command_id == id_custom_save) {
        orba_save_led_config();
    } else {
        *command_id = id_unhandled;
    }
}
#endif

/* ──────────────────────────────────────────────────────────────────
 * Same commands over USB-MIDI SysEx, for Web MIDI on Android Chrome
 * (no WebHID there; the board hangs off the phone via USB-C OTG).
 *
 *   F0 7D 4F 01 <led> <r> <g> <b> F7   set one LED (r/g/b 0-127, scaled x2)
 *   F0 7D 4F 02 <led> F7               clear one LED
 *   F0 7D 4F 03 F7                     clear all LEDs
 *   F0 7D 4F 10 <line> <ascii...> F7   set OLED line text
 *   F0 7D 4F 11 F7                     clear OLED text
 *
 * 0x7D = MIDI non-commercial manufacturer ID, 0x4F = 'O' for Orba.
 * ────────────────────────────────────────────────────────────────── */

#ifdef MIDI_ENABLE
#include "midi.h"

extern MidiDevice midi_device;

static uint8_t sx_buf[48];
static uint8_t sx_len = 0;

static void orba_sysex_exec(void) {
    // sx_buf = F0 7D 4F cmd payload... F7 (sx_len includes both F0 and F7)
    if (sx_len < 5 || sx_buf[1] != 0x7D || sx_buf[2] != 0x4F) return;
    uint8_t  cmd     = sx_buf[3];
    uint8_t *d       = &sx_buf[4];
    uint8_t  payload = sx_len - 5;  // bytes between cmd and F7

    switch (cmd) {
        case 0x01:
            if (payload >= 4) {
                orba_set_persisted_led(d[0], d[1] << 1, d[2] << 1, d[3] << 1);
                orba_save_led_config();
            }
            break;
        case 0x02:
            if (payload >= 1 && d[0] < RGB_MATRIX_LED_COUNT) {
                override_on[d[0]] = false;
                persisted_override_on[d[0]] = false;
                orba_save_led_config();
            }
            break;
        case 0x03:
            orba_clear_all_leds();
            break;
#ifdef OLED_ENABLE
        case 0x10: {
            if (payload < 1) break;
            uint8_t line = d[0];
            uint8_t len  = payload - 1;
            if (line < OLED_LINES) {
                if (len > OLED_LINE_CHARS) len = OLED_LINE_CHARS;
                memcpy(oled_text[line], &d[1], len);
                oled_text[line][len] = '\0';
                oled_text_active = true;
                oled_content_dirty = true;
            }
            break;
        }
        case 0x11:
            memset(oled_text, 0, sizeof(oled_text));
            oled_text_active = false;
            oled_content_dirty = true;
            break;
#endif
    }
}

static void orba_sysex_cb(MidiDevice *device, uint16_t start, uint8_t length, uint8_t *data) {
    for (uint8_t i = 0; i < length; i++) {
        uint8_t b = data[i];
        if (b == 0xF0) sx_len = 0;
        if (sx_len < sizeof(sx_buf)) sx_buf[sx_len++] = b;
        if (b == 0xF7) {
            orba_sysex_exec();
            sx_len = 0;
        }
    }
}

#endif

void housekeeping_task_user(void) {
#if defined(RGB_MATRIX_ENABLE) && defined(ORBA_RGB_IDLE_TIMEOUT_ENABLED) && ORBA_RGB_IDLE_TIMEOUT_ENABLED
    if (!orba_rgb_forced_off) {
        if (last_input_activity_elapsed() >= ORBA_RGB_IDLE_TIMEOUT_MS) {
            if (rgb_matrix_is_enabled()) {
                rgb_matrix_disable_noeeprom();
                orba_rgb_disabled_by_idle = true;
            }
        } else if (orba_rgb_disabled_by_idle) {
            orba_rgb_disabled_by_idle = false;
            rgb_matrix_enable_noeeprom();
        }
    }
#endif

#ifdef VIA_ENABLE
    uint8_t pending = orba_via_sync_pending;
    if (pending == 0) return;

    uint8_t target_count = ((pending & ORBA_VIA_SYNC_BRIGHTNESS_LABEL) != 0) + ((pending & ORBA_VIA_SYNC_FPS_LABEL) != 0) + ((pending & ORBA_VIA_SYNC_LED_RGB_LABELS) != 0) * 3;
    uint8_t report[32] = {0};
    report[0] = 0x16;
    report[1] = 0x01;
    report[2] = 0x01;
    report[3] = target_count;

    uint8_t offset = 4;
    if (pending & ORBA_VIA_SYNC_BRIGHTNESS_LABEL) {
        report[offset++] = ORBA_CHANNEL;
        report[offset++] = ORBA_VALUE_OLED_BRIGHTNESS_LABEL;
    }
    if (pending & ORBA_VIA_SYNC_FPS_LABEL) {
        report[offset++] = ORBA_CHANNEL;
        report[offset++] = ORBA_VALUE_OLED_FPS_LABEL;
    }
    if (pending & ORBA_VIA_SYNC_LED_RGB_LABELS) {
        report[offset++] = ORBA_CHANNEL;
        report[offset++] = ORBA_VALUE_LED_RGB_RED_LABEL;
        report[offset++] = ORBA_CHANNEL;
        report[offset++] = ORBA_VALUE_LED_RGB_GREEN_LABEL;
        report[offset++] = ORBA_CHANNEL;
        report[offset++] = ORBA_VALUE_LED_RGB_BLUE_LABEL;
    }

    orba_via_sync_pending = 0;
    raw_hid_send(report, sizeof(report));
#endif
}

void keyboard_post_init_user(void) {
    orba_load_led_config();
#ifdef OLED_ENABLE
    // Do not restore the FPS value persisted in the VIA configuration.
    orba_oled_animation_fps = ORBA_OLED_FPS_DEFAULT;
#endif
#ifdef MIDI_ENABLE
    midi_register_sysex_callback(&midi_device, orba_sysex_cb);
#endif
}
