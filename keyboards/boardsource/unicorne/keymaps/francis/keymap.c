#include "francis.h"
#include "key_overrides.h"

#define LAYOUT_wrapper(...) LAYOUT_split_3x6_3(__VA_ARGS__)

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_ALPHABET]   = LAYOUT_wrapper(LAYER_ALPHABET),
    [_SYMBOLS]    = LAYOUT_wrapper(LAYER_SYMBOLS),
    [_NUMBERS]    = LAYOUT_wrapper(LAYER_NUMBERS),
    [_NAVIGATION] = LAYOUT_wrapper(LAYER_NAVIGATION),
    [_MOUSE]      = LAYOUT_wrapper(LAYER_MOUSE),
    [_FUNCTION]   = LAYOUT_wrapper(LAYER_FUNCTION),
};
