# Porting miryoku_ru to another keyboard

[Русская версия](PORTING.ru.md)

Written so that a person or an AI agent can take the task "port this layout to the keyboard in this repository" and get it right. The source of truth is this directory: `keymap.c`, `config.h`, `rules.mk`, `jiggler.c`, `jiggler.h`, `rgb_matrix_user.inc`, and [readme.md](readme.md) for behaviour.

## Rules for the agent

- **Preserve behaviour.** Everything that the target hardware and firmware can do is kept: tap-hold tuning, combos, language logic, overlays, Caps Word, jiggler, backlight. Drop a feature only where this document says so or the hardware cannot do it.
- **Do not guess.** If a rule here does not cover a case, or a fact about the board cannot be found in its repository, ask.
- **Report** at the end what was dropped, moved or assumed.

## Step 1. Inventory

Find out from the repository, before writing code:

1. Firmware (QMK, Keychron QMK, ZMK, other) and whether it has Chordal Hold, Flow Tap, Permissive Hold, combos, tap dance, key overrides.
2. Physical layout: row-staggered, ortholinear or column-staggered; keys each thumb reaches; number row; F-row; what the top-left key is (Esc or `` ` ``); keys right of the core (`[ ] ' \`); arrows, Del, encoder.
3. Fn: a normal firmware layer key, or handled in hardware and invisible to the firmware.
4. A physical Mac/Win (or other) layout switch.
5. Lighting: per-key RGB, zone RGB, single colour, none. Stock effects such as Digital Rain.
6. Wireless hosts and battery keys.

## Step 2. Choose the class

The class depends on the keys the thumbs reach, not on the size of the board.

| Class | Examples | Follow |
|-------|----------|--------|
| A. Thumb cluster, 3+3 keys | Alice (this board), Corne, Totem, Sofle | Full keymap |
| B. No thumb cluster: one long spacebar, number row present | ordinary 60, 65, 75%, TKL, full size | [Class B](#class-b-no-thumb-cluster) |
| C. No number row | 40%, split-space 40% | [Class C](#class-c-40) |

## Rules for every class

**Alpha layout.** `;` and `'` are swapped (Miryoku style) only on ortholinear or column-staggered boards with no extra key for `'` next to the right pinky:

| Board | Right pinky, top row (core) | `'` | `` ` `` |
|-------|-----------------------------|-----|-----|
| Row-staggered, incl. Alice | `;` | its own key | its own key |
| Ortho / col-staggered, core keys only | `'` | in the core | on layers |
| Ortho / col-staggered with outer keys (Totem "ears") | `;` | right outer key | left outer key |

No angle mod and no FAT Z: the bottom-left row is `Z X C V B` on the qwerty-Z to qwerty-B positions.

**TAP** never has mod-taps or layer-taps on letters.

| | Row-staggered | Ortho / col-staggered |
|---|---|---|
| Letters | plain QWERTY, also used for games | Colemak, a training layer |
| Backlit keys | W A S D | A R S T + N E I O |

**Physical switch.** If the board has one, it keeps selecting the default layer: "mac" → BASE (layer 0), "win" → TAP (layer 1), and back. BASE and TAP must stay layers 0 and 1.

**Without a switch** both ways are required: a way into TAP, and the combo of both top-row pinky keys (qwerty-Q + qwerty-P) on TAP to leave it.

**Shortcuts.** Set `U_SHORTCUTS` in `config.h`: `U_SC_WIN_INS` by default, `U_SC_WIN_CTRL` if the user wants `Ctrl+C / V`, `U_SC_MAC` if the user says they use a Mac. Undo, cut, copy, paste, redo, tab switching and the screenshot key follow it.

**Bootloader.** On every board with a physical Esc key, `QK_BOOT` (plain, no tap dance) goes on the Esc position of MEDIA and FUN, whichever of them exist.

**Tap-hold tuning** is copied as a whole: `config.h` options, per-finger tapping terms and Flow Tap terms, Hold On Other Key Press for Shift, retro tapping with the `F18` neutralizer, Quick Tap Term 0, one-shot disabled. Rebuild `chordal_hold_layout` for the new matrix: thumbs and space are `*`, the rest follow the physical half.

**Language** logic is copied as a whole: EXTRA, SHORTCUT (also triggered by physical Ctrl / Alt / Win), NAV_E and other overlays of the layers that exist, language combos, scheme selection, `CW_RU`. The letter combos for Х Э Ъ Ё are needed only where `[ ] ' `` ` have no physical keys.

**Keys right of the core** (`[ ] ' \`) on NAV, MOUSE, NUM and SYM send `{ } " |`.

**Backlight.** Same effect, same palettes and hues per layer, EN / RU distinction included. Recompute the LED positions from the new `g_led_config`. Zone RGB shows the layer colour on all zones; without RGB the indicator is skipped. On Keychron keep the Digital Rain effect while the jiggler runs, `keychron_common`, wireless host indication on the new host keys (recompute the LED indices) and `BAT_LVL`.

**Build settings.** Keep `rules.mk`. The jiggler needs `DEFERRED_EXEC_ENABLE` and `MOUSEKEY_ENABLE` even where there is no MOUSE layer. VIA stays disabled.

**Layer order.** Default layers below momentary ones, SHORTCUT above EXTRA, every overlay above its source. Update the enum, encoder map and LED tables together when layers are removed.

**Other firmware.** Reproduce the behaviour described here and in the readme, not the QMK code. List what the firmware cannot do.

## Class B: no thumb cluster

**Layers:** BASE, TAP, EXTRA, SHORTCUT, NAV, NAV_E, MEDIA.

**Dropped:** BUTTON, MOUSE, NUM, SYM, FUN (and their overlays), GAME and GMFN (TAP is the game layer). Leave the side Alt keys as they are: the board should still feel like an ordinary keyboard.

**BASE and EXTRA**
- Space is `LT(NAV)`. Home row mods and AltGr stay as in the full keymap.
- `Z` and `/` are plain letters: there is no BUTTON layer.
- If space triggers NAV by mistake while typing, give it a Flow Tap term (the full keymap uses 0 for thumbs).

**NAV**

| Place | Keys |
|-------|------|
| Top row, left (qwerty Q W E R) | Del, previous tab, Tab, next tab (`KC_DEL`, `U_TPRV`, `KC_TAB`, `U_TNXT`) |
| qwerty-T | a spare `` ` `` (`KC_GRV`), on every single-spacebar board |
| qwerty-G | screenshot, `U_PSCR`: Print Screen, on macOS `Cmd+Shift+4` |
| Top row, right (qwerty Y U I O P) | Esc, wheel left, down, up, right (`KC_ESC`, `MS_WHLL`, `MS_WHLD`, `MS_WHLU`, `MS_WHLR`) |
| Home row, left | Gui Alt Ctrl Shift |
| Bottom row, left (qwerty Z X C V B) | undo, cut, copy, paste, redo |
| Right half, home and bottom rows | as in the full keymap: `CW_TOGG` and arrows / Ins Home PgDn PgUp End |
| Keys right of the core | `{ } " \|` |

No layer locks are ported: TAP is reached by the switch or a combo, EXTRA by the language combos.

With Alt held on the home row, qwerty-E gives Alt+Tab.

| Tab switching | Windows / Linux | macOS |
|---------------|-----------------|-------|
| Previous | `Ctrl+PgUp` | `Cmd+Shift+[` |
| Next | `Ctrl+PgDn` | `Cmd+Shift+]` |

**NAV number row** depends on the F-row:

| Board | NAV number row |
|-------|----------------|
| Has an F-row on the base layer | `~ ! @ # $ % ^ & * ( ) _ +` |
| No F-row (60, 65%) | `` ` `` F1 F2 F3 F4 F5 F6 F7 F8 F9 F10 F11 F12 `JIGGLE`, from the Esc position to the Backspace position |

`` ` `` and `~` (with Shift) stay available in both cases.

**MEDIA** is `MO` on Fn. It holds the media, RGB, wireless host and language scheme keys of the full keymap. With an F-row, media keys go on the F-row and F13–F24 on the number row; without it, media keys go on the number row. `JIGGLE` is on qwerty-H. If Fn is invisible to the firmware, ask which key should open MEDIA.

**TAP.** Fn opens MEDIA. No other holds.

**Combos**
- BASE `f + u` and EXTRA / TAP `e + i` positions: enter TAP (they replace entering GAME).
- TAP `q + p` positions: back to the previous alpha layer.
- With a physical switch these are optional.
- Language combos as in the full keymap.

**Backlit keys:** A S D F + J K L ; on BASE / EXTRA, W A S D on TAP.

## Class C: 40%

First count the thumb keys.

- **Three per thumb:** this is class A.
- **Two or more thumb keys in total (split space, extra bottom keys):** keep as many layers as can be reached. Assign in this order: NAV, SYM, NUM, then FUN, MOUSE. Keep each one on the hand that Miryoku uses, so that it is held by the hand opposite to the layer's keys.
- **One long spacebar:** as class B, but NUM and SYM are kept, because there is no number row. Both have their keys on the left hand, so the holds go on the right: proposed `LT(SYM)` on `/` and `LT(NUM)` on Enter.

Show the proposed holds to the user before applying them.

Without a number row the NAV number row rule does not apply. F1–F12 go on FUN if it has a hold, otherwise on the Fn layer. BUTTON is dropped when NAV has the clipboard row. Where `'` has no physical key on a row-staggered board, ask where to put it.

## Acceptance check

- The firmware builds without warnings, with both Colemak and Colemak-DH `LAYER_BASE`.
- Reachable: Esc, Del, Backspace, `` ` `` and `~`, F1–F12, bootloader, both languages, all of `ЖЭХЪБЮЁ`.
- TAP can be entered and left.
- Every combo uses keycodes that exist on its layer.
- No layer can be locked without a way back.
- `chordal_hold_layout`, encoder map and LED tables match the new matrix and layer list.
