// Copyright 2026 doombadroid (@doombadroid)
// SPDX-License-Identifier: GPL-2.0-or-later

// OpenRGB "Direct": shows the per-LED buffer that VialRGB's fastset fills (keymap.c).
RGB_MATRIX_EFFECT(OPENRGB_DIRECT)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS
extern rgb_t openrgb_direct[RGB_MATRIX_LED_COUNT];

static bool OPENRGB_DIRECT(effect_params_t *params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);
    for (uint8_t i = led_min; i < led_max; i++) {
        rgb_matrix_set_color(i, openrgb_direct[i].r, openrgb_direct[i].g, openrgb_direct[i].b);
    }
    return rgb_matrix_check_finished_leds(led_max);
}
#endif
