#pragma once

#include "francis.h"

// Included by each keymap.c: QMK's keymap introspection only sees that file.

const key_override_t vol_down_override = ko_make_basic(MOD_MASK_SHIFT, KC_VOLD, KC_BRID);
const key_override_t vol_up_override   = ko_make_basic(MOD_MASK_SHIFT, KC_VOLU, KC_BRIU);
// Promethium has no ; : ! keys of its own.
const key_override_t comma_override    = ko_make_with_layers(MOD_MASK_SHIFT, KC_COMM, KC_SCLN, 1 << _ALPHABET);
const key_override_t dot_override      = ko_make_with_layers(MOD_MASK_SHIFT, KC_DOT, KC_COLN, 1 << _ALPHABET);
const key_override_t question_override = ko_make_with_layers(MOD_MASK_SHIFT, KC_QUES, KC_EXLM, 1 << _ALPHABET);
const key_override_t equals_override   = ko_make_with_layers(MOD_MASK_SHIFT, KC_EQL, KC_DLR, 1 << _NUMBERS);
const key_override_t plus_override     = ko_make_with_layers(MOD_MASK_SHIFT, KC_PLUS, KC_ASTR, 1 << _NUMBERS);

const key_override_t *key_overrides[] = {
    &vol_down_override, &vol_up_override, &comma_override, &dot_override, &question_override, &equals_override, &plus_override,
};
