/* 
                                             ▀▀▀▀▀     ▀▀▀▀▀          ▀▀█▀▀
                                             ▄▀▀▀▄  ▄  ▄▀▀▀▄  ▄  ▄▀▀▀▄  █  ▄▀▀▀▄
                                             █   █  █  █   █  █  █   █  █  █   █
                                              ▀▀▀   █   ▀▀▀   █   ▀▀▀   ▀   ▀▀▀
                                                    █      ▄▄▄█▄▄▄    █   █  
                                                    ▀      █  █  █     █▄█
                                                  ▀▀▀▀▀    █  █  █      ▀   
                                                           ▀  ▀  ▀  D E F A U L T  
                                                                                                                                  
▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄▄
*/

#include QMK_KEYBOARD_H
#include <stdio.h>
#include "totem.h"

// ┌────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┐
// │ D E F I N I T I O N S                                                                                                  │
// └────────────────────────────────────────────────────────────────────────────────────────────────────────────────────────┘
// ▝▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▀▘

// ┌─────────────────────────────────────────────────┐
// │ d e f i n e   l a y e r s                       │
// └─────────────────────────────────────────────────┘ 

enum totem_layers {
    _MAC,       // layer 0, so a freshly flashed board starts here
    _QWERTY,
    _NORM,      // keep below the momentary layers
    _SYMBOL,
    _NUM,
    _FUNC,
    _MEDIA,
    _VIMNAV,
    _MOUSE,
};

// ┌─────────────────────────────────────────────────┐
// │ d e f i n e   k e y c o d e s                   │
// └─────────────────────────────────────────────────┘

enum custom_keycodes {
    OS_SWAP = SAFE_RANGE,  // toggle the _MAC and _QWERTY base layers
    NORM_TG,               // toggle _NORM
    MAKE_H,
    LN_BEG,                // start / end of line
    LN_END,
};

enum tap_dances {
    TD_CAPS,
};

// ┌─────────────────────────────────────────────────┐
// │ d e f i n e   m a c r o n a m e s               │
// └─────────────────────────────────────────────────┘

// HOME ROW MODS ├───────────────────────────────────┐

#define CTL_A MT(MOD_LCTL, KC_A)
#define ALT_S MT(MOD_LALT, KC_S)
#define GUI_D MT(MOD_LGUI, KC_D)
#define SHT_F MT(MOD_LSFT, KC_F)

#define SHT_J MT(MOD_RSFT, KC_J)
#define GUI_K MT(MOD_LGUI, KC_K)
#define ALT_L MT(MOD_LALT, KC_L)
#define CTL_SC MT(MOD_RCTL, KC_SCLN)

// _QWERTY VARIANTS ├────────────────────────────────┐

#define GUI_A MT(MOD_LGUI, KC_A)
#define CTL_D MT(MOD_LCTL, KC_D)
#define CTL_K MT(MOD_LCTL, KC_K)
#define GUI_SC MT(MOD_LGUI, KC_SCLN)

// OTHER TAP-HOLD KEYS ├─────────────────────────────┐

#define MEH_V MEH_T(KC_V)
#define MEH_M MEH_T(KC_M)
#define NUM_G LT(_NUM, KC_G)
#define FUNC_H LT(_FUNC, KC_H)
#define MED_Z LT(_MEDIA, KC_Z)
#define MED_SL LT(_MEDIA, KC_SLSH)
#define SYM_SP LT(_SYMBOL, KC_SPC)

#define VIM_ESC LT(_VIMNAV, KC_ESC)
#define MSE_CAP LT(_MOUSE, KC_CAPS)

// Tap sends alt+space, hold sends cmd+enter (see process_record_user)
#define INNER LT(0, KC_SPC)

#define CAPS_TD TD(TD_CAPS)
#define TAB_NXT C(KC_TAB)
#define TAB_PRV C(S(KC_TAB))

// ┌─────────────────────────────────────────────────┐
// │ c o m b o s                                     │
// └─────────────────────────────────────────────────┘

const uint16_t PROGMEM cmb_we[]  = {KC_W, KC_E, COMBO_END};
const uint16_t PROGMEM cmb_io[]  = {KC_I, KC_O, COMBO_END};
const uint16_t PROGMEM cmb_sd[]  = {ALT_S, GUI_D, COMBO_END};
const uint16_t PROGMEM cmb_df[]  = {GUI_D, SHT_F, COMBO_END};
const uint16_t PROGMEM cmb_jk[]  = {SHT_J, GUI_K, COMBO_END};
const uint16_t PROGMEM cmb_kl[]  = {GUI_K, ALT_L, COMBO_END};
const uint16_t PROGMEM cmb_sd2[] = {ALT_S, CTL_D, COMBO_END};  // _QWERTY
const uint16_t PROGMEM cmb_df2[] = {CTL_D, SHT_F, COMBO_END};
const uint16_t PROGMEM cmb_jk2[] = {SHT_J, CTL_K, COMBO_END};
const uint16_t PROGMEM cmb_kl2[] = {CTL_K, ALT_L, COMBO_END};
const uint16_t PROGMEM cmb_thumbs[] = {VIM_ESC, MSE_CAP, COMBO_END};

combo_t key_combos[] = {
    COMBO(cmb_we, KC_HYPR),
    COMBO(cmb_io, KC_HYPR),
    COMBO(cmb_sd, KC_ENT),
    COMBO(cmb_df, KC_TAB),
    COMBO(cmb_jk, KC_ESC),
    COMBO(cmb_kl, KC_BSPC),
    COMBO(cmb_sd2, KC_ENT),
    COMBO(cmb_df2, KC_TAB),
    COMBO(cmb_jk2, KC_ESC),
    COMBO(cmb_kl2, KC_BSPC),
    COMBO(cmb_thumbs, NORM_TG),
};

// Only the thumb combo works on _NORM, so W+E and I+O stay plain letters there.
bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    return combo->keycode == NORM_TG || !layer_state_is(_NORM);
}

// ┌─────────────────────────────────────────────────┐
// │ t a p   d a n c e                               │
// └─────────────────────────────────────────────────┘

// tap: alt+space, double tap: caps lock, hold: ctrl+space
static bool caps_held = false;

static void caps_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count >= 2) {
        tap_code(KC_CAPS);
    } else if (state->pressed) {
        caps_held = true;
        register_code16(C(KC_SPC));
    } else {
        tap_code16(A(KC_SPC));
    }
}

static void caps_reset(tap_dance_state_t *state, void *user_data) {
    if (caps_held) {
        caps_held = false;
        unregister_code16(C(KC_SPC));
    }
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_CAPS] = ACTION_TAP_DANCE_FN_ADVANCED(NULL, caps_finished, caps_reset),
};

// ┌─────────────────────────────────────────────────┐
// │ k e y m a p s                                   │
// └─────────────────────────────────────────────────┘

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

   // base layer, matches ~/.config/kanata/conf.kbd
   [_MAC] = LAYOUT(
 //╷         ╷         ╷         ╷         ╷         ╷         ╷╷         ╷         ╷         ╷         ╷         ╷         ╷
              KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,      KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,
              CTL_A,    ALT_S,    GUI_D,    SHT_F,    NUM_G,     FUNC_H,   SHT_J,    GUI_K,    ALT_L,    CTL_SC,
    CAPS_TD,  MED_Z,    KC_X,     KC_C,     MEH_V,    KC_B,      KC_N,     MEH_M,    KC_COMM,  KC_DOT,   MED_SL,   KC_QUOT,
                                  VIM_ESC,  SYM_SP,   INNER,     INNER,    SYM_SP,   MSE_CAP
 ),

   // same as _MAC with ctrl and gui swapped on the home row
   [_QWERTY] = LAYOUT(
 //╷         ╷         ╷         ╷         ╷         ╷         ╷╷         ╷         ╷         ╷         ╷         ╷         ╷
              KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,      KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,
              GUI_A,    ALT_S,    CTL_D,    SHT_F,    NUM_G,     FUNC_H,   SHT_J,    CTL_K,    ALT_L,    GUI_SC,
    CAPS_TD,  MED_Z,    KC_X,     KC_C,     MEH_V,    KC_B,      KC_N,     MEH_M,    KC_COMM,  KC_DOT,   MED_SL,   KC_QUOT,
                                  VIM_ESC,  SYM_SP,   INNER,     INNER,    SYM_SP,   MSE_CAP
 ),

   // plain keys for gaming, toggled with both outer thumb keys
   [_NORM] = LAYOUT(
 //╷         ╷         ╷         ╷         ╷         ╷         ╷╷         ╷         ╷         ╷         ╷         ╷         ╷
              KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,      KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,
              KC_A,     KC_S,     KC_D,     KC_F,     KC_G,      KC_H,     KC_J,     KC_K,     KC_L,     KC_SCLN,
    KC_ESC,   KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,      KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  _______,
                                  _______,  KC_SPC,   _______,   _______,  KC_SPC,   _______
 ),

   // hold either middle thumb key (space)
   [_SYMBOL] = LAYOUT(
 //╷         ╷         ╷         ╷         ╷         ╷         ╷╷         ╷         ╷         ╷         ╷         ╷         ╷
              KC_EXLM,  KC_AT,    KC_HASH,  KC_DLR,   KC_PERC,   KC_CIRC,  KC_AMPR,  KC_ASTR,  KC_LPRN,  KC_RPRN,
              KC_PIPE,  KC_EQL,   KC_MINS,  KC_PLUS,  KC_UNDS,   KC_GRV,   KC_TILD,  KC_COLN,  KC_QUOT,  KC_DQUO,
    _______,  _______,  KC_BSLS,  KC_LCBR,  KC_RCBR,  KC_LT,     KC_GT,    KC_LBRC,  KC_RBRC,  KC_QUES,  _______,  _______,
                                  _______,  _______,  _______,   _______,  _______,  _______
 ),

   // hold G
   [_NUM] = LAYOUT(
 //╷         ╷         ╷         ╷         ╷         ╷         ╷╷         ╷         ╷         ╷         ╷         ╷         ╷
              _______,  _______,  _______,  _______,  _______,   _______,  KC_7,     KC_8,     KC_9,     _______,
              _______,  _______,  _______,  _______,  _______,   _______,  KC_4,     KC_5,     KC_6,     KC_0,
    _______,  _______,  _______,  _______,  _______,  _______,   _______,  KC_1,     KC_2,     KC_3,     _______,  _______,
                                  _______,  _______,  _______,   _______,  _______,  _______
 ),

   // hold H
   [_FUNC] = LAYOUT(
 //╷         ╷         ╷         ╷         ╷         ╷         ╷╷         ╷         ╷         ╷         ╷         ╷         ╷
              KC_F1,    KC_F2,    KC_F3,    KC_F4,    XXXXXXX,   _______,  _______,  _______,  _______,  _______,
              KC_F5,    KC_F6,    KC_F7,    KC_F8,    XXXXXXX,   _______,  _______,  _______,  _______,  _______,
    XXXXXXX,  KC_F9,    KC_F10,   KC_F11,   KC_F12,   XXXXXXX,   _______,  _______,  _______,  _______,  _______,  _______,
                                  _______,  _______,  _______,   _______,  _______,  _______
 ),

   // hold Z or /
   [_MEDIA] = LAYOUT(
 //╷         ╷         ╷         ╷         ╷         ╷         ╷╷         ╷         ╷         ╷         ╷         ╷         ╷
              QK_BOOT,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,   XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
              KC_MRWD,  KC_MPRV,  KC_MPLY,  KC_MNXT,  KC_MFFD,   KC_MUTE,  KC_VOLD,  KC_VOLU,  KC_BRID,  KC_BRIU,
    MAKE_H,   OS_SWAP,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,   XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,  XXXXXXX,
                                  _______,  _______,  _______,   _______,  _______,  _______
 ),

   // hold left outer thumb key
   [_VIMNAV] = LAYOUT(
 //╷         ╷         ╷         ╷         ╷         ╷         ╷╷         ╷         ╷         ╷         ╷         ╷         ╷
              _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,  _______,  _______,
              _______,  _______,  _______,  _______,  LN_BEG,    KC_LEFT,  KC_DOWN,  KC_UP,    KC_RGHT,  LN_END,
    _______,  _______,  _______,  _______,  _______,  _______,   _______,  _______,  _______,  _______,  _______,  _______,
                                  _______,  _______,  _______,   _______,  _______,  _______
 ),

   // hold right outer thumb key
   [_MOUSE] = LAYOUT(
 //╷         ╷         ╷         ╷         ╷         ╷         ╷╷         ╷         ╷         ╷         ╷         ╷         ╷
              _______,  MS_BTN4,  MS_UP,    MS_BTN5,  _______,   _______,  _______,  _______,  _______,  _______,
              TAB_PRV,  MS_LEFT,  MS_DOWN,  MS_RGHT,  TAB_NXT,   _______,  MS_BTN1,  MS_BTN3,  MS_BTN2,  _______,
    _______,  _______,  _______,  _______,  _______,  _______,   MS_WHLL,  MS_WHLU,  MS_WHLD,  MS_WHLR,  _______,  _______,
                                  _______,  _______,  _______,   _______,  _______,  _______
 )
};

// ┌─────────────────────────────────────────────────┐
// │ m a c r o s                                     │
// └─────────────────────────────────────────────────┘

static bool is_mac(void) {
    return get_highest_layer(default_layer_state) == _MAC;
}

// OS_SWAP replaces QMK's global ctrl/gui swap, so ignore any swap saved by older firmware.
void keyboard_post_init_user(void) {
    keymap_config.swap_lctl_lgui = false;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case INNER:
            if (record->event.pressed) {
                tap_code16(record->tap.count ? A(KC_SPC) : G(KC_ENT));
            }
            return false;

        case OS_SWAP:
            if (record->event.pressed) {
                set_single_persistent_default_layer(is_mac() ? _QWERTY : _MAC);
            }
            return false;

        case NORM_TG:
            if (record->event.pressed) {
                layer_invert(_NORM);
            }
            return false;

        case LN_BEG:
            if (record->event.pressed) {
                tap_code16(is_mac() ? G(KC_LEFT) : KC_HOME);
            }
            return false;

        case LN_END:
            if (record->event.pressed) {
                tap_code16(is_mac() ? G(KC_RGHT) : KC_END);
            }
            return false;

        case MAKE_H:
            if (record->event.pressed) {
                SEND_STRING ("qmk compile -kb totem -km default");
                tap_code(KC_ENTER);
            }
            return false;
    }
    return true;
}
