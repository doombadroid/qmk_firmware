// Copyright 2026 doombadroid (@doombadroid)
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "raw_hid.h"

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [0] = LAYOUT(
        KC_ESC, KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_F12, KC_PSCR, KC_SCRL, KC_PAUS, KC_CALC, KC_MUTE, KC_VOLD, KC_VOLU,
        KC_GRV, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_MINS, KC_EQL, KC_BSPC, KC_INS, KC_HOME, KC_PGUP, KC_NUM, KC_PSLS, KC_PAST, KC_PMNS,
        KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_LBRC, KC_RBRC, KC_BSLS, KC_DEL, KC_END, KC_PGDN, KC_P7, KC_P8, KC_P9, KC_PPLS,
        KC_CAPS, KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_QUOT, KC_ENT, KC_P4, KC_P5, KC_P6,
        KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT, KC_UP, KC_P1, KC_P2, KC_P3, KC_PENT,
        KC_LCTL, KC_LGUI, KC_LALT, KC_SPC, KC_RALT, KC_RGUI, MO(1), KC_RCTL, KC_LEFT, KC_DOWN, KC_RGHT, KC_P0, KC_PDOT
    ),
    [1] = LAYOUT(
        QK_BOOT, KC_MYCM, KC_WHOM, KC_MAIL, KC_CALC, KC_MPRV, KC_MPLY, KC_MSTP, KC_MNXT, KC_MUTE, KC_VOLD, KC_VOLU, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, RM_TOGG, RM_HUEU, RM_SATU, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, RM_SPDD, RM_HUED, RM_SATD, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______,
        _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, _______, RM_VALU, _______, _______, _______, _______,
        _______, GU_TOGG, _______, _______, _______, _______, _______, _______, RM_PREV, RM_VALD, RM_NEXT, KC_NUM, _______
    ),
};
// clang-format on

// Solid Color mode: 1 2 3 4 W R A S D red, everything else the colour picked in VIA (default cyan).
static const uint8_t red_keys[][2] = {{1, 1}, {1, 2}, {1, 3}, {1, 4}, {2, 2}, {2, 4}, {3, 1}, {3, 2}, {3, 3}};

bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    if (!rgb_matrix_is_enabled() || rgb_matrix_get_suspend_state() || rgb_matrix_get_mode() != RGB_MATRIX_SOLID_COLOR) return false;
    uint8_t v = rgb_matrix_get_val();
    for (uint8_t i = 0; i < ARRAY_SIZE(red_keys); i++) {
        uint8_t led = g_led_config.matrix_co[red_keys[i][0]][red_keys[i][1]];
        if (led >= led_min && led < led_max) rgb_matrix_set_color(led, v, 0, 0);
    }
    return false;
}

// VialRGB on top of VIA, so stock OpenRGB ("QMK VialRGB" device) can drive the LEDs. Wire format follows vial-qmk
// quantum/vialrgb.c: sub-ids 0x40.. sit where VIA keeps its channel id (0..5), so VIA itself is untouched.
// Nothing here writes the EEPROM: a replug brings the saved mode back.
rgb_t openrgb_direct[RGB_MATRIX_LED_COUNT];

// Index = VialRGB effect id. Must stay dense: OpenRGB 1.1 uses the id as an index into its mode list.
// clang-format off
static const uint8_t vialrgb_modes[] = {
    RGB_MATRIX_NONE, RGB_MATRIX_CUSTOM_OPENRGB_DIRECT, RGB_MATRIX_SOLID_COLOR, RGB_MATRIX_ALPHAS_MODS,
    RGB_MATRIX_GRADIENT_UP_DOWN, RGB_MATRIX_GRADIENT_LEFT_RIGHT, RGB_MATRIX_BREATHING, RGB_MATRIX_BAND_SAT,
    RGB_MATRIX_BAND_VAL, RGB_MATRIX_BAND_PINWHEEL_SAT, RGB_MATRIX_BAND_PINWHEEL_VAL, RGB_MATRIX_BAND_SPIRAL_SAT,
    RGB_MATRIX_BAND_SPIRAL_VAL, RGB_MATRIX_CYCLE_ALL, RGB_MATRIX_CYCLE_LEFT_RIGHT, RGB_MATRIX_CYCLE_UP_DOWN,
    RGB_MATRIX_RAINBOW_MOVING_CHEVRON, RGB_MATRIX_CYCLE_OUT_IN, RGB_MATRIX_CYCLE_OUT_IN_DUAL, RGB_MATRIX_CYCLE_PINWHEEL,
    RGB_MATRIX_CYCLE_SPIRAL, RGB_MATRIX_DUAL_BEACON, RGB_MATRIX_RAINBOW_BEACON, RGB_MATRIX_RAINBOW_PINWHEELS,
    RGB_MATRIX_RAINDROPS, RGB_MATRIX_JELLYBEAN_RAINDROPS, RGB_MATRIX_HUE_BREATHING, RGB_MATRIX_HUE_PENDULUM,
    RGB_MATRIX_HUE_WAVE, RGB_MATRIX_TYPING_HEATMAP, RGB_MATRIX_DIGITAL_RAIN, RGB_MATRIX_SOLID_REACTIVE_SIMPLE,
    RGB_MATRIX_SOLID_REACTIVE, RGB_MATRIX_SOLID_REACTIVE_WIDE, RGB_MATRIX_SOLID_REACTIVE_MULTIWIDE, RGB_MATRIX_SOLID_REACTIVE_CROSS,
    RGB_MATRIX_SOLID_REACTIVE_MULTICROSS, RGB_MATRIX_SOLID_REACTIVE_NEXUS, RGB_MATRIX_SOLID_REACTIVE_MULTINEXUS, RGB_MATRIX_SPLASH,
    RGB_MATRIX_MULTISPLASH, RGB_MATRIX_SOLID_SPLASH, RGB_MATRIX_SOLID_MULTISPLASH, RGB_MATRIX_PIXEL_RAIN,
    RGB_MATRIX_PIXEL_FRACTAL,
};
// clang-format on
_Static_assert(ARRAY_SIZE(vialrgb_modes) == 45, "one entry per VialRGB effect id, 0..44");

bool via_command_kb(uint8_t *data, uint8_t length) {
    if (length != 32) return false;
    uint8_t *args = &data[2];
    uint16_t arg  = args[0] | args[1] << 8;

    if (data[0] == 0xFE && data[1] == 0x00) { // vial_get_keyboard_id; the rest of Vial stays unhandled
        memset(data, 0, length);
        data[0] = 6; // Vial protocol version (OpenRGB wants >= 4)
        memcpy(&data[4], "DuckyOn3", 8); // keyboard uid
        data[12] = 1; // VialRGB supported
    } else if (data[0] == id_custom_get_value) {
        switch (data[1]) {
            case 0x40: // info: VialRGB protocol version, maximum brightness
                args[0] = 1;
                args[1] = 0;
                args[2] = RGB_MATRIX_MAXIMUM_BRIGHTNESS;
                break;
            case 0x41: // mode: id, speed, h, s, v
                args[0] = 0;
                for (uint8_t id = 1; rgb_matrix_is_enabled() && id < ARRAY_SIZE(vialrgb_modes); id++) {
                    if (vialrgb_modes[id] == rgb_matrix_get_mode()) args[0] = id;
                }
                args[1] = 0;
                args[2] = rgb_matrix_get_speed();
                args[3] = rgb_matrix_get_hue();
                args[4] = rgb_matrix_get_sat();
                args[5] = rgb_matrix_get_val();
                break;
            case 0x42: // supported ids above `arg`, 15 per packet, 0xFFFF terminated
                memset(args, 0xFF, 30);
                for (uint8_t i = 0; i < 15 && arg + 1 + i < ARRAY_SIZE(vialrgb_modes); i++) {
                    args[2 * i]     = arg + 1 + i;
                    args[2 * i + 1] = 0;
                }
                break;
            case 0x43: // number of LEDs
                args[0] = RGB_MATRIX_LED_COUNT;
                args[1] = 0;
                break;
            case 0x44: // LED `arg`: x, y, flags, matrix row, matrix col (0xFF = not under a key)
                if (arg >= RGB_MATRIX_LED_COUNT) break;
                args[0] = g_led_config.point[arg].x;
                args[1] = g_led_config.point[arg].y;
                args[2] = g_led_config.flags[arg];
                args[3] = args[4] = 0xFF;
                for (uint8_t row = 0; row < MATRIX_ROWS; row++) {
                    for (uint8_t col = 0; col < MATRIX_COLS; col++) {
                        if (g_led_config.matrix_co[row][col] == arg) {
                            args[3] = row;
                            args[4] = col;
                        }
                    }
                }
                break;
            default:
                return false;
        }
    } else if (data[0] == id_custom_set_value) {
        switch (data[1]) {
            case 0x41: // mode: id, speed, h, s, v
                if (arg == 0) {
                    rgb_matrix_disable_noeeprom();
                } else if (arg < ARRAY_SIZE(vialrgb_modes)) {
                    rgb_matrix_enable_noeeprom();
                    rgb_matrix_mode_noeeprom(vialrgb_modes[arg]);
                }
                // OpenRGB sends h = s = v = 0 with Off and Direct: keep the keyboard's own colour and brightness
                if (arg > 1) {
                    rgb_matrix_set_speed_noeeprom(args[2]);
                    rgb_matrix_sethsv_noeeprom(args[3], args[4], args[5]);
                }
                break;
            case 0x42: // direct: first LED, count (<= 9), then h s v per LED
                for (uint8_t i = 0; i < MIN(args[2], 9) && arg + i < RGB_MATRIX_LED_COUNT; i++) {
                    uint8_t *hsv            = &args[3 + 3 * i];
                    openrgb_direct[arg + i] = hsv_to_rgb((hsv_t){hsv[0], hsv[1], MIN(hsv[2], RGB_MATRIX_MAXIMUM_BRIGHTNESS)});
                }
                break;
            default:
                return false;
        }
    } else {
        return false;
    }
    raw_hid_send(data, length);
    return true;
}
