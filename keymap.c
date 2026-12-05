#include QMK_KEYBOARD_H
#include "quantum.h"
#include "transactions.h"
#include "usb_device_state.h"

#include <string.h>

enum layers {
    MAC_BASE = 0,
    MAC_SYMBOL,
    MAC_NAVIGATION,
    WIN_BASE,
    WIN_SYMBOL,
    WIN_NAVIGATION,
    OPTIONS,
};

enum combos {
    MAC_AZ_UNDO,
    MAC_SW_ALFRED_SNIPPET,
    MAC_SX_CUT,
    MAC_DC_COPY,
    MAC_FR_ALFRED_PASTE,
    MAC_FV_PASTE,
    MAC_QA_MISSION_CTRL,
    WINMAC_SCLN_QUOT_ENT,
    WINMAC_DF_CTRL,
    WINMAC_JK_CTRL,
    WINMAC_MCOMMA_ALT,
    WINMAC_CV_ALT,
    WIN_AZ_UNDO,
    WIN_SX_CUT,
    WIN_DC_COPY,
    WIN_FR_CLIP_HISTORY,
    WIN_FV_PASTE,
};

enum insomnia {
    INSOMNIA,
};

enum tapdances {
    TD_MEDIA_NEXT,
    TD_MEDIA_PREV,
    TD_MEDIA_MUTE,
    TD_MEDIA_PLAY,
};

tap_dance_action_t tap_dance_actions[] = {
    [TD_MEDIA_NEXT] = ACTION_TAP_DANCE_DOUBLE(KC_AUDIO_VOL_UP, KC_MFFD),
    [TD_MEDIA_PREV] = ACTION_TAP_DANCE_DOUBLE(KC_AUDIO_VOL_DOWN, KC_MRWD),
    [TD_MEDIA_MUTE] = ACTION_TAP_DANCE_DOUBLE(KC_NO, KC_AUDIO_MUTE),
    [TD_MEDIA_PLAY] = ACTION_TAP_DANCE_DOUBLE(KC_NO, KC_MPLY),
};

const uint16_t PROGMEM mac_az_combo[] = {KC_A, KC_Z, COMBO_END};
const uint16_t PROGMEM mac_sx_combo[] = {KC_S, KC_X, COMBO_END};
const uint16_t PROGMEM mac_sw_combo[] = {KC_S, KC_W, COMBO_END};
const uint16_t PROGMEM mac_dc_combo[] = {KC_D, KC_C, COMBO_END};
const uint16_t PROGMEM mac_fv_combo[] = {KC_F, KC_V, COMBO_END};
const uint16_t PROGMEM mac_fr_combo[] = {KC_F, KC_R, COMBO_END};
const uint16_t PROGMEM mac_qa_combo[] = {KC_Q, KC_A, COMBO_END};
const uint16_t PROGMEM winmac_scln_quot_ent[] = {KC_SCLN, KC_QUOT, COMBO_END};
const uint16_t PROGMEM winmac_df_combo[] = {KC_D, KC_F, COMBO_END};
const uint16_t PROGMEM winmac_jk_combo[] = {KC_J, KC_K, COMBO_END};
const uint16_t PROGMEM winmac_mcomma_combo[] = {KC_M, KC_COMMA, COMBO_END};
const uint16_t PROGMEM winmac_cv_combo[] = {KC_C, KC_V, COMBO_END};
const uint16_t PROGMEM win_az_combo[] = {KC_A, KC_Z, COMBO_END};
const uint16_t PROGMEM win_sx_combo[] = {KC_S, KC_X, COMBO_END};
const uint16_t PROGMEM win_dc_combo[] = {KC_D, KC_C, COMBO_END};
const uint16_t PROGMEM win_fr_combo[] = {KC_F, KC_R, COMBO_END};
const uint16_t PROGMEM win_fv_combo[] = {KC_F, KC_V, COMBO_END};

combo_t key_combos[COMBO_COUNT] = {
  [MAC_AZ_UNDO] = COMBO(mac_az_combo, LGUI(KC_Z)),
  [MAC_SW_ALFRED_SNIPPET] = COMBO(mac_sw_combo, LSG(KC_W)),
  [MAC_SX_CUT] = COMBO(mac_sx_combo, LGUI(KC_X)),
  [MAC_DC_COPY] = COMBO(mac_dc_combo, LGUI(KC_C)),
  [MAC_FR_ALFRED_PASTE] = COMBO(mac_fr_combo, LSG(KC_V)),
  [MAC_FV_PASTE] = COMBO(mac_fv_combo, LGUI(KC_V)),
  [MAC_QA_MISSION_CTRL] = COMBO(mac_qa_combo, LCTL(KC_UP)),
  [WINMAC_SCLN_QUOT_ENT] = COMBO(winmac_scln_quot_ent, (KC_ENT)),
  [WINMAC_DF_CTRL] = COMBO(winmac_df_combo, LCTL_T(KC_LCTL)),
  [WINMAC_JK_CTRL] = COMBO(winmac_jk_combo, LCTL_T(KC_LCTL)),
  [WINMAC_MCOMMA_ALT] = COMBO(winmac_mcomma_combo, LALT_T(KC_LALT)),
  [WINMAC_CV_ALT] = COMBO(winmac_cv_combo, LALT_T(KC_LALT)),
  [WIN_AZ_UNDO] = COMBO(win_az_combo, RCTL(KC_Z)),
  [WIN_SX_CUT] = COMBO(win_sx_combo, RCTL(KC_X)),
  [WIN_DC_COPY] = COMBO(win_dc_combo, RCTL(KC_C)),
  [WIN_FV_PASTE] = COMBO(win_fv_combo, RCTL(KC_V)),
  [WIN_FR_CLIP_HISTORY] = COMBO(win_fr_combo, LGUI(KC_V)),
};

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [MAC_BASE] = LAYOUT_universal(
    KC_GRV,KC_1,KC_2,KC_3,KC_4,KC_5,KC_6,KC_7,KC_8,KC_9,KC_0,KC_BSPC,
    KC_TAB,KC_Q,KC_W,KC_E,KC_R,KC_T,KC_Y,KC_U,KC_I,KC_O,KC_P,KC_DEL,
    ALL_T(KC_ESC),KC_A,KC_S,KC_D,KC_F,KC_G,KC_H,KC_J,KC_K,KC_L,KC_SCLN,KC_QUOT,
    KC_LSFT,KC_Z,KC_X,KC_C,KC_V,KC_B,LCTL_T(KC_SPC),LALT_T(KC_MINS),KC_N,KC_M,KC_COMM,KC_DOT,KC_SLSH,KC_BSLS,
    KC_NO,KC_NO,MEH_T(KC_F13),KC_LGUI,QK_LEAD,KC_ENT,TT(2),MO(1),KC_SPC,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO
  ),

  [MAC_SYMBOL] = LAYOUT_universal(
    KC_F1,KC_F2,KC_F3,KC_F4,KC_F5,KC_F6,KC_F7,KC_F8,KC_F9,KC_F10,KC_F11,KC_TRNS,
    KC_TILDE,KC_1,KC_2,KC_3,KC_4,KC_5,KC_6,KC_7,KC_8,KC_9,KC_0,KC_TRNS,
    KC_GRV,KC_EXLM,KC_AT,KC_HASH,KC_DLR,KC_PERC,KC_CIRC,KC_AMPR,KC_ASTR,KC_LPRN,KC_RPRN,KC_MINS,
    KC_LSFT,KC_LPRN,KC_RPRN,KC_LBRC,KC_RBRC,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_COMM,KC_DOT,KC_SLSH,KC_EQL,
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,TO(0),KC_TRNS,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO
  ),

  [MAC_NAVIGATION] = LAYOUT_universal(
    KC_NO, MEH(KC_1),MEH(KC_2),KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_TRNS,
    KC_NO, MEH(KC_Q), MEH(KC_W), KC_NO, KC_NO, KC_NO, LGUI(KC_LEFT), LCTL(KC_TAB), KC_PGUP, LGUI(KC_RIGHT), KC_NO, KC_BSPC,
    KC_LGUI, MEH(KC_A), MEH(KC_S), SCRL_MO, KC_BTN1, KC_NO, KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, LCTL(KC_B), LSG(KC_4),
    KC_LSFT, MEH(KC_Z), MEH(KC_X), SCRL_MO_HOR, KC_BTN2, KC_NO, KC_NO, KC_NO, LSA(KC_LEFT), RCS(KC_TAB), KC_PGDN, LSA(KC_RIGHT), TD(TD_MEDIA_PREV), TD(TD_MEDIA_NEXT),
    KC_NO,KC_NO,KC_NO,KC_LGUI,KC_NO,KC_NO,TO(0), TO(6),KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO
  ),

  [WIN_BASE] = LAYOUT_universal(
    KC_GRV,KC_1,KC_2,KC_3,KC_4,KC_5,KC_6,KC_7,KC_8,KC_9,KC_0,KC_BSPC,
    KC_TAB, KC_Q, KC_W, KC_E, KC_R, KC_T, KC_Y, KC_U, KC_I, KC_O, KC_P, KC_DEL,
    LGUI_T(KC_ESC), KC_A, KC_S, KC_D, KC_F, KC_G, KC_H, KC_J, KC_K, KC_L, KC_SCLN, KC_QUOT,
    KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B, LCTL_T(KC_SPC), LALT_T(KC_MINS), KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_BSLS,
    KC_NO,KC_NO,KC_MEH, KC_LWIN, QK_LEAD, KC_ENT, TT(5), MO(4), KC_SPC, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
  ),

  [WIN_SYMBOL] = LAYOUT_universal(
    KC_F1,KC_F2,KC_F3,KC_F4,KC_F5,KC_F6,KC_F7,KC_F8,KC_F9,KC_F10,KC_F11,KC_TRNS,
    KC_TILDE, KC_1, KC_2, KC_3, KC_4, KC_5, KC_6, KC_7, KC_8, KC_9, KC_0, KC_TRNS,
    KC_GRV, KC_EXLM, KC_AT, KC_HASH, KC_DLR, KC_PERC, KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_MINS,
    KC_LSFT, KC_LPRN, KC_RPRN, KC_LBRC, KC_RBRC, KC_NO, KC_TRNS, KC_TRNS, KC_TRNS, KC_TRNS, KC_COMM, KC_DOT, KC_SLSH, KC_EQL,
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,TO(3),KC_TRNS,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO
  ),

  [WIN_NAVIGATION] = LAYOUT_universal(
    KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_TRNS,
    KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, LSG(KC_RIGHT), LALT(KC_LEFT), LCTL(KC_TAB), KC_PGUP, LALT(KC_RIGHT), KC_NO, KC_BSPC,
    KC_NO, KC_NO, KC_NO, SCRL_MO, KC_BTN1, KC_NO, KC_LEFT, KC_DOWN, KC_UP, KC_RGHT, LCTL(KC_B), LSG(KC_S),
    KC_LSFT, KC_NO, KC_NO, SCRL_MO_HOR, KC_BTN2, KC_NO, KC_LCTL, KC_NO, RCS(KC_LEFT), RCS(KC_TAB), KC_PGDN, RCS(KC_RIGHT), TD(TD_MEDIA_PREV), TD(TD_MEDIA_NEXT),
    KC_NO, KC_NO, KC_NO, KC_LGUI, KC_NO, KC_NO, TO(3), TO(6), KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO
  ),

  [OPTIONS] = LAYOUT_universal(
    TO(0),TO(3),KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_NO,KC_TRNS,
    UG_TOGG, KC_Q, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO,
    KC_NO, KC_A, KC_NO, SCRL_MO, KC_BTN1, KC_NO, KC_NO, KC_BTN1, SCRL_MO, KC_NO, KC_NO, KC_NO,
    KC_LSFT, KC_NO, KC_NO, SCRL_MO_HOR, KC_BTN2, KC_NO, KC_LCTL, INSOMNIA, KC_NO, KC_BTN2, SCRL_MO_HOR, KC_NO, KC_NO, KC_NO,
    KC_NO, KC_NO, KC_NO, KC_LGUI, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO, KC_NO
  ),

};

#ifdef OLED_ENABLE

#include "lib/oledkit/oledkit.h"
#include "oled_artwork.h"

static bool oled_render_active;

static const uint8_t *const oled_layer_art[] = {
    [MAC_BASE]       = oled_art_macos,
    [MAC_SYMBOL]     = oled_art_symbols,
    [MAC_NAVIGATION] = oled_art_navigation,
    [WIN_BASE]       = oled_art_windows,
    [WIN_SYMBOL]     = oled_art_symbols,
    [WIN_NAVIGATION] = oled_art_navigation,
    [OPTIONS]        = oled_art_options,
};

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    // Preserve the secondary OLED rotation and flip the right OLED.
    return (!is_keyboard_master() || !is_keyboard_left()) ? OLED_ROTATION_180 : rotation;
}

void oledkit_render_info_user(void) {
    keyball_oled_render_keyinfo();
    keyball_oled_render_ballinfo();
    keyball_oled_render_layerinfo();
}

void oledkit_render_logo_user(void) {
    // RGBLIGHT_SPLIT sends these layer flags to the secondary OLED's half.
    uint8_t layer = ARRAY_SIZE(oled_layer_art) - 1;
    while (layer > MAC_BASE && !rgblight_get_layer_state(layer)) {
        --layer;
    }

    static const uint8_t *last_art;
    static uint32_t last_shift;
    static int16_t offset;
    static int8_t direction = 1;
    const uint8_t *art = oled_layer_art[layer];
    const uint32_t now = timer_read32();
    const bool moved = last_art && TIMER_DIFF_32(now, last_shift) >= KEYBALL_OLED_SHIFT_INTERVAL;
    if (!last_art || moved) {
        last_shift = now;
    }
    if (moved) {
        offset += direction;
        if (offset == KEYBALL_OLED_SHIFT_PIXELS || offset == -KEYBALL_OLED_SHIFT_PIXELS) {
            direction = -direction;
        }
    } else if (art == last_art) {
        return;
    }
    last_art = art;

    // Shift from the original bitmap, zeroing the vacated columns of each page.
    for (uint16_t page = 0; page < OLED_MATRIX_SIZE; page += OLED_DISPLAY_WIDTH) {
        for (uint16_t x = 0; x < OLED_DISPLAY_WIDTH; ++x) {
            const int16_t source_x = (int16_t)x - offset;
            const uint8_t pixels = source_x >= 0 && source_x < OLED_DISPLAY_WIDTH ? pgm_read_byte(&art[page + source_x]) : 0;
            oled_write_raw_byte((char)pixels, page + x);
        }
    }
}

bool oled_task_user(void) {
    if (!oled_render_active) {
        return false;
    }

    if (is_keyboard_master()) {
        oledkit_render_info_user();
    } else {
        oledkit_render_logo_user();
    }
    return true;
}
#endif

bool is_insomnia_active = false;
bool is_macro_active = false;
bool insomnia_direction = false; // used to alternate direction
uint16_t insomnia_frequency = 2000; // how often to move the mouse (5 seconds)
uint16_t insomnia_timer = 0;

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case INSOMNIA:
            if (record->event.pressed) {
                if (layer_state_is(MAC_BASE)) {
                    break;
                } else if (layer_state_is(WIN_BASE)) {
                    break;
                } else if (layer_state_is(OPTIONS)) {
                    is_insomnia_active = !is_insomnia_active;
                }
            }
            break;
        case TO(0):
            if (record->event.pressed) {
                is_insomnia_active = false;
            }
            break;
        case TO(3):
            if (record->event.pressed) {
                is_insomnia_active = false;
            }
            break;
    }
    return true;
}

void matrix_scan_user(void) {
    if (is_keyboard_master()) {
        // initialize timer on master half only, remove if statement above for non-split
        if (insomnia_timer == 0) insomnia_timer = timer_read();
    };

    if (layer_state_is(OPTIONS) && is_insomnia_active) {
        if (timer_elapsed(insomnia_timer) > insomnia_frequency) {
            insomnia_timer = timer_read();
            if (insomnia_direction) {
                tap_code(KC_MS_L);
            } else {
                tap_code(KC_MS_R);
            }
            insomnia_direction = !insomnia_direction;
        }
    };
}

void leader_end_user(void) {
    // tmux open new window
    if (leader_sequence_one_key(KC_C)) {
        tap_code16(C(KC_B));
        tap_code16(KC_C);
    // tmux rename current window
    } else if (leader_sequence_one_key(KC_COMMA)) {
        tap_code16(C(KC_B));
        tap_code16(KC_COMMA);
    // tmux close current window
    } else if (leader_sequence_one_key(KC_X)) {
        tap_code16(C(KC_B));
        tap_code16(KC_X);
    // tmux split horizontal window
    } else if (leader_sequence_one_key(KC_Z)) {
        tap_code16(C(KC_B));
        SEND_STRING("\"");
    // tmux split vertical window
    } else if (leader_sequence_one_key(KC_V)) {
        tap_code16(C(KC_B));
        tap_code16(KC_PERC);
    // tmux move to previous window
    } else if (leader_sequence_one_key(KC_H)) {
        tap_code16(C(KC_B));
        tap_code16(KC_P);
    // tmux move to next window
    } else if (leader_sequence_one_key(KC_L)) {
        tap_code16(C(KC_B));
        tap_code16(KC_N);
    // tmux move up a pane
    } else if (leader_sequence_one_key(KC_K)) {
        tap_code16(C(KC_B));
        tap_code16(KC_UP);
    // tmux move down a pane
    } else if (leader_sequence_one_key(KC_J)) {
        tap_code16(C(KC_B));
        tap_code16(KC_DOWN);
    // tmux detach session
    } else if (leader_sequence_one_key(KC_D)) {
        tap_code16(C(KC_B));
        tap_code16(KC_D);
    // tmux enter copy mode
    } else if (leader_sequence_one_key(KC_SLSH)) {
        tap_code16(C(KC_B));
        tap_code16(KC_LBRC);
    // tmux paste buffer in copy mode
    } else if (leader_sequence_one_key(KC_P)) {
        tap_code16(C(KC_B));
        tap_code16(KC_RBRC);
    // tmux move between windows
    } else if (leader_sequence_one_key(KC_O)) {
        tap_code16(C(KC_B));
        tap_code16(KC_O);
    // herdr new workspace
    } else if (leader_sequence_one_key(KC_N)) {
        tap_code16(C(KC_B));
        tap_code16(S(KC_N));
    // winmac: alt tab or gui tab
    } else if (leader_sequence_one_key(KC_TAB)) {
        if (layer_state_is(MAC_BASE)) {
            tap_code16(G(KC_TAB));
        };
        if (layer_state_is(WIN_BASE)) {
            tap_code16(A(KC_TAB));
        };
    // winmac: close window/tab
    } else if (leader_sequence_one_key(KC_W)) {
        if (layer_state_is(MAC_BASE)) {
            tap_code16(G(KC_W));
        };
        if (layer_state_is(WIN_BASE)) {
            tap_code16(C(KC_W));
        };
    // winmac: new tab
    } else if (leader_sequence_one_key(KC_T)) {
        if (layer_state_is(MAC_BASE)) {
            tap_code16(G(KC_T));
        };
        if (layer_state_is(WIN_BASE)) {
            tap_code16(C(KC_T));
        };
    // winmac: quit/close window
    } else if (leader_sequence_one_key(KC_Q)) {
        if (layer_state_is(MAC_BASE)) {
            tap_code16(G(KC_Q));
        };
        if (layer_state_is(WIN_BASE)) {
            tap_code16(A(KC_F4));
        };
    // winmac: refresh window
    } else if (leader_sequence_one_key(KC_R)) {
        if (layer_state_is(MAC_BASE)) {
            tap_code16(G(KC_R));
        };
        if (layer_state_is(WIN_BASE)) {
            tap_code16(KC_F5);
        };
    // winmac: url bar
    } else if (leader_sequence_one_key(KC_DOT)) {
        if (layer_state_is(MAC_BASE)) {
            tap_code16(G(KC_L));
        };
        if (layer_state_is(WIN_BASE)) {
            tap_code16(C(KC_L));
        };
    // winmac: open finder/explorer
    } else if (leader_sequence_one_key(KC_E)) {
        tap_code16(G(KC_E));
    // winmac: select all
    } else if (leader_sequence_one_key(KC_A)) {
        if (layer_state_is(MAC_BASE)) {
            tap_code16(G(KC_A));
        };
        if (layer_state_is(WIN_BASE)) {
            tap_code16(C(KC_A));
        };
    // winmac: search text
    } else if (leader_sequence_one_key(KC_F)) {
        if (layer_state_is(MAC_BASE)) {
            tap_code16(G(KC_F));
        };
        if (layer_state_is(WIN_BASE)) {
            tap_code16(C(KC_F));
        };
    // winmac: chrome zoom in/out
    } else if (leader_sequence_one_key(KC_QUOT)) {
        if (layer_state_is(WIN_BASE)) {
            tap_code16(C(KC_MINUS));
        };
        if (layer_state_is(MAC_BASE)) {
            tap_code16(G(KC_MINUS));
        };
    } else if (leader_sequence_one_key(KC_DEL)) {
        if (layer_state_is(WIN_BASE)) {
            tap_code16(C(KC_PLUS));
        };
        if (layer_state_is(MAC_BASE)) {
            tap_code16(G(KC_PLUS));
        };
    // winmac: burpsuite switch to intruder
    } else if (leader_sequence_two_keys(KC_I, KC_I)) {
        tap_code16(C(S(KC_I)));
    // winmac: burpsuite switch to repeater
    } else if (leader_sequence_two_keys(KC_Y, KC_Y)) {
        tap_code16(C(S(KC_R)));
    // winmac: burpsuite move to previous tab
    } else if (leader_sequence_two_keys(KC_H, KC_H)) {
        tap_code16(C(KC_MINUS));
    // winmac: burpsuite move to next tab
    } else if (leader_sequence_two_keys(KC_L, KC_L)) {
        tap_code16(C(KC_EQL));
    // winmac: burpsuite switch to logger
    } else if (leader_sequence_two_keys(KC_O, KC_O)) {
        tap_code16(C(S(KC_L)));
    // winmac: burpsuite switch to proxy
    } else if (leader_sequence_two_keys(KC_P, KC_P)) {
        tap_code16(C(S(KC_P)));
    // winmac: burpsuite toggle interception
    } else if (leader_sequence_two_keys(KC_J, KC_J)) {
        tap_code16(C(KC_T));
    }
}

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    switch (combo_index) {
        case WIN_AZ_UNDO: {
            if (layer_state_is(MAC_BASE)) {
                return false;
            }
            break;
        }
        case WIN_SX_CUT: {
            if (layer_state_is(MAC_BASE)) {
                return false;
            }
            break;
        }
        case WIN_DC_COPY: {
            if (layer_state_is(MAC_BASE)) {
                return false;
            }
            break;
        }
        case WIN_FR_CLIP_HISTORY: {
            if (layer_state_is(MAC_BASE)) {
                return false;
            }
            break;
        }
        case WIN_FV_PASTE: {
            if (layer_state_is(MAC_BASE)) {
                return false;
            }
            break;
        }
        case MAC_SW_ALFRED_SNIPPET: {
            if (layer_state_is(WIN_BASE)) {
                return false;
            }
            break;
        }
        case MAC_AZ_UNDO: {
            if (layer_state_is(WIN_BASE)) {
                return false;
            }
            break;
        }
        case MAC_SX_CUT: {
            if (layer_state_is(WIN_BASE)) {
                return false;
            }
            break;
        }
        case MAC_DC_COPY: {
            if (layer_state_is(WIN_BASE)) {
                return false;
            }
            break;
        }
        case MAC_FR_ALFRED_PASTE: {
            if (layer_state_is(WIN_BASE)) {
                return false;
            }
            break;
        }
        case MAC_FV_PASTE: {
            if (layer_state_is(WIN_BASE)) {
                return false;
            }
            break;
        }
        case MAC_QA_MISSION_CTRL: {
            if (layer_state_is(WIN_BASE)) {
                return false;
            }
            break;
        }
    }
   return true;
}

const rgblight_segment_t PROGMEM RGB_MAC_BASE[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, RGBLIGHT_LED_COUNT, HSV_GREEN}
);
const rgblight_segment_t PROGMEM RGB_MAC_SYMBOL[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, RGBLIGHT_LED_COUNT, HSV_GREEN}
);
const rgblight_segment_t PROGMEM RGB_MAC_NAVIGATION[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, RGBLIGHT_LED_COUNT, HSV_GREEN}
);

const rgblight_segment_t PROGMEM RGB_WIN_BASE[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, RGBLIGHT_LED_COUNT, HSV_TEAL}
);
const rgblight_segment_t PROGMEM RGB_WIN_SYMBOL[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, RGBLIGHT_LED_COUNT, HSV_TEAL}
);
const rgblight_segment_t PROGMEM RGB_WIN_NAVIGATION[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, RGBLIGHT_LED_COUNT, HSV_TEAL}
);

const rgblight_segment_t PROGMEM RGB_OPTIONS[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, RGBLIGHT_LED_COUNT, HSV_PINK}
);

// The highest RGB layer blanks the LEDs without changing the saved RGB settings.
enum { RGB_LIGHTING_OFF = OPTIONS + 1 };
_Static_assert(RGB_LIGHTING_OFF < RGBLIGHT_MAX_LAYERS, "Lighting needs an RGB blackout layer");

static const rgblight_segment_t PROGMEM rgb_lighting_off[] = RGBLIGHT_LAYER_SEGMENTS(
    {0, RGBLIGHT_LED_COUNT, HSV_OFF}
);

// Later layers take precedence.
const rgblight_segment_t* const PROGMEM my_rgb_layers[] = RGBLIGHT_LAYERS_LIST(
    RGB_MAC_BASE,
    RGB_MAC_SYMBOL,
    RGB_MAC_NAVIGATION,
    RGB_WIN_BASE,
    RGB_WIN_SYMBOL,
    RGB_WIN_NAVIGATION,
    RGB_OPTIONS,
    rgb_lighting_off
);

#define LIGHTING_SYNC_INTERVAL 250 // ms between heartbeats while lit
#define LIGHTING_SYNC_TIMEOUT 1000 // ms before the secondary goes dark on its own
#define LIGHTING_FADE_STEPS 20     // Bound contrast commands and split updates during the fade.

_Static_assert(KEYBALL_OLED_FADE_DURATION > 0 && KEYBALL_OLED_FADE_DURATION < KEYBALL_OLED_IDLE_TIMEOUT, "OLED fade must fit within its idle timeout");
_Static_assert(KEYBALL_OLED_IDLE_TIMEOUT <= KEYBALL_LIGHTING_IDLE_TIMEOUT, "The OLED cutoff must not outlast the RGB cutoff");
_Static_assert(OLED_BRIGHTNESS > 0 && OLED_BRIGHTNESS <= UINT8_MAX, "OLED brightness must be 1..255");

// Send the desired contrast alongside the RGB state in the existing split heartbeat.
typedef struct {
    uint8_t rgb_on;
    uint8_t oled_level; // Zero requests display-off, not minimum contrast.
} lighting_state_t;

static uint32_t lighting_last_activity;
static bool lighting_idle;
static bool rgb_lighting_active;
static volatile uint32_t lighting_peer_deadline;
static volatile lighting_state_t lighting_peer_state;

static void lighting_note_activity(void) {
    lighting_last_activity = timer_read32();
    lighting_idle = false;
}

void notify_usb_device_state_change_user(enum usb_device_state state) {
    if (state == USB_DEVICE_STATE_CONFIGURED) {
        lighting_note_activity();
    }
}

static uint8_t oled_level_for_idle(uint32_t idle_ms) {
    if (idle_ms >= KEYBALL_OLED_IDLE_TIMEOUT) {
        return 0;
    }
    const uint32_t remaining_ms = KEYBALL_OLED_IDLE_TIMEOUT - idle_ms;
    if (remaining_ms >= KEYBALL_OLED_FADE_DURATION) {
        return OLED_BRIGHTNESS;
    }
    const uint32_t step = (KEYBALL_OLED_FADE_DURATION - remaining_ms) * LIGHTING_FADE_STEPS / KEYBALL_OLED_FADE_DURATION;
    return OLED_BRIGHTNESS - OLED_BRIGHTNESS * step / LIGHTING_FADE_STEPS;
}

static lighting_state_t primary_lighting_requested(void) {
    if (usb_device_state != USB_DEVICE_STATE_CONFIGURED) {
        return (lighting_state_t){0};
    }

    static uint32_t previous_input;
    uint32_t input = last_input_activity_time();
    if (input != previous_input) {
        previous_input = input;
        lighting_note_activity();
    }
    uint32_t idle_ms = timer_elapsed32(lighting_last_activity);
    // Latch the full cutoff so a timer wrap long after going idle cannot wake it.
    if (idle_ms >= KEYBALL_LIGHTING_IDLE_TIMEOUT) {
        lighting_idle = true;
    }
    if (lighting_idle) {
        return (lighting_state_t){0};
    }
    return (lighting_state_t){.rgb_on = true, .oled_level = oled_level_for_idle(idle_ms)};
}

static void receive_lighting_state(uint8_t size, const void *data, uint8_t reply_size, void *reply) {
    (void)reply_size;
    (void)reply;
    if (size != sizeof(lighting_state_t)) {
        return;
    }

    lighting_state_t state;
    memcpy(&state, data, sizeof(state));
    uint32_t deadline = timer_read32() + LIGHTING_SYNC_TIMEOUT;
    ATOMIC_BLOCK_RESTORESTATE {
        lighting_peer_deadline = deadline;
        lighting_peer_state = state;
    }
}

static lighting_state_t secondary_lighting_requested(void) {
    uint32_t now = timer_read32();
    lighting_state_t state;
    // The receive callback runs on the split serial thread.
    ATOMIC_BLOCK_RESTORESTATE {
        state = lighting_peer_state;
        if ((state.rgb_on || state.oled_level) && timer_expired32(now, lighting_peer_deadline)) {
            state = (lighting_state_t){0};
            lighting_peer_state = state;
        }
    }
    return state;
}

static void send_lighting_state(lighting_state_t state) {
    static uint32_t last_send;
    static lighting_state_t last_state;
    bool changed = state.rgb_on != last_state.rgb_on || state.oled_level != last_state.oled_level;
    bool heartbeat = (state.rgb_on || state.oled_level) && timer_elapsed32(last_send) >= LIGHTING_SYNC_INTERVAL;
    if (changed || heartbeat) {
        last_send = timer_read32();
        last_state = state;
        transaction_rpc_send(KEYBALL_LIGHTING_SYNC, sizeof(state), &state);
    }
}

static void apply_lighting_state(lighting_state_t state) {
    bool rgb_on = state.rgb_on != 0;
    bool refresh_rgb = rgb_lighting_active != rgb_on;
    rgb_lighting_active = rgb_on;

    // RGB split updates also carry the layer mask; enforce the local blackout.
    if (rgblight_get_layer_state(RGB_LIGHTING_OFF) != !rgb_on) {
        rgblight_set_layer_state(RGB_LIGHTING_OFF, !rgb_on);
        refresh_rgb = true;
    }
    if (refresh_rgb) {
        if (rgb_on && rgblight_is_enabled()) {
            rgblight_mode_noeeprom(rgblight_get_mode());
        } else {
            rgblight_set();
        }
    }

#ifdef OLED_ENABLE
    oled_render_active = state.oled_level != 0;
    if (oled_render_active) {
        oled_set_brightness(state.oled_level);
        if (!is_oled_on()) {
            oled_on();
        }
    } else if (is_oled_on()) {
        // Pending OLED buffer writes would otherwise turn the display back on.
        oled_render_dirty(true);
        oled_off();
    }
#endif
}

void keyboard_pre_init_user(void) {
    rgblight_layers = my_rgb_layers;
    rgblight_set_layer_state(RGB_LIGHTING_OFF, true);
}

void keyboard_post_init_user(void) {
    if (!is_keyboard_master()) {
        transaction_register_rpc(KEYBALL_LIGHTING_SYNC, receive_lighting_state);
    }
    rgblight_set();
    apply_lighting_state((lighting_state_t){0});
}

void housekeeping_task_user(void) {
    bool primary = is_keyboard_master();
    lighting_state_t state = primary ? primary_lighting_requested() : secondary_lighting_requested();
    apply_lighting_state(state);
    if (primary) {
        send_lighting_state(state);
    }
}

layer_state_t layer_state_set_user(layer_state_t state) {
    rgblight_set_layer_state(0, layer_state_cmp(state, MAC_BASE));
    rgblight_set_layer_state(1, layer_state_cmp(state, MAC_SYMBOL));
    rgblight_set_layer_state(2, layer_state_cmp(state, MAC_NAVIGATION));
    rgblight_set_layer_state(3, layer_state_cmp(state, WIN_BASE));
    rgblight_set_layer_state(4, layer_state_cmp(state, WIN_SYMBOL));
    rgblight_set_layer_state(5, layer_state_cmp(state, WIN_NAVIGATION));
    rgblight_set_layer_state(6, layer_state_cmp(state, OPTIONS));
    return state;
};
