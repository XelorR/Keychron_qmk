// Layer indicator as an RGB Matrix effect (see "LED layer indicator" in keymap.c).
// Only the keys under the resting fingers are lit, in the colour of the active layer;
// every other LED is black. Being an effect (not an indicator callback), it runs
// *before* the Keychron indicators, so Caps Lock, battery and BT / 2.4G host
// indication still draw on top of it.
// SPDX-License-Identifier: GPL-2.0-or-later

RGB_MATRIX_EFFECT(MIRYOKU_LAYERS)

#ifdef RGB_MATRIX_CUSTOM_EFFECT_IMPLS

#    define U_LED_MAX_FINGERS 8

// Implemented in keymap.c
void    u_led_layer_hsv(hsv_t *hsv);  // hue / sat of the active layer (V is kept)
uint8_t u_led_finger_leds(uint8_t *out); // LED indices under the fingers, returns count

static bool MIRYOKU_LAYERS(effect_params_t *params) {
    RGB_MATRIX_USE_LIMITS(led_min, led_max);

    hsv_t hsv = rgb_matrix_config.hsv; // V = current brightness (UG_VALU / UG_VALD, encoder)
    u_led_layer_hsv(&hsv);
    rgb_t rgb = rgb_matrix_hsv_to_rgb(hsv);

    for (uint8_t i = led_min; i < led_max; i++) {
        rgb_matrix_set_color(i, 0, 0, 0);
    }

    uint8_t leds[U_LED_MAX_FINGERS];
    uint8_t n = u_led_finger_leds(leds);
    for (uint8_t k = 0; k < n; k++) {
        if (leds[k] >= led_min && leds[k] < led_max) {
            rgb_matrix_set_color(leds[k], rgb.r, rgb.g, rgb.b);
        }
    }
    return rgb_matrix_check_finished_leds(led_max);
}

#endif // RGB_MATRIX_CUSTOM_EFFECT_IMPLS
