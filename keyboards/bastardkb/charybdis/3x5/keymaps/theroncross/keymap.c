/**
 * Copyright 2021 Charly Delay <charly@codesink.dev> (@0xcharly)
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

void post_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (IS_QK_ONE_SHOT_MOD(keycode) && is_oneshot_layer_active() && record->event.pressed) {
        clear_oneshot_layer_state(ONESHOT_OTHER_KEY_PRESSED);
    }
    return;
}

enum charybdis_keymap_layers {
    LAYER_BASE = 0,
    LAYER_SYM,
    LAYER_OSL,
    LAYER_NAV,
    LAYER_FUN,
    LAYER_BROWSE,
};

#define SYM_SPC LT(LAYER_SYM, KC_SPC)
#define NAV_E   LT(LAYER_NAV, KC_E)
#define FUN_ENT LT(LAYER_FUN, KC_ENT)
#define FUN_Y   LT(LAYER_FUN, KC_Y)

#define TAB_NXT LCTL(KC_TAB)
#define TAB_PRV LSFT(LCTL(KC_TAB))
#define WS_1    LGUI(KC_1)
#define WS_2    LGUI(KC_2)
#define WS_3    LGUI(KC_3)
#define WS_4    LGUI(KC_4)
#define WS_UP   LGUI(LSFT(KC_UP))
#define WS_DOWN LGUI(LSFT(KC_DOWN))
#define WN_LEFT LGUI(KC_LEFT)
#define WN_RGHT LGUI(KC_RGHT)
#define WN_MAX  LGUI(KC_M)
#define WN_EXIT LGUI(KC_Q)
#define WN_RSIZ LGUI(KC_PENT)

uint16_t achordion_timeout(uint16_t tap_hold_keycode) {
  switch (tap_hold_keycode) {
    case SYM_SPC:
    case NAV_E:
    case FUN_ENT:
    case FUN_Y:
      return 0;  // Bypass Achordion for these keys.
  }

  return 800;  // Otherwise use a timeout of 800 ms.
}

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [LAYER_BASE] = LAYOUT_charybdis_3x5(
    KC_Q,   KC_V,   KC_M,   KC_P,  KC_K,          KC_SLSH,KC_COMM,KC_DOT, KC_X,   KC_Z,
    KC_N,   KC_R,   KC_S,   KC_T,  KC_G,          KC_QUOT,KC_A,   KC_I,   KC_H,   KC_C,
    KC_B, KC_W, KC_F, KC_D, KC_J,                 KC_MINS,KC_O,   KC_U,   KC_L,   FUN_Y,
                OSL(LAYER_OSL),SYM_SPC, FUN_ENT,  KC_TAB, NAV_E
  ),

  [LAYER_SYM] = LAYOUT_charybdis_3x5(
    KC_PIPE,KC_GRV, KC_ASTR,KC_AMPR,KC_LBRC,      KC_RBRC,KC_7,   KC_8,   KC_9,   KC_BSLS,
    KC_SCLN,KC_CIRC,KC_PERC,KC_DLR, KC_LPRN,      KC_RPRN,KC_4,   KC_5,   KC_6,   KC_EQL,
    KC_TILD,KC_HASH,KC_AT,  KC_EXLM,KC_LCBR,      KC_RCBR,KC_1,   KC_2,   KC_3,   KC_PLUS,
                    XXXXXXX,_______,XXXXXXX,      XXXXXXX,KC_0
  ),

  [LAYER_OSL] = LAYOUT_charybdis_3x5(
    KC_PIPE,KC_GRV, KC_ASTR,KC_AMPR,KC_LBRC,      KC_QUES,KC_LT,  KC_GT,  XXXXXXX,KC_BSLS,
    KC_SCLN,KC_CIRC,KC_PERC,KC_DLR, KC_LPRN,      KC_DQUO,OSM(MOD_LSFT),OSM(MOD_LCTL),OSM(MOD_LALT),KC_EQL,
    KC_TILD,KC_HASH,KC_AT,  KC_EXLM,KC_LCBR,      KC_UNDS,CW_TOGG,C(KC_BSPC),KC_BTN1,KC_PLUS,
                    XXXXXXX,XXXXXXX,XXXXXXX,      KC_COLN,KC_ESC
  ),

  [LAYER_NAV] = LAYOUT_charybdis_3x5(
    XXXXXXX,KC_HOME,KC_UP,  KC_END, KC_PGUP,      KC_PSCR,TAB_PRV,WS_UP,  TAB_NXT,XXXXXXX,
    XXXXXXX,KC_LEFT,KC_DOWN,KC_RGHT,KC_PGDN,      KC_LGUI,WN_LEFT,WS_DOWN,WN_RGHT,XXXXXXX,
    XXXXXXX,XXXXXXX,XXXXXXX,XXXXXXX,XXXXXXX,      WN_MAX, WS_1,   WS_2,   WS_3,   WS_4,
                    KC_DEL, KC_BSPC,KC_ENT,       XXXXXXX,_______
  ),

  [LAYER_FUN] = LAYOUT_charybdis_3x5(
    KC_F9,  KC_F10, KC_F11, KC_F12, XXXXXXX,      XXXXXXX,KC_WBAK,KC_VOLU,KC_WFWD,XXXXXXX,
    KC_F5,  KC_F6,  KC_F7, KC_F8,TG(LAYER_BROWSE),WN_RSIZ,KC_MPRV,KC_VOLD,KC_MNXT,DRGSCRL,
    KC_F1,  KC_F2,  KC_F3,  KC_F4,  XXXXXXX,      DRG_TOG,KC_BTN1,KC_BTN3,KC_BTN2,_______,
                    QK_BOOT,QK_RBT, _______,      KC_MPLY,KC_MUTE
  ),

  [LAYER_BROWSE] = LAYOUT_charybdis_3x5(
    XXXXXXX,XXXXXXX,XXXXXXX,XXXXXXX,XXXXXXX,      KC_PGUP,KC_WBAK,KC_VOLU,KC_WFWD,XXXXXXX,
    XXXXXXX,XXXXXXX,XXXXXXX,XXXXXXX,TG(LAYER_BROWSE),KC_PGDN,KC_MPRV,KC_VOLD,KC_MNXT,XXXXXXX,
    XXXXXXX,WS_3,   WS_2,   WS_1,   XXXXXXX,      DRG_TOG,KC_BTN1,KC_BTN3,KC_BTN2,XXXXXXX,
                    XXXXXXX,DRGSCRL,XXXXXXX,      KC_MPLY,KC_MUTE
  ),
};
// clang-format on
