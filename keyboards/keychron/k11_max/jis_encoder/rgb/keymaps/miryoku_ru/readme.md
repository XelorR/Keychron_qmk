# miryoku_ru — Miryoku + Russian + gaming

[Русская версия](readme.ru.md)

[Miryoku](https://github.com/manna-harbour/miryoku) (3x5+3 core, Colemak, GACS home row mods) for QMK. The reference implementation runs on the Keychron K11 Max JIS (RGB, encoder). This keymap is the source of truth: ports to other boards take the 3x5+3 core and the behaviour from here, and map only the board extras.

**Note: the alpha layout is plain Colemak, a deliberate departure from the Miryoku default (Colemak-DH).** See [Using your own alpha layout](#using-your-own-alpha-layout).

It is Miryoku with these changes:

| # | Change | Why |
|---|--------|-----|
| 1 | Adapted for Russian | Type Russian without giving up Miryoku or the usual shortcuts |
| 2 | Gaming features | Play on the same keyboard: no tap-hold latency, no layout juggling |
| 3 | Tap-hold tuning | Remove home row mod misfires during fast typing |
| 4 | Keys outside the 3x5+3 core assigned | Make full use of bigger boards and the encoder; extras are optional |
| 5 | Colemak instead of Colemak-DH | Personal preference |

Everything added lives on combos and extra layers. If you disable the combos, you get Miryoku (with Colemak alphas) without the language and gaming features, with all the native base layers (BASE, BUTTON, NAV, MOUSE, MEDIA, NUM, SYM, FUN). EXTRA stays an auxiliary layer, as it is upstream (and so does the modified TAP); both are reachable by tap dance. Without the combos language switching, entering GAME and the letters Х Э Ъ Ё are unreachable.

Build: `qmk compile -kb keychron/k11_max/jis_encoder/rgb -km miryoku_ru`

The keymap is static: VIA is disabled in `rules.mk` (a VIA dynamic keymap would override layers, combos and tap dances from EEPROM). Requires a QMK base with Chordal Hold and Flow Tap.

---

## 1. Russian language

**Goal.** Type Russian on the familiar ЙЦУКЕН positions (as on a regular QWERTY board) while keeping Colemak Miryoku for Latin text, and keep shortcuts on the same keys in both languages.

**Implementation**

- **The OS owns the language, the keyboard always sends US keycodes.** BASE (Colemak, OS language US) is for Latin, EXTRA (QWERTY, OS language RU) is for Cyrillic: ЙЦУКЕН comes from the QWERTY positions.
- **Language switching** sends separate chords for US and RU instead of a shared toggle, so a repeated press can never flip the language the wrong way. Default: `Ctrl+Shift+8` → US, `Ctrl+Shift+7` → RU. The scheme is selectable on MEDIA (left index column): qwerty-T = `Ctrl+Space` (mobile, iPad, macOS), G-qwerty = `Ctrl+Shift+8/7` (default), qwerty-B = `Win+Space`. The choice lives in RAM only, so every power-up starts with the default.
- **Language and layer combos** (OS language, EXTRA / BASE switching) are listed with all other combos in the [Combos](#combos) table.

- **Ж Э Х Ъ Б Ю Ё.** On EXTRA, Ж is on `;` (right pinky home row, Gui mod-tap), Б and Ю on `,` and `.`. Х, Э, Ъ, Ё do not fit the 3x5 core, so they are combos (EXTRA only, see [Combos](#combos)). On boards with extra keys, `[ ] ' `` ` sit where they usually do.
- **SHORTCUT layer** (a copy of BASE) turns on automatically while Ctrl, Alt or Gui is held on EXTRA (Shift and AltGr do not count). Shortcuts stay on the BASE positions in Russian too. A mod-tap hold is processed before the buffered letter, so the letter already resolves on SHORTCUT.
- **Clipboard** on `Ctrl+Ins` / `Shift+Ins` (BUTTON layer): works similarly for terminals and other apps.
- **EXTRA overlays** (NAV_E, NUM_E, SYM_E) sit on top of NAV, NUM, SYM only when EXTRA is the current alpha layer. They swap in keycodes that produce the same symbol the layer shows under the RU OS layout: `;` → `Shift+4`, `.` → `/`, `:` → `Shift+6`. NAV_E also puts `CW_RU` in place of `CW_TOGG`.
- **Russian Caps Word (`CW_RU`)** treats `; ' [ ] , . `` ` `` (ЖЭХЪБЮЁ) as letters; digits, Backspace, Delete and underscore do not end it. `Shift + CW` gives Caps Lock (key overrides).
- **Flow Tap** counts the ЖЭХЪБЮЁ positions as letters (see block 3).

---

## 2. Gaming

**Goal.** Play on the same keyboard: no tap-hold delay or misfires, familiar WASD, and every key reachable.

**Implementation**

- **TAP** on this board (row-staggered, Alice) is plain QWERTY without tap-holds, a gaming layer. It is the default layer on Windows (see the Mac/Win switch in block 4). The left Fn thumb (hold) gives MOUSE, the right one is Enter. **On ortholinear or column-staggered ports TAP is different**: Colemak (matrix version) without mod-taps, as in Miryoku. It is a training layer without home row mods, not another game layer (see Porting).
- **GAME** is a separate default layer, entered by a combo on the top-row middle fingers (see [Combos](#combos); Colemak and QWERTY positions). No tap-holds. The layer you entered from is remembered.
- **GAME layout.** WASD is shifted one column to the right (Shift and Ctrl under the pinky), arrows on the right as an inverted T. Thumbs: Alt, Space, GMFN on the left; Enter, Space, FUN on the right.
- **GMFN** (gaming function layer, held with the left inner thumb on GAME): digits 1–9 under WASD, the QWERTY keys GAME hides (T, Y–P, G, H–;, B, N–/), PrintScreen and Caps Lock, media and volume.
- **Leaving GAME**: hold GMFN and press the right inner thumb (`GAME_EXIT`). It returns to the alpha layer used before GAME.
- **Layer order.** GAME is a default layer, so it sits below FUN and GMFN, otherwise they could not cover it.

---

## 3. Tap-hold tuning

**Goal.** Home row mods must not fire during fast typing and rolls, yet must trigger reliably on a deliberate hold.

**Implementation** (`config.h` and the functions in `keymap.c`)

- **Chordal Hold**: a chord of fingers on the same hand is always a tap. The hand map is `chordal_hold_layout`: thumbs are `*` (either hand), the rest follow the physical half of the board (Alice split). Exception: `LT(BUTTON)` on qwerty-Z (tap Z, on BASE and EXTRA) and `/` as the **held** key bypasses Chordal Hold, so BUTTON works with one hand. As the **second** key of a chord they follow the normal rule (`Ctrl+Z` needs the Ctrl on the other hand).
- **Permissive Hold** for Ctrl, Alt, Gui, AltGr and thumbs. **Hold On Other Key Press** for Shift only (the hold fires as soon as another key is pressed).
- **Tapping term per finger** (ms): index (Shift) 130; middle (Ctrl), ring (Alt), AltGr 160; pinky (Gui) and LT(BUTTON) 180; thumbs 150. Fallback 160.
- **Flow Tap** (fast typing resolves to a tap), per finger (ms): index 120 (0 right after a thumb, so a capital after Space still works), middle 140, ring, pinky, AltGr, BUTTON 150, thumbs 0 (layers must engage right after typing). Applies only between letters, Space and the ЖЭХЪБЮЁ keys, and is off while Ctrl, Alt or Gui is held (a hotkey is in progress).
- **Quick Tap Term 0**: tap then hold gives a hold (as in Miryoku); no autorepeat on tap-hold keys.
- **Retro tapping** for home row mods only. A lone Alt or Gui is neutralized with `F18`, so neither the app menu nor the Start menu pops up.
- **One-shot is disabled** (`NO_ACTION_ONESHOT`). Mouse keys use the Miryoku defaults.

---

## 4. Keys outside the 3x5+3 core

**Goal.** Use every key of the board (the encoder included) without touching the core: on a smaller board the extras are simply dropped.

**Implementation** (Keychron K11 Max JIS, `LAYOUT_73_jis`)

- **What is beyond the core**: number row, Tab/Esc/Shift/Ctrl column, `[ ] '`, arrows, Home, `BAT_LVL`, media row, encoder. The extra B on the right half (Alice) duplicates the key to its left.
- **Top row above the letters**: a media row on MEDIA (brightness, Task View, My Computer, backlight, player, volume), ANSI shifted symbols ``~ ! @ # $ % ^ & * ( ) _ +`` on NAV, MOUSE, NUM and SYM (from `` ` `` to `=`; with the RU OS layout they type `Ё ! " № ; % : ? * ( ) _ +`), F13–F24 on FUN (same keys as F1–F12, `1` to `=`; free for global hotkeys, but macOS only knows up to F20, and `F18` with Alt or Gui is also sent by the retro tapping neutralizer), transparent on BUTTON (the number row from the layer below shows through).
- **Keys right of the core** on NAV, MOUSE, NUM and SYM: `[` `]` positions give `{` `}`, `'` gives `"`, the backslash key (left of Enter, Enter on BASE) gives `|`. With the RU OS layout they type `Х Ъ Э /`.
- **Mac/Win** (Keychron hardware switch) selects the default layer:

  | Switch | Default layer |
  |--------|---------------|
  | mac | BASE (layer 0) |
  | win | TAP (layer 1, gaming role) |

  That is why BASE is always layer 0 and TAP always layer 1.
- **Wireless hosts** (BT 1/2/3, 2.4G) on MEDIA, bottom-right row.
- **Encoder** (per layer; CCW / CW):

  | Layers | CCW / CW |
  |--------|----------|
  | BASE, TAP, EXTRA, GAME, SHORTCUT | Vol− / Vol+ |
  | BUTTON | 5× Backspace / 5× `-` |
  | NAV, NAV_E, MOUSE, MEDIA | Undo / Redo |
  | NUM, NUM_E, SYM, SYM_E, FUN, GMFN | RGB brightness − / + |

### Porting to another board

**Board type decides the TAP layer.** This keymap is the source of truth, but its QWERTY TAP layer is for row-staggered boards only:

| | Row-staggered (incl. Alice, this board) | Ortholinear or column-staggered |
|---|---|---|
| TAP layer | Plain QWERTY, no tap-hold, gaming | **Colemak without mod-taps**, as in Miryoku. A training layer without home row mods, not a second game layer |
| Combo to leave TAP | not needed for keyboards with a physical mac/win switch | **Both top-row pinky keys together** (qwerty-Q and qwerty-P physical positions) → BASE |
| RGB keys on TAP | W A S D | **A R S T + N E I O** (home row under the fingers) |

No angle mod is used on any board: the bottom-left row is `Z X C V B` on the qwerty-Z to qwerty-B positions.

**`;` and `'` depend on the board.** Miryoku puts `'` in the core in place of `;`. That swap is only needed on an ortholinear or column-staggered board that has no extra key for `'` next to the right pinky:

| Board | Right pinky, top row (core) | `'` | `` ` `` |
|-------|-----------------------------|-----|-----|
| Row-staggered, incl. Alice (this board) | `;` | its own key | its own key |
| Ortho / col-staggered, core keys only | `'` (swapped with `;`) | in the core | on layers |
| Ortho / col-staggered with outer keys (e.g. the side "ears" of Totem) | `;` | right outer key | left outer key |

1. Copy the Miryoku 3x5+3 core of every layer, the combos and all of `keymap.c` below the keymap.
2. Map board extras by analogy; drop them on boards without extra keys.
3. Rebuild `chordal_hold_layout` for the new matrix (thumbs `*`, the rest by physical half).
4. Keep the layer order: default layers below momentary ones, SHORTCUT above EXTRA.

---

## Using your own alpha layout

The default here is Colemak. Miryoku itself defaults to Colemak-DH, which is kept in `keymap.c` as a commented block next to the active one: comment out the Colemak `LAYER_BASE`, uncomment the Colemak-DH one. Nothing else has to change.

For any other layout:

1. **`LAYER_BASE`** in `keymap.c`: replace the letters. Keep the wrappers on their positions (`LGUI_T`, `LALT_T`, `LCTL_T`, `LSFT_T` on the home row, `ALGR_T` and `LT(U_BUTTON, ...)` on the bottom row). The key on the right-half B duplicates the key left of it. SHORTCUT follows automatically.
2. **Combos** (`cmb_b_us`, `cmb_b_ru`, `cmb_game_cm`): they are defined by keycodes, not positions. Put in the keycodes your layout has on these positions, or pick other keys if the new pair is a frequent bigram:

   | Array | Positions (qwerty) | Colemak |
   |-------|--------------------|---------|
   | `cmb_b_us` | W + R | w + p |
   | `cmb_b_ru` | U + O | l + y |
   | `cmb_game_cm` | E + I | f + u |

   If a combo key is a mod-tap or layer-tap, write the whole keycode, e.g. `LSFT_T(KC_N)`.
3. **Combos table** in the readme: update the letters.

EXTRA and TAP combos, tap-hold tuning, Chordal Hold and RGB do not depend on the BASE letters.

---

## Combos

All combos in one table. `COMBO_TERM` is 50 ms. A combo fires only when its alpha layer is on top (no momentary layer held, no SHORTCUT). Keys are named as printed on that layer: Colemak letters on BASE, QWERTY letters on EXTRA and TAP.

| Layer | Keys | Action | Group |
|-------|------|--------|-------|
| BASE | w + p | OS language US | Language |
| BASE | l + y | OS language RU and EXTRA layer | Language |
| BASE | f + u | enter GAME | Game |
| EXTRA | w + r | OS language US and BASE layer | Language |
| EXTRA | u + o | OS language RU | Language |
| EXTRA | u + i | `[` (х) | Letter |
| EXTRA | i + o | `'` (э) | Letter |
| EXTRA | m + , | `]` (ъ) | Letter |
| EXTRA | , + . | `` ` `` (ё) | Letter |
| EXTRA, TAP | e + i | enter GAME | Game |

Not on this board, required on ortholinear / column-staggered ports: the TAP → BASE combo (see [Porting](#porting-to-another-board)).

---

## Layers

| # | Layer | Notes |
|---|-------|-------|
| 0 | BASE | Colemak (not the Miryoku default), `;` and `'` as in standard Colemak (see Porting), Miryoku HRM (GACS), LT thumbs, BUTTON on Z and / |
| 1 | TAP | Plain QWERTY, no tap-hold; left Fn → MOUSE (hold), right Fn → Enter. Ortho / col-staggered ports: Colemak matrix without mod-taps instead (see Porting) |
| 2 | EXTRA | Plain QWERTY with `;` in place (Ж), same HRM / LT positions as BASE |
| 3 | GAME | Default layer, entered by combo (see above). WASD shifted one column right, arrows on the right; Fn thumbs → GMFN / FUN |
| 4 | SHORTCUT | Copy of BASE. Turns on automatically while Ctrl, Alt or Gui is held on EXTRA |
| 5 | BUTTON | Copy-paste and typical shortcuts for working together with the mouse: undo / cut / copy / paste / redo on the top and bottom letter rows, mirrored so either hand can press them while the other holds the mouse. Mods on the home row for Ctrl / Shift / Alt / Gui + click. Thumbs: mouse buttons. Copy and paste are `Ctrl+Ins` / `Shift+Ins` |
| 6 | NAV | Miryoku, extra Del; shifted symbols on the number row and right of the core |
| 7 | NAV_E | Overlay for NAV+EXTRA: `CW_RU` instead of `CW_TOGG` |
| 8 | MOUSE | Miryoku, extra Del, shifted symbols on the number row and right of the core, `JIGGLE` on the qwerty-H position |
| 9 | MEDIA | Miryoku, extra Del; BT 1/2/3 and 2.4G on the bottom-right row; language scheme on the left index column |
| 10 | NUM | Miryoku, extra Del; shifted symbols on the number row and right of the core |
| 11 | NUM_E | Overlay for NUM+EXTRA: `;` → `$`, `.` → `/` |
| 12 | SYM | Miryoku, extra Del; shifted symbols on the number row and right of the core |
| 13 | SYM_E | Overlay for SYM+EXTRA: `:` → `^` |
| 14 | FUN | Miryoku, extra Del; F13–F24 on the number row |
| 15 | GMFN | Gaming function layer (held on GAME); right Fn = back to the alpha layer used before GAME |

Miryoku layers with an untouched core: BUTTON, NAV, MOUSE, MEDIA, NUM, SYM, FUN. Added: GAME, GMFN, SHORTCUT and the NAV_E, NUM_E, SYM_E overlays. EXTRA and TAP are auxiliary, as upstream, but TAP changes behaviour (see block 2).

16 layers is the limit of the default 16-bit `layer_state_t`; one more needs `LAYER_STATE_32BIT`.

---

## RGB layer indicator

Only the keys under the resting fingers light up, in the colour of the active layer; every other key is dark. The palettes and hues are the same as on the X7S port (where two LEDs show the layer).

| Default layer | Lit keys (qwerty positions) |
|---------------|-----------------------------|
| BASE, EXTRA (and every layer held on them) | A S D F + J K L ; |
| GAME (and GMFN / FUN held on it) | E S D F + I J K L (two inverted T) |
| TAP (gaming role, switch on "win") | W A S D |
| TAP on ortho / col-staggered ports (training role) | A S D F + J K L ; positions, i.e. ARST + NEIO (as BASE) |

The keys follow the *default* layer (where the hands rest); the colour follows the highest active layer:

- **EN** (BASE, TAP and anything held on them): greens, teals, cyans, blues. BASE is emerald green, TAP green.
- **RU** (EXTRA, SHORTCUT, NAV_E / NUM_E / SYM_E, anything held on EXTRA): crimson, reds, oranges, ambers, yellow. Every RU hue is RU_BASE + (EN − EN_BASE) × 4/5.
- **GAME** (GAME, GMFN, FUN held on GAME): washed-out pastels (pale green / yellow / pink).

**Implementation.** A custom RGB Matrix effect (`rgb_matrix_user.inc`, `RGB_MATRIX_CUSTOM_USER = yes`), the default mode: `RGB_MATRIX_DEFAULT_MODE`, and at power-up it is written to EEPROM if another mode is stored there (a RAM-only mode would be lost, since Keychron code re-reads the RGB config from EEPROM on transport change and wake). Since it is an effect, the Keychron indicators (Caps Lock, low battery, BT / 2.4G host) still draw on top. `UG_TOGG` switches the backlight off completely; switching it on returns to the indicator. Brightness is the RGB Matrix value (`UG_VALU` / `UG_VALD`, encoder on NUM / SYM / FUN / GMFN). `UG_NEXT` leaves the effect until the next power-up.

**Mouse jiggler.** While it runs, the board shows the stock Keychron *Digital Rain* effect (green drops appear and fade out, the board is never fully lit); on stop the saved RGB state is restored, i.e. this indicator (or the backlight stays off if it was off).

**Wireless hosts.** BT 1/2/3 and 2.4G are indicated on the keys that select them on MEDIA (qwerty M , . /, LED 51–54), not on the stock Keychron positions: `BT_INDCATION_LED_MATRIX_LIST` and `P24G_INDICATION_LED_MATRIX_INDEX` are overridden in `config.h`.

Tuning: `led_en_hue[]`, `U_LED_EN_BASE` / `U_LED_RU_BASE`, `U_LED_PASTEL` and the `led_keys_*` position tables in `keymap.c`.

---

## Mouse jiggler

**Goal.** Keep the host from sleeping or locking the screen with the smallest possible movement. The cursor looks still, so an external mouse stays usable (unlike circular jigglers that keep the pointer moving all the time).

**Usage.** Tap `JIGGLE` on the MOUSE layer (qwerty-H position) to start. Any key press stops it.

**Logic** (standalone module `jiggler.c` / `jiggler.h`; API: `jiggler_start()`, `jiggler_stop()`, `jiggler_toggle()`, `jiggler_is_active()`)

- **Start.** `jiggler_start()` does nothing if already active. Otherwise it schedules a deferred callback every `JIGGLER_INTERVAL_MS` (15 s). The first nudge comes after the first interval, not immediately.
- **Movement.** Each callback sends a mouse report with only `x` set: 1 px right, next time 1 px back left, alternating. The cursor never drifts.
- **Stop.** The hook sits at the very top of `process_record_user`: any key *press* stops the jiggler. The key is still processed normally, except `JIGGLE` itself, which then acts as a toggle-off and is swallowed. Key releases do not stop it. If the pointer is currently 1 px right of where it started, stop sends one more nudge to bring it back.
- **RGB indicator.** On boards that ship the RGB Matrix *Digital Rain* effect (K11 Max), the keymap switches to it right after the start, in RAM only (`U_JIGGLER_EFFECT` in `keymap.c`; jiggler.c itself is unchanged). Otherwise: while active, the LEDs cycle through all hues: static colour mode, hue +1 every 40 ms (256 steps, about 10 s per cycle), full saturation, maximum allowed brightness. It uses RGBLIGHT if enabled, otherwise RGB Matrix. On start the previous state (on/off, mode, hue, saturation, value, speed) is saved; on stop it is restored exactly, including turning the LEDs off if they were off. Only the `noeeprom` calls are used, so EEPROM is never touched.
- **Requirements.** `DEFERRED_EXEC_ENABLE = yes`, a mouse HID interface (`MOUSEKEY_ENABLE = yes`) and `SRC += jiggler.c` in `rules.mk`. The build fails with an `#error` if the first two are missing.
- **Options** (`config.h`, defaults shown): `JIGGLER_INTERVAL_MS 15000`, `JIGGLER_STEP_PX 1`, `JIGGLER_RGB_STEP_MS 40`, `JIGGLER_RGB_SAT 255`, `JIGGLER_RGB_VAL` (the RGB limit), `JIGGLER_NO_RGB` (disable the indicator).
