// Miryoku-RU keymap — reference implementation (Keychron K11 Max JIS, RGB)
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

/* ---------------- Editing shortcuts ---------------- */

#define U_SC_WIN_INS 0  // Windows / Linux: Ctrl+Ins, Shift+Ins (default)
#define U_SC_WIN_CTRL 1 // Windows / Linux: Ctrl+C, Ctrl+V
#define U_SC_MAC 2      // macOS: Cmd+Z/X/C/V, Cmd+Shift+Z

#ifndef U_SHORTCUTS
#    define U_SHORTCUTS U_SC_WIN_INS
#endif

/* ---------------- Tap-hold ---------------- */

// Fallback term; real values per finger come from get_tapping_term() in keymap.c
#undef TAPPING_TERM
#define TAPPING_TERM 160
#ifndef TAPPING_TERM_PER_KEY
#    define TAPPING_TERM_PER_KEY
#endif

// Same-hand chord -> always tap (layout with L/R/* in keymap.c).
// Exception: LT(BUTTON) on Z and / as the held key, see get_chordal_hold() in keymap.c
#define CHORDAL_HOLD

// Ctrl/Alt/Gui (and thumbs): hold only when another key is tapped inside the term
#define PERMISSIVE_HOLD

// Shift: hold as soon as another key is pressed (selected per key in keymap.c)
#define HOLD_ON_OTHER_KEY_PRESS_PER_KEY

// Flow Tap: fast typing -> tap. Per-finger values in get_flow_tap_term()
#define FLOW_TAP_TERM 150

// Quick tap 0: tap-then-hold gives hold (as in Miryoku), no autorepeat on tap-hold keys
#undef QUICK_TAP_TERM
#define QUICK_TAP_TERM 0

// Retro tapping only for home-row mods (see get_retro_tapping())
#define RETRO_TAPPING
#define RETRO_TAPPING_PER_KEY
// Neutralize lone Alt / Win flashes on retro tap (no Start menu / menu bar popping)
#define DUMMY_MOD_NEUTRALIZER_KEYCODE KC_F18
#define MODS_TO_NEUTRALIZE { MOD_BIT(KC_LEFT_ALT), MOD_BIT(KC_LEFT_GUI) }

/* ---------------- One-shot ---------------- */

// No one-shot mods / layers in this keymap
#define NO_ACTION_ONESHOT

/* ---------------- Combos ---------------- */

#undef COMBO_TERM
#define COMBO_TERM 50
#ifndef COMBO_SHOULD_TRIGGER // may already be defined in the keyboard config.h
#    define COMBO_SHOULD_TRIGGER
#endif

/* ---------------- Mouse keys (Miryoku defaults) ---------------- */

#undef MOUSEKEY_DELAY
#define MOUSEKEY_DELAY 0
#undef MOUSEKEY_INTERVAL
#define MOUSEKEY_INTERVAL 16
#undef MOUSEKEY_WHEEL_DELAY
#define MOUSEKEY_WHEEL_DELAY 0
#undef MOUSEKEY_MAX_SPEED
#define MOUSEKEY_MAX_SPEED 6
#undef MOUSEKEY_TIME_TO_MAX
#define MOUSEKEY_TIME_TO_MAX 64

// NB: keymap uses 16 layers (0..15) = the limit of the default 16-bit layer_state_t.
// Adding any layer requires: #define LAYER_STATE_32BIT

/* ---------------- RGB layer indicator (see "LED layer indicator" in keymap.c) ---------------- */

// Default mode after an EEPROM reset (it is also stored at power-up, see keymap.c)
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_CUSTOM_MIRYOKU_LAYERS

// The mouse jiggler (jiggler.c, unchanged) shows the stock Keychron "Digital Rain" effect
// (U_JIGGLER_EFFECT in keymap.c) and on stop restores the saved mode, i.e. this indicator.

/* ---------------- Wireless host indication on the MEDIA layer keys ---------------- */

// Stock Keychron shows BT 1/2/3 and 2.4G on the stock Fn positions. In this keymap the
// host keys sit on MEDIA, bottom-right row: BT_HST1 / BT_HST2 / BT_HST3 / P2P4G on
// matrix [3,9] [3,10] [3,11] [3,12] = qwerty M , . /  ->  LED 51 52 53 54 (g_led_config, rgb.c)
#ifdef P24G_INDICATION_LED_MATRIX_INDEX
#    undef P24G_INDICATION_LED_MATRIX_INDEX
#    define P24G_INDICATION_LED_MATRIX_INDEX 54
#endif
#ifdef BT_INDCATION_LED_MATRIX_LIST
#    undef BT_INDCATION_LED_MATRIX_LIST
#    define BT_INDCATION_LED_MATRIX_LIST \
        { 51, 52, 53 }
#endif
