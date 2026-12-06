#pragma once

#include QMK_KEYBOARD_H

enum layers {
    _ALPHABET,
    _SYMBOLS,
    _NUMBERS,
    _NAVIGATION,
    _MOUSE,
    _FUNCTION,
    // Redox only: its spare keys reach them.
    _GAME1,
    _GAME2,
};

#define BSPC_SYM LT(_SYMBOLS, KC_BSPC)
#define ESC_NUM  LT(_NUMBERS, KC_ESC)
#define ENT_NAV  LT(_NAVIGATION, KC_ENT)
#define SPC_SYM  LT(_SYMBOLS, KC_SPC)
#define TAB_MOUS LT(_MOUSE, KC_TAB)

// Home-row mods: GUI, Alt, Ctrl, Shift from the outside in.
#define GUI_S   GUI_T(KC_S)
#define ALT_N   ALT_T(KC_N)
#define CTRL_T  CTL_T(KC_T)
#define SHIFT_H LSFT_T(KC_H)
#define SHIFT_A RSFT_T(KC_A)
#define CTRL_E  CTL_T(KC_E)
#define ALT_I   ALT_T(KC_I)
#define GUI_C   GUI_T(KC_C)

// One toggle key for whichever lighting the board has.
#if defined(RGBLIGHT_ENABLE)
#    define LGT_TOG UG_TOGG
#elif defined(RGB_MATRIX_ENABLE)
#    define LGT_TOG RM_TOGG
#else
#    define LGT_TOG XXXXXXX
#endif

// 42 keys per layer; a board's LAYOUT_wrapper expands them into separate arguments.

// clang-format off
#define LAYER_ALPHABET \
    KC_VOLU, KC_F,    KC_P,    KC_D,    KC_L,    KC_X,         KC_Q,    KC_U,    KC_O,    KC_Y,    KC_B,    XXXXXXX, \
    KC_VOLD, GUI_S,   ALT_N,   CTRL_T,  SHIFT_H, KC_K,         KC_Z,    SHIFT_A, CTRL_E,  ALT_I,   GUI_C,   XXXXXXX, \
    KC_MUTE, KC_V,    KC_W,    KC_G,    KC_M,    KC_J,         KC_MINS, KC_COMM, KC_DOT,  KC_QUES, KC_QUOT, LGT_TOG, \
                               KC_R,    BSPC_SYM, ESC_NUM,     ENT_NAV, SPC_SYM, TAB_MOUS

// Brackets close-then-open, so pairs roll inwards.
#define LAYER_SYMBOLS \
    XXXXXXX, XXXXXXX, KC_PIPE, KC_AMPR, KC_PLUS, XXXXXXX,      XXXXXXX, KC_RCBR, KC_LCBR, KC_DLR,  XXXXXXX, XXXXXXX, \
    XXXXXXX, KC_GT,   KC_LT,   KC_SLSH, KC_EQL,  XXXXXXX,      XXXXXXX, KC_RPRN, KC_LPRN, KC_HASH, KC_GRV,  XXXXXXX, \
    XXXXXXX, KC_CIRC, KC_ASTR, KC_PERC, KC_TILD, XXXXXXX,      XXXXXXX, KC_RBRC, KC_LBRC, KC_AT,   KC_BSLS, XXXXXXX, \
                               _______, _______, _______,      _______, _______, _______

// Commonest digits on the home row.
#define LAYER_NUMBERS \
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_PLUS, KC_4,    KC_5,    KC_6,    KC_7,    XXXXXXX, \
    XXXXXXX, KC_LGUI, KC_LALT, KC_LCTL, KC_LSFT, XXXXXXX,      KC_EQL,  KC_0,    KC_1,    KC_2,    KC_3,    XXXXXXX, \
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      KC_MINS, KC_COMM, KC_DOT,  KC_8,    KC_9,    XXXXXXX, \
                               _______, _______, _______,      _______, _______, _______

#define LAYER_NAVIGATION \
    XXXXXXX, XXXXXXX, KC_END,  KC_UP,   KC_HOME, KC_PGUP,      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, \
    XXXXXXX, XXXXXXX, KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN,      XXXXXXX, KC_LSFT, KC_LCTL, KC_LALT, KC_LGUI, XXXXXXX, \
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, \
                               _______, _______, _______,      _______, _______, _______

#define LAYER_MOUSE \
    XXXXXXX, XXXXXXX, MS_WHLL, MS_UP,   MS_WHLR, MS_WHLU,      XXXXXXX, MS_ACL0, MS_ACL1, MS_ACL2, XXXXXXX, XXXXXXX, \
    XXXXXXX, XXXXXXX, MS_LEFT, MS_DOWN, MS_RGHT, MS_WHLD,      XXXXXXX, MS_BTN1, MS_BTN2, MS_BTN3, XXXXXXX, XXXXXXX, \
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, \
                               _______, _______, _______,      _______, _______, _______

// Numbers + Navigation held together; QK_BOOT sits where bootmagic's key does.
#define LAYER_FUNCTION \
    QK_BOOT, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      XXXXXXX, KC_F4,   KC_F5,   KC_F6,   KC_F7,   XXXXXXX, \
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      XXXXXXX, KC_F10,  KC_F1,   KC_F2,   KC_F3,   XXXXXXX, \
    XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX,      XXXXXXX, KC_F11,  KC_F12,  KC_F8,   KC_F9,   XXXXXXX, \
                               _______, _______, _______,      _______, _______, _______
// clang-format on
