# miryoku_ru — Miryoku + RU (ЙЦУКЕН) for Keychron K11 Max JIS (RGB)

Port of the X.Tips X7S `miryoku_ru` keymap. Lives next to `miryoku`, which is unchanged.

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
| 1 | TAP | k11 miryoku TAP (plain QWERTY), left Fn → MOUSE (hold), right Fn → Enter |
| 2 | EXTRA | Plain QWERTY with `;` in place (Ж), same HRM / LT positions as BASE |
| 3 | SHORTCUT | Copy of BASE. Turns on automatically while Ctrl, Alt or Gui is held on EXTRA |
| 4 | BUTTON | Miryoku default, mirrored on both halves. Thumbs: mouse buttons |
| 5 | NAV | Miryoku, extra Del; F1–F12 on the number row |
| 6 | NAV_E | Overlay for NAV+EXTRA: `CW_RU` instead of `CW_TOGG` |
| 7 | MOUSE | Miryoku, extra Del, `JIGGLE` on qwerty-H position |
| 8 | MEDIA | Miryoku, extra Del; BT 1/2/3 and 2.4G on the bottom-right row |
| 9 | NUM | Miryoku, extra Del |
| 10 | NUM_E | Overlay for NUM+EXTRA: `;` → `$`, `.` → `/` |
| 11 | SYM | Miryoku, extra Del |
| 12 | SYM_E | Overlay for SYM+EXTRA: `:` → `^` |
| 13 | FUN | Miryoku, extra Del |

Keys outside the 3x5+3 area follow the k11 `miryoku` keymap (number row, Tab/Esc/Shift/Ctrl,
`[ ] '`, arrows, Home, `BAT_LVL`, media row). The right-half B duplicates the key to its left.
k11 VIA macros M0–M3 on NAV are unused here.

## Encoder

| Layers | CCW / CW |
|--------|----------|
| BASE, TAP, EXTRA, SHORTCUT | Vol− / Vol+ |
| NAV, MOUSE | Undo / Redo |
| MEDIA | 5× Backspace / 5× `-` |
| BUTTON, NUM, SYM, FUN | RGB brightness − / + |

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

## Tap-hold

Same as X7S: Chordal Hold (BUTTON layer-taps exempt as the held key), Hold On Other Key Press
for Shift, Permissive Hold for the rest, per-finger tapping terms and Flow Tap, Quick Tap 0,
retro tapping for HRM with F18 neutralizer.

## Mouse jiggler

`JIGGLE` on MOUSE starts it, any key stops it. 1 px right / back every 15 s.
On this board the "rainbow while active" indicator runs on RGB Matrix; the previous
RGB state is restored on stop, EEPROM is not touched.
