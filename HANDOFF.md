# Handoff: keymap v2 (Linux side done, Mac next)

Temporary note between Claude sessions on the user's computers. Delete this file before merging `keymap-v2` into `main`.

## Status (2026-11-30)

- The keymap was reworked on the Mac (2026-11-29/30) so one firmware works on macOS, Linux (ThinkPad) and a future Windows work laptop.
- **Linux side: done** on the ThinkPad (2026-11-30), see "Linux side: results". The keymap got one new key there: EXTRA + T = Super+Esc (power menu).
- **Firmware**: built on GitHub Actions (all four builds pass), **not flashed yet**. The Corne is not paired with the ThinkPad yet.
- **Next session: the Mac.** See "Goal of the next session".

## Goal of the next session (Mac)

1. **Make sure Mac mode makes sense**: walk through "What changes in Mac mode" below and check each key does something sensible on macOS. Known loose ends:
   - **NAV_MAC** sends Right Cmd + the PC keys, and with no window manager those land on app shortcuts: Cmd+S saves (labelled "WS tmp"), Cmd+1..4 switch browser/editor tabs ("WS 1..4"), Cmd+H hides the app ("Focus ←"), Cmd+F opens Find ("Focus full"), Cmd+J/K/L do app-specific things. Only Cmd+Q / Cmd+W / Cmd+N / Cmd+Tab really match their labels.
   - **EXTRA + T** (new, Power menu): EXTRA_MAC is transparent there, so Mac mode sends Cmd+Esc. Give it a Mac meaning or make it `&none` in EXTRA_MAC.
   - **MOV_WIN_MAC** sends Ctrl+Option+Cmd + arrows / U I J K / Enter / Shift+Enter: free for a window tool to use.
   - Still to do from before: remove the ABC/U.S. input source, restart, set the terminal to "left Option as Meta". The word delete in Mac mode is Left Option + Backspace, so it needs that setting to reach zsh as `ESC DEL` (zsh binds it to backward-kill-word by default).
2. **Maybe add a tiling window manager** so the Mac matches the Linux habits (table "Linux habits to match" below). Then point NAV_MAC (and maybe MOV_WIN_MAC) at its binds instead of Cmd+key.
   - **Accent conflict**: on the Mac, Option is the qwerty-fr accent key, and ACCENT sends **Right** Option + key (e.g. Right Option+W = é). A window manager bound on plain Option/Alt would eat those. Check whether the tool can bind Left Option only. If not, bind it on a modifier combo that is free (e.g. Ctrl+Option, or Ctrl+Option+Cmd like MOV_WIN_MAC) and make NAV_MAC send that.
   - Candidates to evaluate: AeroSpace (i3-like tiling with its own workspaces, no SIP change; its default config already uses Alt+H/J/K/L focus and Alt+1..9 workspaces, close to the Linux binds), yabai + skhd (some features need SIP partly disabled), Amethyst. Verify current facts before choosing.
   - The user now prefers one terminal window per shell (new window, tiled by the window manager) over terminal panes, so the window manager should also tile terminal windows.
3. Keep the keymap stable apart from the Mac overlays: it is in a learning period (see "Decisions").

## How the keymap works now

- **PC mode** (default, Linux and Windows) and **Mac mode** (overlay layers `MAC`, `EXTRA_MAC`, `NAV_MAC`, `MOV_WIN_MAC`). Mac mode turns on automatically when Bluetooth profile index 1 ("BT 2") is active (`src/os_mode.c`, listens to `zmk_ble_active_profile_changed`); every other profile gives PC mode. BOARD + N = force PC mode, BOARD + M = force Mac mode. The nice!view shows the top layer name (`BASE` in PC mode, `MAC` in Mac mode).
- The keyboard is only used over Bluetooth, never USB.
- Key positions: row 0 = 0..12, row 1 = 13..27, row 2 = 28..41, thumbs = 42..47 (left outer 42, left middle 43, left inner 44, right inner 45, right middle 46, right outer 47). 6, 19, 20, 21, 34, 35 are the unused joystick/encoder positions.

## What the keyboard sends in PC mode

### BASE
| Key | Sends | Notes |
|---|---|---|
| Left outer thumb [42] | **Ctrl** | was Super before. Copy = [42] + C |
| Pinky corner [28] | **Super** | was Ctrl before. Tapped alone: SwayNC panel on Hyprland |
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
| Y | **Lock = Super+Backspace** (Hyprland lock bind) |
| T | **Power menu = Super+Esc** (Hyprland wlogout; added 2026-11-30) |
| U / I | PgDn / PgUp |
| O | PrtSc (Print) |
| A / S / D / F (hold) | Super / Alt / Ctrl / Shift, plain modifiers (no timing), e.g. D + arrows = Ctrl+arrows (word jump) |
| H J K L | ← ↓ ↑ → |
| ; | Select all (Ctrl+A) |
| N M , . / | Undo (Ctrl+Z), Cut (Ctrl+X), Copy (Ctrl+C), Paste (Ctrl+V), Redo (Ctrl+Shift+Z) |
| Left hand | brightness -/+ (consumer keys), mute, vol -/+, play/pause, next |

Terminal copy/paste: hold F (Shift) + `,` / `.` on EXTRA gives Ctrl+Shift+C / Ctrl+Shift+V.

### NAV (hold both inner thumbs) — unchanged
Alt+Shift+S, Alt+Shift+1..4 (send window to tmp/1..4); Alt+S, Alt+1..4 (go to workspace tmp/1..4); Y Alt+Q (Hyprland: close window), U Alt+W (kitty: close pane), I Alt+N (kitty: new window), O Alt+F (Hyprland: maximize); Alt+H/J/K/L focus; N Shift+Tab, M Tab, `,` Alt (hold `,` + M = Alt+Tab).

### MOV_WIN (hold C+V) — unchanged
Super+←↓↑→ (move), Super+U/I/J/K (move to corners ↖ ↗ ↙ ↘), Super+Enter (max with gaps), Super+Shift+Enter (max full). On Linux only the arrows are used (see "Decisions").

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

## What changes in Mac mode

Everything not listed is the same as PC mode (ACCENT sends Right Option + the same keys).

| Where | Key | PC mode | Mac mode |
|---|---|---|---|
| BASE | Left outer thumb [42] | Ctrl | **Cmd** (Copy = [42] + C stays the same motion) |
| BASE | Pinky corner [28] | Super | **Ctrl** |
| BASE | Top right [12] | Alt+Space | **Cmd+Space** (Spotlight) |
| BASE | Shift + tap Backspace [45] | Ctrl+Backspace | **Option+Backspace** (Left Option) |
| BASE | Right outer thumb [47] | hold Alt | hold **Option** (Left), tap = ACCENT |
| EXTRA | Y | Super+Backspace | **Ctrl+Cmd+Q** (lock) |
| EXTRA | T | Super+Esc | **Cmd+Esc** (transparent, undecided) |
| EXTRA | O | PrtSc | **Cmd+Shift+4** (area screenshot) |
| EXTRA | A / S / D / F | Super / Alt / Ctrl / Shift | Cmd / **Ctrl** / **Option** / Shift (D + arrows = Option+arrows, word jump) |
| EXTRA | ; and N M , . / | Ctrl+A, Ctrl+Z/X/C/V, Ctrl+Shift+Z | **Cmd**+A, Cmd+Z/X/C/V, Cmd+Shift+Z |
| NAV | all Alt+key | Alt+… | **Right Cmd**+… (see the loose ends above); `,` = Cmd for Cmd+Tab |
| MOV_WIN | all Super+key | Super+… | **Ctrl+Option+Cmd**+… (no effect without a window tool) |

## Linux side: results (ThinkPad, 2026-11-30)

Machine: Fedora 44, Hyprland 0.56 with the **Lua** config (`~/dotfiles/.config/hypr/lua/`, mainMod = ALT, helpers on SUPER), kitty, zsh + oh-my-zsh. Dotfiles repo: `Cartoone9/dotfiles` (public).

- **qwerty-fr**: Fedora has no package. The symbols file from release v0.7.3 is in the dotfiles at `.config/xkb/symbols/us_qwerty-fr` (GPL-2.0-or-later header added, body unchanged), `~/.config/xkb` links to it, and libxkbcommon reads that folder, so no root install. `input.kb_layout = "us_qwerty-fr"` in `settings.lua`. Checked with libxkbcommon: all 15 ACCENT codes give the right character and AltGr+Shift the capital; Right Alt sets only Mod5, Left Alt sets Mod1, so AltGr+Q/3/W never trigger the Alt+Q/3/W binds. User tested on the laptop keyboard: OK.
- **Caps Lock**: `caps:escape` was global, so the Corne's double-tap Caps Lock arrived as Escape. Now it is set only on the built-in keyboard (`at-translated-set-2-keyboard`); external keyboards get a real Caps Lock. User checked the laptop Caps Lock still gives Escape.
- **Hyprland binds** checked for every PC-mode shortcut: launcher, lock, NAV workspaces/special/focus/maximize, Alt+Tab, Super+arrows (swap), brightness and media keys all existed. Added: **PrtSc → area screenshot** (`ScreenShot.sh --area`, like Cmd+Shift+4), **Alt+Shift+Tab → previous window** (NAV's Shift+Tab with Alt held). **Retired Super+Delete** (the power menu's Logout button runs the same script).
- **kitty** (not Hyprland) answers NAV's Alt+W (close pane) and Alt+N (new OS window, same folder). Hyprland's Alt+Q closes the whole window. Hyprland intercepts none of kitty's pane keys (Alt+Enter split, Alt+Shift+N split off, Alt+Shift+M merge).
- **zsh**: kitty sends `^H` for Ctrl+Backspace (checked with kitty's own encoder), which zsh bound to single-character delete; now `bindkey '^H' backward-kill-word` (emacs and viins). Ctrl+←/→ already jumped words; Ctrl+Shift+C/V are kitty defaults.
- **Firmware**: the `keymap-v2` build passes; `src/os_mode.c` compiles only into the two left builds (normal + Studio), with no compiler warnings. The only annotation is GitHub's Node.js 20 deprecation warning from ZMK's shared workflow.
- **Ergonomics found**:
  - The right outer thumb [47] decides Alt vs accent by timing: hold it, press the letter, release the letter, then the thumb, and it is always Alt. A fast roll that releases the thumb first gives the accent (e.g. â instead of Alt+Q). NAV's Alt+Q/W/N never have that problem. For Alt+mouse drag, hold the thumb a moment before clicking.
  - With Super on the pinky corner [28], Super+Tab / Super+Shift+Tab (Hyprland groups) need the left pinky twice; Alt+Ctrl+Tab does the same job.
  - Alt+Enter cannot be pressed with the thumb Alt (Alt and Enter are both right-thumb keys). It works as EXTRA + S + Enter. Moot now: the user stops using terminal panes.
- Commits: dotfiles `bd20d77` (qwerty-fr, caps), `6320fca` (binds), `16dd5f7` (zsh), on `main` but **not pushed** as of this note. corne `c5d9a22` (Power menu key) + `e97d116` (drawing).

## Linux habits to match (for a Mac window manager)

Hyprland binds the user relies on (dwindle tiling; mainMod = Alt):

| Keys | Action | On the Corne |
|---|---|---|
| Alt+H/J/K/L | focus left/down/up/right | NAV + H J K L |
| Alt+Shift+H/J/K/L | move window | thumb Alt + Shift + H J K L |
| Super+arrows | swap window with neighbour | MOV_WIN + arrows |
| Alt+1..4 / Alt+Shift+1..4 | go to / send window to workspace (follows) | NAV left hand |
| Alt+S / Alt+Shift+S | toggle / send to the scratchpad workspace ("tmp") | NAV + A / Q |
| Alt+Tab / Alt+Shift+Tab | next / previous window | NAV: hold `,` + M / N |
| Alt+F / Alt+Shift+F | maximize toggle (keeps gaps and bar) / fullscreen | NAV + O / thumb Alt + Shift + F |
| Alt+Q | close window | NAV + Y |
| Alt+N | new terminal window (kitty), tiled next to the current one | NAV + I |
| Alt+V | float toggle | thumb Alt + V |
| Alt+Space | launcher | top right key |
| Super+Backspace / Super+Esc | lock / power menu | EXTRA + Y / EXTRA + T |
| Alt + drag, Alt + right-drag | move / resize with the mouse | thumb Alt |

## Not done yet

- **Flash** both halves with the newest successful "Build ZMK firmware" run on `keymap-v2` (BOARD + [0] puts the left half in the bootloader, BOARD + H the right half; or the reset buttons).
- If keymap changes were ever saved with ZMK Studio, the saved keymap can override the new one: restore the stock keymap in Studio, or flash `settings_reset` (this also clears the Bluetooth pairings).
- **Pair the Corne with the ThinkPad** on a PC profile (anything but BT 2), then run `hyprctl devices`: the Corne should show `l "us_qwerty-fr"` with `o ""`. Then test the accents and the NAV keys on Linux with the real keyboard.
- Push the three dotfiles commits (ThinkPad, `~/dotfiles`).

## Decisions (do not suggest these again)

Rejected by the user: ' and " on BASE (they stay on CODE), plain Shift instead of the double-tap Caps Lock, Right Shift on [41], `require-prior-idle-ms` on combos, home-row mods on BASE, Enter as accent hold-tap, an Alt+Enter combo or key (first: no Rider; C# in Visual Studio / VS Code; then on Linux: the user stops using kitty panes, so no Split key on NAV either). € and other extra qwerty-fr characters: not needed for now.

Decided on the ThinkPad (2026-11-30):
- **No Super+Enter / Super+Shift+Enter binds on Linux**: Alt+F / Alt+Shift+F already do it (added then removed: it put kitty in fullscreen by mistake). MOV_WIN's "Max gap" / "Max full" keys do nothing on Linux.
- **No MOV_WIN corners on Linux**: Hyprland tiles, Super+arrows swap, Alt+Tab cycles. Super+U/I stay unbound, Super+J/K keep cycling windows.
- **Super+Delete retired** on Linux; the power menu is Super+Esc, now EXTRA + T.
- **Separate terminal windows (Alt+N) instead of kitty panes.** The pane keys stay in kitty as a fallback.
- `caps:escape` stays on the laptop keyboard.

## Other computers (for reference)

- **Mac**: qwerty-fr installed (user folder). Still to do: remove the ABC/U.S. input source, restart, terminal "left Option as Meta". No window manager yet (see "Goal of the next session"): NAV sends Cmd+key (right Cmd, `RG`), the right outer thumb is Option, MOV_WIN sends Ctrl+Option+Cmd+… (no effect without a window tool).
- **Windows** (later): install qwerty-fr; GlazeWM binds for NAV/MOV_WIN (bind `lalt`, not `alt`, so AltGr accents do not trigger them; Win+U/I/K are Windows shortcuts); lock with [28]+L (Win+L) because the Lock key sends Super+Backspace; EXTRA + T sends Win+Esc there (closes Magnifier, otherwise nothing); test Ctrl+Alt+letter shortcuts in Visual Studio (Windows treats Ctrl+Alt as AltGr).
