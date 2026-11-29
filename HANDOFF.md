# Handoff: keymap v2, Linux check (ThinkPad)

Temporary note for the Claude session on the ThinkPad. Delete this file before merging `keymap-v2` into `main`.

## Goal of the next session

The keymap was reworked on the Mac (2026-11-29/30) so one firmware works on macOS, Linux (this ThinkPad) and a future Windows work laptop. On the ThinkPad, check that every shortcut the keyboard sends in **PC mode** does something real on Linux (Hyprland), install the qwerty-fr layout, and fix what is missing on the Linux side. Do not redesign the keymap: it is frozen for a learning period (see "Decisions").

## How the keymap works now

- **PC mode** (default, Linux and Windows) and **Mac mode** (overlay layers `MAC`, `EXTRA_MAC`, `NAV_MAC`, `MOV_WIN_MAC`). Mac mode turns on automatically when Bluetooth profile index 1 ("BT 2") is active (`src/os_mode.c`, listens to `zmk_ble_active_profile_changed`); every other profile gives PC mode. BOARD + N = force PC mode, BOARD + M = force Mac mode. The nice!view shows the top layer name (`BASE` in PC mode, `MAC` in Mac mode).
- The keyboard is only used over Bluetooth, never USB.
- Key positions: row 0 = 0..12, row 1 = 13..27, row 2 = 28..41, thumbs = 42..47 (left outer 42, left middle 43, left inner 44, right inner 45, right middle 46, right outer 47). 6, 19, 20, 21, 34, 35 are the unused joystick/encoder positions.

## What the keyboard sends in PC mode (what Linux must answer)

### BASE
| Key | Sends | Notes |
|---|---|---|
| Left outer thumb [42] | **Ctrl** | was Super before. Copy = [42] + C |
| Pinky corner [28] | **Super** | was Ctrl before |
| Left middle thumb [43] | Shift; double tap = Caps Lock + RGB toggle | unchanged |
| Right inner thumb [45] | Backspace, hold = CODE; **Shift+tap = Ctrl+Backspace** (word delete) | was Alt+Backspace before |
| Right middle thumb [46] | Enter | unchanged |
| Right outer thumb [47] | **hold = Alt, tap = next key from ACCENT** | balanced hold-tap, 200 ms |
| Top right [12] | Alt+Space (launcher) | unchanged |
| [27] / [41] | Home / End | unchanged |
| Combos | J+K Esc, D+F NUM, S+D+F FN, C+V MOV_WIN, / + End BOARD | unchanged |

### EXTRA (hold Space)
| Key | Sends |
|---|---|
| Y | **Lock = Super+Backspace** (the user's Hyprland lock bind) |
| T | **Power menu = Super+Esc** (Hyprland wlogout; added on the ThinkPad 2026-11-30) |
| U / I | PgDn / PgUp |
| O | PrtSc (Print) |
| A / S / D / F (hold) | Super / Alt / Ctrl / Shift, e.g. D + arrows = Ctrl+arrows (word jump) |
| H J K L | ← ↓ ↑ → |
| ; | Select all (Ctrl+A) |
| N M , . / | Undo (Ctrl+Z), Cut (Ctrl+X), Copy (Ctrl+C), Paste (Ctrl+V), Redo (Ctrl+Shift+Z) |
| Left hand | brightness -/+ (consumer keys), mute, vol -/+, play/pause, next |

Terminal copy/paste: hold F (Shift) + `,` / `.` on EXTRA gives Ctrl+Shift+C / Ctrl+Shift+V.

### NAV (hold both inner thumbs) — unchanged
Alt+Shift+S, Alt+Shift+1..4 (send window to tmp/1..4); Alt+S, Alt+1..4 (go to workspace tmp/1..4); Alt+Q quit, Alt+W close, Alt+N new window, Alt+F full screen; Alt+H/J/K/L focus; Shift+Tab, Tab, Alt.

### MOV_WIN (hold C+V) — unchanged
Super+←↓↑→ (move), Super+U/I/J/K (move to corners ↖ ↗ ↙ ↘), Super+Enter (max with gaps), Super+Shift+Enter (max full).

### ACCENT (tap the right outer thumb, then one key; hold Shift for capitals)
Sends Right Alt (AltGr) + key, for the **qwerty-fr** layout:

| Key | Char | Sends | | Key | Char | Sends |
|---|---|---|---|---|---|---|
| Q | â | AltGr+Q | | Y | û | AltGr+7 |
| W | ê | AltGr+3 | | U | ù | AltGr+U |
| E | é | AltGr+W | | I | î | AltGr+8 |
| R | è | AltGr+E | | O | ô | AltGr+9 |
| A | à | AltGr+A | | P | œ | AltGr+P |
| D | ë | AltGr+D | | K | ï | AltGr+K |
| C | ç | AltGr+C | | , / . | « / » | AltGr+[ / AltGr+] |

### NUM (D+F), FN (S+D+F), BOARD (/ + End)
- NUM: digits on the right hand, Space on [44], Backspace on [45], modifiers pass through.
- FN: F1..F12 on the right hand, modifiers pass through (Ctrl+F5, Shift+F12…).
- BOARD: BT 1..5 on A S D F G (BT 2 = Mac), Clear BT on Z, Bootloader on [0] (left half) and H (right half), PC mode on N, Mac mode on M, RGB keys.

## Checklist for the ThinkPad

1. **qwerty-fr layout**: install it (Arch: AUR `xkb-qwerty-fr`; Debian/Ubuntu: the .deb from https://github.com/qwerty-fr/qwerty-fr/releases). Find the exact XKB layout/variant name from the installed files, set it in the Hyprland `input { kb_layout = ... }` block, reload, and confirm Right Alt is the level-3 switch (AltGr). Test with the laptop keyboard first: AltGr+W = é, AltGr+3 = ê, AltGr+Shift+W = É.
2. **AltGr must not trigger Alt binds**: Hyprland binds use ALT (Mod1). With qwerty-fr, Right Alt should be ISO_Level3_Shift (Mod5), so AltGr+W types é and does NOT run the Alt+W (close) bind. Test this carefully (also AltGr+Q = â vs Alt+Q quit, AltGr+3 = ê vs Alt+3 workspace).
3. **Hyprland binds** exist for every PC-mode shortcut above: NAV (Alt+…), MOV_WIN (Super+…), Super+Backspace lock, Alt+Space launcher, Print (PrtSc key; add a screenshot bind if missing), brightness keys (XF86MonBrightnessUp/Down) and media keys if missing.
4. **Thumb change**: [42] is now Ctrl and [28] is now Super. Check that no Hyprland bind the user presses by hand depends on Super being on the thumb.
5. **Terminal / shell**: Ctrl+Backspace should delete a word (in zsh, many terminals send `^H` for Ctrl+Backspace: `bindkey '^H' backward-kill-word`); Ctrl+←/→ should jump words. Ctrl+Shift+C/V copy/paste in the terminal.
6. **Apps**: Redo is Ctrl+Shift+Z (works in browsers, VS Code, most GTK/Qt apps; LibreOffice wants Ctrl+Y).

## Not done yet

- The firmware has **not been built**. Push → GitHub Actions builds it (`eyelash_corne_left`, `eyelash_corne_right`, the Studio left variant and `settings_reset`). Check the build log, especially `src/os_mode.c` (first custom C code in this repo, loaded through `CMakeLists.txt` + `zephyr/module.yml`).
- Flash both halves (BOARD + [0] puts the left half in the bootloader, BOARD + H the right half; or the reset buttons).
- If keymap changes were ever saved with ZMK Studio, the saved keymap can override the new one: restore the stock keymap in Studio, or flash `settings_reset` (this also clears the Bluetooth pairings).
- The keymap drawing (`keymap-drawer/eyelash_corne.svg`) is redrawn by the Draw workflow after the push.

## Decisions (do not suggest these again)

Rejected by the user: ' and " on BASE (they stay on CODE), plain Shift instead of the double-tap Caps Lock, Right Shift on [41], `require-prior-idle-ms` on combos, home-row mods on BASE, Enter as accent hold-tap, an Alt+Enter combo (no Rider; C# in Visual Studio / VS Code). € and other extra qwerty-fr characters: not needed for now.

## Other computers (for reference)

- **Mac**: qwerty-fr installed (user folder). Still to do: remove the ABC/U.S. input source, restart, terminal "left Option as Meta". No window manager: NAV sends Cmd+key on the Mac (right Cmd, `RG`), the right outer thumb is Option, MOV_WIN sends Ctrl+Option+Cmd+… (no effect without a window tool).
- **Windows** (later): install qwerty-fr; GlazeWM binds for NAV/MOV_WIN (bind `lalt`, not `alt`, so AltGr accents do not trigger them; Win+U/I/K are Windows shortcuts); lock with [28]+L (Win+L) because the Lock key sends Super+Backspace; test Ctrl+Alt+letter shortcuts in Visual Studio (Windows treats Ctrl+Alt as AltGr).
