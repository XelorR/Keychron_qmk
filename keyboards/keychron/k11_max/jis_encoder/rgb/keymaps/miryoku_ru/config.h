// Miryoku-RU keymap for Keychron K11 Max JIS (RGB), ported from X.Tips X7S miryoku_ru
// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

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
#ifndef COMBO_SHOULD_TRIGGER // already defined in the k11 jis_encoder/rgb/config.h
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

// NB: keymap uses 14 layers (0..13), fits the default 16-bit layer_state_t.
// If you go beyond 16 layers, add: #define LAYER_STATE_32BIT
