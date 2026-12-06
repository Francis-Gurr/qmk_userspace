#include "francis.h"

static const hsv_t layer_colours[] = {
    [_ALPHABET] = {HSV_GOLDENROD}, [_SYMBOLS] = {HSV_PINK}, [_NUMBERS] = {HSV_CYAN}, [_NAVIGATION] = {HSV_CYAN}, [_MOUSE] = {HSV_MAGENTA}, [_FUNCTION] = {HSV_WHITE},
};

// Runtime-only (noeeprom) changes, so layer switches don't wear the EEPROM.
static void show_layer(uint8_t layer) {
#if defined(RGBLIGHT_ENABLE)
    if (layer >= ARRAY_SIZE(layer_colours)) {
        rgblight_mode_noeeprom(RGBLIGHT_MODE_RAINBOW_SWIRL);
        return;
    }
    hsv_t hsv = layer_colours[layer];
    rgblight_mode_noeeprom(RGBLIGHT_MODE_STATIC_LIGHT);
    rgblight_sethsv_noeeprom(hsv.h, hsv.s, hsv.v);
#else
    hsv_t hsv = layer < ARRAY_SIZE(layer_colours) ? layer_colours[layer] : (hsv_t){HSV_WHITE};
    rgb_matrix_mode_noeeprom(RGB_MATRIX_SOLID_COLOR);
    rgb_matrix_sethsv_noeeprom(hsv.h, hsv.s, hsv.v);
#endif
}

static void show_active_layer(layer_state_t layers, layer_state_t default_layers) {
    show_layer(get_highest_layer(layers | default_layers));
}

void keyboard_post_init_user(void) {
    show_active_layer(layer_state, default_layer_state);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    state = update_tri_layer_state(state, _NUMBERS, _NAVIGATION, _FUNCTION);
    show_active_layer(state, default_layer_state);
    return state;
}

// The gaming layers are default layers, which layer_state_set_user never sees.
layer_state_t default_layer_state_set_user(layer_state_t state) {
    show_active_layer(layer_state, state);
    return state;
}

// Colour changes are dropped while the lights are off, so catch up on turning on.
void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (keycode == LGT_TOG && record->event.pressed) {
        show_active_layer(layer_state, default_layer_state);
    }
}
