#include "dotdash.h"
#include "print.h"

static void paste_clipboard(void) {
    if (keymap_config.swap_rctl_rgui) {
        tap_code16(RGUI(KC_V));
    } else {
        tap_code(KC_PSTE);
    }
}

bool remember_last_key_user(uint16_t keycode, keyrecord_t *record, uint8_t *remembered_mods) {
    switch (keycode) {
        case LALT_T(KC_R):
            return false;
    }
    return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case DD_LTB_INN0:
            if (record->tap.count && record->event.pressed) {
                uint16_t modifier = keycode_config(KC_RCTL);  // handle ctl/cmd swap
                if (IS_MODIFIER_KEYCODE(modifier)) {
                    set_oneshot_mods(MOD_BIT(modifier));
                }
            }
            // Let QMK handle both edges to restore the swap state.
            return true;
        case DD_LTB_PRIM:
            if (record->tap.count && record->event.pressed) {
                set_oneshot_mods(MOD_BIT(KC_LSFT));
                return false;
            }
            return true;
        case LGUI_T(KC_PSTE):
            if (!record->tap.count) {
                return true;
            }
            // Fall through to handle a tap as paste.
        case KC_PSTE:
            if (!keymap_config.swap_rctl_rgui) {
                return true;
            }
            if (record->event.pressed) {
                paste_clipboard();
            }
            return false;
        case SH_T(OS_RCTL):
            if (record->tap.count && record->event.pressed) {
                set_oneshot_mods(MOD_BIT(KC_RCTL));
                return false;
            }
            return true;
        case DD_CODEBLK:
        case LCTL_T(DD_CODEBLK):
            if (record->event.pressed) {
                SEND_STRING(SS_LSFT(SS_TAP(X_ENT)) SS_DELAY(100));
                SEND_STRING("```" SS_LSFT(SS_TAP(X_ENT)) SS_DELAY(100));
                paste_clipboard();
                SEND_STRING(SS_DELAY(50) SS_LSFT(SS_TAP(X_ENT)) "```");
            }
            return false;
        default:
            break;
    }

    if (debug_enable) {
        switch (keycode) {
            case LSFT_T(KC_F):
            case RSFT_T(KC_J):
            case LSFT_T(KC_Z):
            case RSFT_T(KC_SLSH):
                if (record->event.pressed) {
                    dprintf("SFT_DN:0x%04X t=%u\n", keycode, record->event.time);
                } else {
                    dprintf("SFT_UP:0x%04X t=%u tap=%u\n", keycode, record->event.time,
                            record->tap.count);
                }
                break;
            case KC_BSPC:
                if (record->event.pressed) {
                    dprintf("BSPC t=%u\n", record->event.time);
                }
                break;
        }
    }
    return true;
}

bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        case KC_A ... KC_Z:
            add_weak_mods(MOD_BIT(KC_LSFT));
            return true;
        case KC_MINS: // don't turn into underscore
        case KC_1 ... KC_0:
        case KC_UNDS:
        case KC_BSPC:
        case KC_LSFT:
        case KC_RSFT:
            return true;
        default:
            return false;
    }
}

bool is_flow_tap_key(uint16_t keycode) {
    if ((get_mods() & (MOD_MASK_CG | MOD_BIT_LALT)) != 0) {
        return false; // Disable Flow Tap on hotkeys.
    }
    switch (get_tap_keycode(keycode)) {
        case KC_A ... KC_Z:
        case KC_DOT:
        case KC_COMM:
        case KC_SCLN:
        case KC_SLSH:
            return true;
    }
    return false;
}

uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    if (prev_keycode == KC_BSPC) {
        return 0;
    }

    bool is_shift_mt = false;
    uint16_t term;
    switch (keycode) {
        case DD_F:
        case DD_J:
            is_shift_mt = true;
            term = FLOW_TAP_TERM_FAST;
            break;
        case DD_RTB_PRIM:
            term = FLOW_TAP_TERM_FAST;
            break;
        default:
            term = FLOW_TAP_TERM;
            break;
    }

    if (is_shift_mt && prev_keycode == DD_RTB_PRIM) {
        return 0;
    }
    if (prev_keycode == DD_RTB_PRIM) {
        return 0; // exit early
    }
    return term;
}


// Layer Word callbacks
uint8_t get_layerword_layer_from_trigger(uint16_t keycode) {
    switch (keycode) {
        case DD_LWRD_NUM:
            return _NUM;
        case DD_LWRD_PAD:
            return _NUMPAD;
        case DD_LWRD_PAD_SWAP:
        case LSFT_T(DD_LWRD_PAD_SWAP):
#ifdef SWAP_HANDS_ENABLE
            dprintf("numpad SWAP hands ON");
            swap_hands_on();
#endif
            return _NUMPAD;
        default:
            return 0;
    }
}

bool should_continue_layerword(uint8_t layer, uint16_t keycode, keyrecord_t *record) {
    switch (layer) {
        case _NUM:
            switch (keycode) {
                case KC_1 ... KC_0:
                case KC_MINS:
                case KC_EQL:
                case KC_BSLS:
                case KC_GRV:
                case KC_DOT:
                case KC_COMM:
                case KC_SLSH:
                case KC_BSPC:
                case KC_DEL:
                    return true;
                default:
                    return false;
            }
        case _NUMPAD:
            switch(keycode) {
                case KC_A ... KC_F: // support hex entry
                case KC_1 ... KC_0:
                case KC_MINS:
                case KC_EQL:
                case KC_BSLS:
                case KC_GRV:
                case KC_DOT:
                case KC_COMM:
                case KC_SLSH:
                case KC_BSPC:
                case KC_DEL:
                case KC_TAB: // spreadsheet mode
                return true;
                default:
#ifdef SWAP_HANDS_ENABLE
                    dprintf("numpad SWAP hands OFF, %d / %d", keycode, keycode);
                    swap_hands_off();
#endif
                    return false;
            }
        }
    return false;
}

layer_state_t layer_state_set_user(layer_state_t state) {
    state = update_tri_layer_state(state, _NAV, _NUMPAD, _MOUSE);
    return state;
}
