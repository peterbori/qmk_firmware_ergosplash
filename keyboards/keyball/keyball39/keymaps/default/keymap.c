/*
Copyright 2022 @Yowkees
Copyright 2022 MURAOKA Taro (aka KoRoN, @kaoriya)

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H

#include "quantum.h"

#include "keymap_hungarian.h"
#include "os_detection.h"

enum layers {
    _BASE = 0,
    _NAV,
	_FUN,
    _SYMB,
    _NUM,
    _HUN,
	_LCK,
};

// Aliases for readability
#define BASE     DF(_BASE)
#define NAV      MO(_NAV)
#define FUN      MO(_FUN)
#define SYMB     MO(_SYMB)
#define NUM      MO(_NUM)
#define HUN      MO(_HUN)
#define LCK      MO(_LCK)


// ******** BASE *************
// Left-hand home row mods
#define RALT_W  RALT_T(KC_W)
#define GUI_A   LGUI_T(KC_A)
#define ALT_S   LALT_T(KC_S)
#define CTL_D   LCTL_T(KC_D)
#define SFT_F   LSFT_T(KC_F)

// Right-hand home row mods
#define SFT_J   RSFT_T(KC_J)
#define CTL_K   RCTL_T(KC_K)
#define ALT_L   LALT_T(KC_L)
#define GUI_P   RGUI_T(KC_P)
#define RALT_O  RALT_T(KC_O)
#define LCK_H   LT(LCK, KC_H)

//********* NAV *************
// Left-hand home row mods
#define LA_BTN1    LALT(KC_BTN1)
#define SH_BTN1    S(KC_BTN1)

//********* FUNC *************
// Left-hand home row mods
#define GUI_F1   LGUI_T(KC_F1)
#define ALT_F2   LALT_T(KC_F2)
#define CTL_F3   LCTL_T(KC_F3)
#define SFT_F4   LSFT_T(KC_F4)

// Right-hand home row mods
#define SFT_F7   RSFT_T(KC_F7)
#define CTL_F8   RCTL_T(KC_F8)
#define ALT_F9   LALT_T(KC_F9)
#define GUI_F10  RGUI_T(KC_F10)

//********* SYMB *************
#define CT_LPRN LCTL_T(HU_LPRN)
#define CT_RCBR RCTL_T(HU_RCBR)

//******** NUMBERS **********
// Left-hand home row mods
#define GUI_1    LGUI_T(HU_1)
#define ALT_2    LALT_T(HU_2)
#define CTL_3    LCTL_T(HU_3)
#define SFT_4    LSFT_T(HU_4)

// Right-hand home row mods
#define SFT_7    RSFT_T(HU_7)
#define CTL_8    RCTL_T(HU_8)
#define ALT_9    LALT_T(HU_9)
#define GUI_0    RGUI_T(HU_0)

// Thumbcluster
#define TAB_SYM   LT(SYMB, KC_TAB)
#define SPC_NAV   LT(NAV, KC_SPC)
#define SPC_HUN   LT(HUN, KC_SPC)
#define BSPC_HUN  LT(HUN, KC_BACKSPACE)

// Shortcuts
#define UC_COPY LCTL(KC_C)
#define UC_PSTE LCTL(KC_V)
#define UC_CUT  LCTL(KC_X)
#define UC_OSFT OSM(MOD_LSFT)
#define UC_PSCR LGUI(LSFT(KC_S))

//******** LOCK **********
#define LNAV     TT(_NAV)
#define LFUN     TT(_FUN)
#define LSYMB    TT(_SYMB)
#define LNUM     TT(_NUM)
#define LHUN     TT(_HUN)

const key_override_t kcbkspc_key_override = ko_make_basic(MOD_MASK_SHIFT, KC_BACKSPACE,  KC_DEL);   // backspace
const key_override_t kcbkspc2_key_override = ko_make_basic(MOD_MASK_SHIFT, BSPC_HUN,  KC_DEL);      // backspace
const key_override_t maclock_key_override = ko_make_basic(MOD_MASK_CTRL, KC_L, LGUI(LCTL(KC_Q)));  // lock mac with WIN+L

const key_override_t *key_overrides_mac[] = {
    &kcbkspc_key_override,
    &kcbkspc2_key_override,
    &maclock_key_override,
    NULL // Null-terminated array
};

const key_override_t *key_overrides_other[] = {
    &kcbkspc_key_override,
    &kcbkspc2_key_override,
    NULL // Null-terminated array
};

enum custom_keycodes {
    DBLCLK = SAFE_RANGE,
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
    case DBLCLK:
        if (record->event.pressed) {
		    SEND_STRING(SS_TAP(X_BTN1) SS_DELAY(15) SS_TAP(X_BTN1));
        }
        break;
    }
    return true;
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  // keymap for default
// /*
//  * Base Layer
//  *
//  *                 ,----------------------------------.                                               ,----------------------------------.
//  *                 |   Q  |   W  |   E  |   R  |   T  |                                               |   Y  |   U  |   I  |   O  |   P  |      
//  *                 |      | RALT |      |      |      |                                               |      |      |      | RALT |      |      
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |   A  |   S  |   D  |   F  |   G  |                                               |   H  |   J  |   K  |   L  |  P   |
//  *                 |  GUI | LALT | LCTL | LSFT |      |                                               | LOCK | LSFT | LCTL |  ALT |  GUI |
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |   Z  |   X  |   C  |   V  |   B  |                                               |   N  |   M  |  , < |  . > |  Q   |
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |
//  *                 |---------------------------+------+------.                                 ,------+------+---------------------------'
//  *                 | Mouse| Mouse| Mouse|      | Space| TAB  |                                 |      |BckSpc|
//  *                 | Right|Middle| Left | SYMB | NAVR | FUN  |                                 | NUM  | HUN  |
//  *                 `-----------------------------------------'                                 `-------------'
//  */
    [_BASE] = LAYOUT(
               KC_Q   , RALT_W , KC_E   , KC_R   , KC_T   ,                                        KC_Y   , KC_U   , KC_I   , RALT_O , KC_P,
               GUI_A  , ALT_S  , CTL_D  , SFT_F  , KC_G   ,                                        LCK_H  , SFT_J  , CTL_K  , ALT_L  , GUI_P,
               KC_Z   , KC_X   , KC_C   , KC_V   , KC_B   ,                                        KC_N   , KC_M   , KC_COMM, KC_DOT , KC_Q,
               KC_BTN2, KC_BTN3, KC_BTN1, FUN    , SPC_NAV, TAB_SYM,                      NUM    , BSPC_HUN, QK_REBOOT
    ),

// /*
//  * Navigation Layer (Right)
//  *
//  *                 ,----------------------------------.                                               ,----------------------------------.
//  *                 |      |      |      |      |      |                                               | Home | PgDn | PgUp | End  |      |      
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |      
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |      | Mouse| Mouse| Mouse|      |                                               |  ←   |   ↓  |   ↑  |   →  | ESC  |
//  *                 |      | Right|Middle| Left |      |                                               |      |      |      |      |      |
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |      |      |      |      |      |                                               |      | WH_D | WH_U |      |      |
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |
//  *                 `---------------------------+------+------.                          ,-------------+------+---------------------------'
//  *                                      |      |******|      |                          |  ENT |BckSpc
//  *                                      |      |******|      |                          |      |      |
//  *                                      `--------------------'                          `-------------'
//  */
    [_NAV] = LAYOUT(
               _______, KC_BTN2, KC_BTN3, DBLCLK , SH_BTN1,                                        KC_HOME, KC_PGDN, KC_PGUP, KC_END , _______,
               _______, KC_BTN2, KC_BTN3, KC_BTN1, LA_BTN1,                                        KC_LEFT, KC_DOWN, KC_UP  , KC_RGHT, KC_ESC ,
               _______, KC_LALT, KC_LCTL, KC_LSFT, _______,                                        _______, KC_WH_D, KC_WH_U, _______, _______,
               _______, _______, _______, _______, _______, _______,                       KC_ENT , KC_BACKSPACE, _______
    ),
// /*
//  * Layer Function
//  *
//  *                 ,----------------------------------.                                               ,----------------------------------.
//  *                 |      |      |      |Print |      |                                               | Mute |VolDn |VolUp | F15  |      |      
//  *                 |      |      |      |Screen|      |                                               |      |      |      |      |      |      
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |  F1  |  F2  |  F3  |  F4  |  F5  |                                               |  F6  |  F7  |  F8  |  F9  |  F10 |
//  *                 |  GUI | LALT | LCTL | LSFT |      |                                               |      | LSFT | LCTL |  ALT |  GUI |
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |      | F10  | F11  | F12  |      |                                               | Play |M Prev|M Next| F13  | F14  |
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |
//  *                 `---------------------------+------+------.                                 ,------+------+---------------------------'
//  *                                      |******|      |      |                                 |      |      |
//  *                                      |******|      |      |                                 |      |      |
//  *                                      `--------------------'                                 `-------------'
//  */
     [_FUN] = LAYOUT(
                _______, _______, _______, UC_PSCR, _______,                                        KC_MUTE, KC_VOLD, KC_VOLU, KC_F15, _______,
                GUI_F1 , ALT_F2 , CTL_F3 , SFT_F4 , KC_F5  ,                                        KC_F6  , SFT_F7 , CTL_F8 , ALT_F9 , GUI_F10,
                _______, KC_F10	, KC_F11 , KC_F12 , _______,                                        KC_MPLY, KC_MPRV, KC_MNXT, KC_F13 , KC_F14,
                _______, _______, _______, _______, _______, _______,                      _______, _______, _______
     ),


// /*
//  * Symbol layer
//  *
//  *                 ,----------------------------------.                                               ,----------------------------------.
//  *                 |   \  |   |  |  <   |   >  |      |                                               |      |  €   |  (   |  )   |      |      
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |      
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |   \  |      |      |  [   |  ]   |                                               |      |      |      |  -   |  $   |
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |      |   #  |   &  |   @  |   {  |                                               |   }  |      |  ;   |  _   |  *   |
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |
//  *                 `---------------------------+------+------.                                 ,------+------+---------------------------'
//  *                                      |      |      |******|                                 |      |      |
//  *                                      |      |      |******|                                 |      |      |
//  *                                      `--------------------'                                 `-------------'
//  */

     [_SYMB] = LAYOUT(
                HU_BSLS, HU_PIPE, HU_LABK, HU_RABK, _______,                                        _______, HU_EURO, HU_LPRN, HU_RPRN, _______,
                HU_BSLS, _______, _______, HU_LBRC, HU_RBRC,                                        _______, _______, _______, HU_MINS, HU_DLR ,
                _______, HU_HASH, HU_AMPR, HU_AT  , HU_LCBR,                                        HU_RCBR, _______, HU_SCLN, HU_UNDS, HU_ASTR,
                _______, _______, _______, _______, KC_SPC , _______,                       _______ , _______, _______
     ),
	 
// /*
//  * Number Layer
//  *
//  *                 ,----------------------------------.                                               ,----------------------------------.
//  *                 |   ~  |   ˇ  |   ^  |   ˘  |  °   |                                               |   ˛  |   `  |  ˙   |  ´   |      |      
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |      
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |   1  |   2  |   3  |   4  |   5  |                                               |   6  |   7  |   8  |  9   |  0   |
//  *                 | GUI  | LALT | LCTL | LSFT |      |                                               |      | LSFT | LCTL | ALT  | GUI  |
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |   '  |   "  |   +  |   !  |  %   |                                               |   /  |   =  |   (  |  )   |  §   |
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |
//  *                 `---------------------------+------+------.                                 ,------+------+---------------------------'
//  *                                      |      |      |      |                                 |******|      |
//  *                                      |      |      |      |                                 |******|      |
//  *                                      `--------------------'                                 `-------------'
//  */
    [_NUM] = LAYOUT(
               HU_TILD, HU_CARN, HU_CIRC, HU_BREV, HU_RNGA,                                        HU_OGON, HU_GRV , HU_DOTA, HU_ACUT, _______,
               GUI_1  , ALT_2  , CTL_3  , SFT_4  , HU_5   ,                                        HU_6,    SFT_7  , CTL_8  , ALT_9  , GUI_0  ,
               HU_QUOT, HU_DQUO, HU_PLUS, HU_EXLM, HU_PERC,                                        HU_SLSH, HU_EQL , HU_LPRN, HU_RPRN, HU_SECT,
               _______, _______, _______, _______, KC_SPC , KC_TAB,                     _______ , KC_BACKSPACE, _______
    ),

// /*
//  * Hungarian Layer
//  *
//  *                 ,----------------------------------.                                               ,----------------------------------.
//  *                 |      |  Ó   |  É   |  Ú   |      |                                               |      |      |      |      |      |      
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |      
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |  Á   |  Ö   |  Í   |  Ü   |      |                                               |      |      |      |      |      |
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |      |  Ő   |      |  Ű   |      |                                               |      |      |      |      |      |
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |
//  *                 `---------------------------+------+------.                                 ,------+------+---------------------------'
//  *                                      |      |      |      |                                 |      |******|
//  *                                      |      |      |      |                                 |      |******|
//  *                                      `--------------------'                                 `-------------'
//  */
    [_HUN] = LAYOUT(
               _______, HU_OACU, HU_EACU, HU_UACU, _______,                                        _______, _______, _______, _______, _______,
               HU_AACU, HU_ODIA, HU_IACU, HU_UDIA, _______,                                        _______, _______, _______, _______, _______,
               _______, HU_ODAC, _______, HU_UDAC, _______,                                        _______, _______, _______, _______, _______,
               _______, _______, _______, _______, _______, _______,                     _______ , _______, _______
    ),
	
// /*
//  * Lock Layer
//  *
//  *                 ,----------------------------------.                                               ,----------------------------------.
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |      
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |      
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |      |      |      |      |      |                                               |******|      |      |      |      |
//  *                 |      |      |      |      |      |                                               |******      |      |      |      |      |
//  *                 |------+------+------+------+------|                                               |------+------+------+------+------|
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |
//  *                 |      |      |      |      |      |                                               |      |      |      |      |      |
//  *                 `---------------------------+------+------.                                 ,------+------+---------------------------'
//  *                                      | LOCK | LOCK | LOCK |                                 | LOCK | LOCK |
//  *                                      |  FUN |  NAV | SYMB |                                 |  NUM | HUN  |
//  *                                      `--------------------'                                 `-------------'
//  */
    [_LCK] = LAYOUT(
               _______, _______, _______, _______, _______,                                        _______, _______, _______, _______, _______,
               _______, _______, _______, _______, _______,                                        _______, _______, _______, _______, _______,
               _______, _______, _______, _______, _______,                                        _______, _______, _______, _______, _______,
               _______, _______, _______, LFUN   , LNAV   , LSYMB  ,                     LNUM    , LHUN   , _______
    ),
};
// clang-format on

layer_state_t layer_state_set_user(layer_state_t state) {
    // Auto enable scroll mode when the highest layer is 3
    //keyball_set_scroll_mode(get_highest_layer(state) == 3);
    return state;
}

#ifdef OLED_ENABLE

#    include "lib/oledkit/oledkit.h"

void oledkit_render_info_user(void) {
    keyball_oled_render_keyinfo();
    keyball_oled_render_ballinfo();
    keyball_oled_render_layerinfo();
}
#endif

uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case GUI_A:
        case GUI_P:
        case GUI_F1:
        case GUI_F10:
        case GUI_1:
        case GUI_0:
            return TAPPING_TERM + 150;
        default:
            return TAPPING_TERM;
    }
}

void matrix_init_user(void) {
    os_variant_t detected_os = detected_host_os();

    if (detected_os == OS_MACOS) {
        key_overrides = key_overrides_mac;
    } else {
        key_overrides = key_overrides_other;
    }
}

