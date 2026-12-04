# miryoku_ru — Miryoku + RU (ЙЦУКЕН)

Reference implementation of the layout, on Keychron K11 Max JIS (RGB, encoder).
This keymap is the source of truth: ports to other boards take the Miryoku 3x5+3 core
and the behaviour from here and map only the board extras.

Build: `qmk compile -kb keychron/k11_max/jis_encoder/rgb -km miryoku_ru`

Static QMK keymap: VIA is disabled in `rules.mk`. Requires a QMK base with Chordal Hold and Flow Tap.

OS hotkeys assumed: `Ctrl+Shift+8` → US, `Ctrl+Shift+7` → RU.

## Mac / Win switch

| Switch | Default layer |
|--------|---------------|
| mac | BASE (layer 0) |
| win | TAP (layer 1, gaming role) |

## Layers

| # | Layer | Notes |
|---|-------|-------|
| 0 | BASE | Colemak-DH, `'` instead of `;`, Miryoku HRM (GACS), LT thumbs, BUTTON on Z and / |
| 1 | TAP | Plain QWERTY, no tap-hold; left Fn → MOUSE (hold), right Fn → Enter |
| 2 | EXTRA | Plain QWERTY with `;` in place (Ж), same HRM / LT positions as BASE |
| 3 | GAME | Default layer, entered by combo (see below). WASD shifted one column right, arrows on the right; Fn thumbs → GMFN / FUN |
| 4 | SHORTCUT | Copy of BASE. Turns on automatically while Ctrl, Alt or Gui is held on EXTRA |
| 5 | BUTTON | Miryoku default, mirrored on both halves. Thumbs: mouse buttons |
| 6 | NAV | Miryoku, extra Del; F1–F12 on the number row |
| 7 | NAV_E | Overlay for NAV+EXTRA: `CW_RU` instead of `CW_TOGG` |
| 8 | MOUSE | Miryoku, extra Del, `JIGGLE` on qwerty-H position |
| 9 | MEDIA | Miryoku, extra Del; BT 1/2/3 and 2.4G on the bottom-right row |
| 10 | NUM | Miryoku, extra Del |
| 11 | NUM_E | Overlay for NUM+EXTRA: `;` → `$`, `.` → `/` |
| 12 | SYM | Miryoku, extra Del |
| 13 | SYM_E | Overlay for SYM+EXTRA: `:` → `^` |
| 14 | FUN | Miryoku, extra Del |
| 15 | GMFN | Gaming function layer (held on GAME); right Fn = back to the alpha layer used before GAME |

16 layers = limit of the default 16-bit `layer_state_t`; one more needs `LAYER_STATE_32BIT`.

Board extras (outside the 3x5+3 core): number row, Tab/Esc/Shift/Ctrl column,
`[ ] '`, arrows, Home, `BAT_LVL`, media row. The right-half B duplicates the key to its left.

### Porting to another board

1. Copy the Miryoku 3x5+3 core of every layer, the combos and all of `keymap.c` below the keymap.
2. Map board extras by analogy; drop them on boards without extra keys.
3. Rebuild `chordal_hold_layout` for the new matrix (thumbs `*`, others by physical half).
4. Keep the layer order (default layers below momentary ones, SHORTCUT above EXTRA).

## Encoder

| Layers | CCW / CW |
|--------|----------|
| BASE, TAP, EXTRA, GAME, SHORTCUT | Vol− / Vol+ |
| NAV, MOUSE | Undo / Redo |
| MEDIA | 5× Backspace / 5× `-` |
| BUTTON, NUM, SYM, FUN, GMFN | RGB brightness − / + |

## Combos

| Layer | Keys | Action |
|-------|------|--------|
| BASE | w + p | US layout |
| BASE | l + y | RU layout + EXTRA |
| EXTRA | w + r | US layout + BASE |
| EXTRA | u + o | RU layout |
| EXTRA | u + i | `[` (х) |
| EXTRA | i + o | `'` (э) |
| EXTRA | m + , | `]` (ъ) |
| EXTRA | , + . | `` ` `` (ё) |
| BASE | f + u | GAME |
| EXTRA, TAP | e + i | GAME |

Game combos: middle fingers, top row. Exit from GAME: hold left Fn (GMFN) + right Fn.

## Tap-hold

Chordal Hold (BUTTON layer-taps exempt as the held key), Hold On Other Key Press
for Shift, Permissive Hold for the rest, per-finger tapping terms and Flow Tap, Quick Tap 0,
retro tapping for HRM with F18 neutralizer.

## Mouse jiggler

`JIGGLE` on MOUSE starts it, any key stops it. 1 px right / back every 15 s.
While active, the LEDs cycle through all hues (RGBLIGHT or RGB Matrix); the previous
RGB state is restored on stop, EEPROM is not touched. Standalone module (`jiggler.c` /
`jiggler.h`), needs `DEFERRED_EXEC_ENABLE = yes` and `SRC += jiggler.c`.
