# Handoff: keymap v2 (archived)

> **Archived on 2026-11-30**, when `keymap-v2` was merged into `main`. Both halves were flashed and everything works. The "Status" and "Not done yet" sections below are the state before the flash; they are kept as written.

Note between Claude sessions on the user's computers during the keymap v2 work (formerly `HANDOFF.md` at the repo root).

## Status (2026-11-30)

- The keymap was reworked on the Mac (2026-11-29/30) so one firmware works on macOS, Linux (ThinkPad) and a future Windows work laptop.
- **Linux side: done** on the ThinkPad (2026-11-30), see "Linux side: results". The keymap got one new key there: EXTRA + T = Super+Esc (power menu).
- **Mac side: done** on the Mac (2026-11-30), see "Mac side: results". AeroSpace replaces Rectangle; NAV_MAC now sends Ctrl+Option (AeroSpace binds) instead of Cmd; EXTRA + T does nothing on the Mac.
- **Firmware**: the build before the Mac changes passed; rebuild after the push. **Not flashed yet.** The Corne is not paired with the ThinkPad yet.
- **Next session: flash and test on real hardware** (see "Not done yet").

## Goal of the next session

1. Flash both halves, pair BT 2 (Mac) and BT 3 (Linux, ThinkPad P14s). BT 1 is for the PC, BT 4 and BT 5 are free.
2. Run the hardware checks in "Not done yet" on each computer.
3. Keep the keymap stable: it is in a learning period (see "Decisions"). Fix only real bugs found in the tests.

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
| Right outer thumb [47] | **hold = Alt, tap = next key from ACCENT** | balanced hold-tap, 200 ms; **the underglow is blue while ACCENT is on** (new, 2026-11-30, `src/accent_led.c`) |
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
- BOARD: BT 1..5 on A S D F G (BT 1 = PC, BT 2 = Mac, BT 3 = Linux / ThinkPad P14s, BT 4 and BT 5 free), Clear BT on Z, Bootloader on [0] (left half) and H (right half), PC mode on N, Mac mode on M, RGB keys.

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
| EXTRA | T | Super+Esc | **nothing** (`&none`: no power menu on macOS) |
| EXTRA | O | PrtSc | **Ctrl+Cmd+Shift+4** (area screenshot to the clipboard; Cmd+Shift+4 belongs to AeroSpace) |
| EXTRA | A / S / D / F | Super / Alt / Ctrl / Shift | Cmd / **Ctrl** / **Option** / Shift (D + arrows = Option+arrows, word jump) |
| EXTRA | ; and N M , . / | Ctrl+A, Ctrl+Z/X/C/V, Ctrl+Shift+Z | **Cmd**+A, Cmd+Z/X/C/V, Cmd+Shift+Z |
| NAV | Alt+key | Alt+… | **Ctrl+Option**+… (AeroSpace: focus H/J/K/L, workspaces 1..4 and S, + Shift to send, Q close, F full screen) |
| NAV | W / N | Alt+W / Alt+N | **Cmd+W / Cmd+N** (app close / new window; kitty: new window in the same folder) |
| NAV | `,` | Alt | **Cmd** (hold `,` + M = Cmd+Tab) |
| MOV_WIN | all Super+key | Super+… | **Ctrl+Option+Cmd**+… (AeroSpace swaps on the arrows; the other keys are unbound, like on Linux) |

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
- Commits: dotfiles `bd20d77` (qwerty-fr, caps), `6320fca` (binds), `16dd5f7` (zsh), pushed to `main`. corne `c5d9a22` (Power menu key) + `e97d116` (drawing).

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

## Mac side: results (2026-11-30)

Machine: macOS 26 (Darwin 25.5), kitty 0.51.1, zsh + oh-my-zsh. Dotfiles: `~/dotfiles`, branch `macos`. Mac-only configs live in `~/dotfiles/macos/` (outside `.config/`, so Linux never links them and merges from `main` never touch them): `macos/kitty` (moved from the archived `Cartoone9/Kitty-config` repo; old copy in `~/.config/kitty.bak`) and `macos/aerospace`, linked to `~/.config/kitty` and `~/.config/aerospace` by `install.sh` on macOS. The user wants Mac configs never mixed with the Linux ones.

- **qwerty-fr**: the Homebrew cask (0.7.3) put it in `/Library/Keyboard Layouts/qwerty-fr.bundle` (system-wide, not the user folder). Its Option layer, read from the `.keylayout`, gives every ACCENT character (W é, 3 ê, E è, A à, Q â, D ë, C ç, U ù, 7 û, 8 î, 9 ô, K ï, P œ, [ «, ] »). Other Option keys that type something: B ß, N ñ, M math dead key, H ÿ, J ü, L ö, S æ.
- **Rectangle** was found starting at login with shortcuts on plain Option: Option+arrows (halves), Option+U/I/J/K (corners), Option+Enter (maximize). They took Option+←/→ (the Mac word jump, EXTRA + D + arrows) and most likely Right Option+U/K (ù, ï). Replaced by AeroSpace.
- **AeroSpace** (tiling, like Hyprland): config in `~/dotfiles/macos/aerospace/aerospace.toml`, linked to `~/.config/aerospace` by `install.sh` on macOS. Every bind is on **Ctrl+Option** (Ctrl+Option+Cmd for the swaps), never plain Option: AeroSpace modifiers are only `cmd`, `alt`, `ctrl`, `shift` (no left/right), and plain Option + key types qwerty-fr characters.
  - Ctrl+Option + H/J/K/L focus; + 1..4 workspace; + Shift + 1..4 send the window (focus follows); + S / Shift + S workspace "S" (stands in for Hyprland's "tmp" special workspace: `workspace --auto-back-and-forth S`, since AeroSpace has no scratchpad); + Q `close`; + F `fullscreen` (keeps the outer gaps); + V float toggle.
  - Focus follows the mouse (`focus-follows-mouse.enabled = true`), like Hyprland's `follow_mouse = 1`; no cursor warp on keyboard focus changes, like `no_warps = true`. Limit: menus that apps draw themselves (Discord, VS Code popups) are not ignored, so crossing another window on the way can move the focus.
  - Cmd+H/J/K/L also move the focus (user's choice, like Alt+H/J/K/L on Linux on the laptop keyboard). This takes Cmd+H/J/K/L from every app: VS Code panel (Cmd+J) and Cmd+K chords, browser address bar (Cmd+L), kitty clear (Cmd+K).
  - Cmd+1..4 also go to workspace 1..4, and Cmd+Shift+1..4 also send the window (the user's old macOS desktop keys, laptop keyboard habit). For this, macOS "Switch to Desktop 1-4" and the screenshot keys Cmd+Shift+3 / Cmd+Shift+4 must be off (Keyboard Shortcuts > Mission Control / Screenshots), and only one macOS desktop is used (AeroSpace makes its own workspaces). Cmd+1..4 no longer select browser/editor tabs. Cmd+Shift+5 still opens the screenshot tool, and EXTRA + O sends Ctrl+Cmd+Shift+4 on the Mac.
  - Ctrl+Option+Cmd + arrows: `swap` with the neighbour (MOV_WIN, like Super+arrows).
  - **Speed problem, solved 2026-11-30**: opening and closing windows took 1.5-3 s to retile, for every app. Cause: AeroSpace finds new/closed windows in a "complete refresh" that asks every running app and waits for all answers (AeroSpace issue #1615). A stuck Firefox process did not answer one call, so every refresh waited the 1.5 s timeout. **Restarting Firefox fixed it.** If it comes back, restart Firefox first; if it is frequent, try `accessibility.force_disabled = 1` in Firefox `about:config` (untested).
  - How it was found: AeroSpace writes signposts to the macOS log. `/usr/bin/log show --last 5m --signpost --style compact --predicate 'process == "AeroSpace" AND eventType == "signpostEvent" AND signpostName BEGINSWITH "get"'`, pair begin/end per thread ID: one thread (= one app) had every `get` at exactly 1.50 s. Quitting apps one at a time shows which one. Do not poll `aerospace list-windows` while measuring: every CLI call starts a refresh and hides or distorts the delay.
  - AeroSpace's own `close` (Ctrl+Option+Q = NAV + Y, the same key as Alt+Q on Linux) retiles at once even when an app is stuck, because AeroSpace removes the window itself.
  - Gaps 14 (inner and outer), like Hyprland's gaps_in 7 per side / gaps_out 14.
  - Focused window border like Hyprland (F92672 active, 454545 inactive, 2 px): JankyBorders (`brew install FelixKratz/formulae/borders`), started by AeroSpace's `after-startup-command`.
  - Dwindle ("snail") tiling like Hyprland, always side by side first (user's choice: 1 | 2, then 2 / 3, then 3 | 4...): an `on-window-detected` callback runs `~/.config/aerospace/dwindle.sh`, which sets the workspace root to h_tiles (`layout --root`, because closing windows can flatten the tree and turn the root vertical), then joins each new window (from the 3rd tiled one on a workspace) with the previously focused window using `join-with` (left in an h_tiles parent, up in a v_tiles one), so each new window turns the split by 90°. It relies on AeroSpace inserting a new window right after the most recent window (source, v0.21.3).
  - Service mode: Ctrl+Option+Shift+; then Esc (reload config), R (reset layout), F (float toggle), Backspace (close all but current).
- **kitty**: the kitty docs say kitty treats both Option keys as Alt for its own shortcuts, and these win over typing. So `map alt+w close_window` would close the window when typing é (Right Option+W), and `alt+[` / `alt+]` would eat « ». New `~/.config/kitty/macos.conf`, loaded by `include ${KITTY_OS}.conf` at the end of `kitty.conf`: `macos_option_as_alt left` (Left Option = Meta for zsh, Right Option types accents), `no_op` on alt+w/b/n/m/[/]/f/left/right, and `cmd+n` = new OS window in the same folder (the Mac side of NAV's Alt+N). Checked by loading the config with kitty's own Python: the last map of each of these keys is the `no_op`. `alt+enter` (pane) stays.
- **zsh**: kitty sends `^[[1;3D` / `^[[1;3C` for Left Option+←/→; oh-my-zsh binds only the Ctrl versions. Added `backward-word` / `forward-word` binds in `~/dotfiles/.zshrc` (branch `macos`). Option+Backspace (`^[^?`) already deletes a word in zsh.
- **Launcher**: Mac mode's top right key sends Cmd+Space. On this Mac, Spotlight and Raycast are both set to Cmd+Space.
- **Shortcut audit (2026-11-30)**: every NAV_MAC / MOV_WIN_MAC key matches an AeroSpace bind; qwerty-fr has no dead keys on the plain and Shift levels (CODE's ` ~ ^ ' " type directly). macOS system shortcuts that take Corne keys, to turn off in Keyboard Shortcuts: Show Desktop F11 / Shift+F11 (VS Code Step Into / Step Out), "Move focus to the window toolbar" Ctrl+F5 (VS Code Run Without Debugging), "Select the previous input source" Ctrl+Space and the next one Ctrl+Option+Space (VS Code Trigger Suggest; with U.S. still enabled next to qwerty-fr, Ctrl+Space switched the layout and broke the accents: remove U.S.).

## Not done yet

- **Flash** both halves with the newest successful "Build ZMK firmware" run on `keymap-v2` (BOARD + [0] puts the left half in the bootloader, BOARD + H the right half; or the reset buttons).
- If keymap changes were ever saved with ZMK Studio, the saved keymap can override the new one: restore the stock keymap in Studio, or flash `settings_reset` (this also clears the Bluetooth pairings).
- **ACCENT light** (any computer): tap the right outer thumb; both halves must turn light sky blue (hue 200, user asked for a visible blue, not dark blue) for as long as the ACCENT layer is on (until the next key, or the sticky layer's own 1 s timeout), then go back off (LEDs are off by default). Turn Caps Lock on (red), tap the accent key again: blue, then back to red. Turn Caps Lock off: the light goes off. `src/accent_led.c` saves the underglow state when ACCENT turns on (on/off, color, effect), sets blue + solid + on through the behavior queue (so the right half gets the commands too, like the Caps Lock macro), and puts the saved state back when ACCENT turns off. Not compiled locally: check the CI build.
- **Pair the Corne with the ThinkPad** on BT 3 (Linux), then run `hyprctl devices`: the Corne should show `l "us_qwerty-fr"` with `o ""`. Then test the accents and the NAV keys on Linux with the real keyboard.
- **Mac, user steps** (not done by Claude): install AeroSpace (`brew install --cask nikitabobko/tap/aerospace`), link its config (now `~/dotfiles/macos/aerospace`, done by `install.sh --links-only`), start it and allow Accessibility; quit Rectangle and remove it from the login items; add the qwerty-fr input source and remove U.S., then log out and in; restart kitty (`macos_option_as_alt` needs a restart). Then check the config with `aerospace reload-config --dry-run`.
- **Mac, hardware checks** (pair BT 2; the nice!view must show `MAC`): in kitty, every ACCENT key types its character (é must not close the window), Shift for capitals; EXTRA + D + ←/→ jumps words and Shift + Backspace deletes a word, in kitty and in VS Code; NAV + H/J/K/L, 1..4, S, Q, F drive AeroSpace; MOV_WIN + arrows swap windows; Cmd+C/V on the left outer thumb; EXTRA + Y locks.

## Decisions (do not suggest these again)

Rejected by the user: ' and " on BASE (they stay on CODE), plain Shift instead of the double-tap Caps Lock, Right Shift on [41], `require-prior-idle-ms` on combos, home-row mods on BASE, Enter as accent hold-tap, an Alt+Enter combo or key (first: no Rider; C# in Visual Studio / VS Code; then on Linux: the user stops using kitty panes, so no Split key on NAV either). € and other extra qwerty-fr characters: not needed for now.

Decided on the ThinkPad (2026-11-30):
- **No Super+Enter / Super+Shift+Enter binds on Linux**: Alt+F / Alt+Shift+F already do it (added then removed: it put kitty in fullscreen by mistake). MOV_WIN's "Max gap" / "Max full" keys do nothing on Linux.
- **No MOV_WIN corners on Linux**: Hyprland tiles, Super+arrows swap, Alt+Tab cycles. Super+U/I stay unbound, Super+J/K keep cycling windows.
- **Super+Delete retired** on Linux; the power menu is Super+Esc, now EXTRA + T.
- **Separate terminal windows (Alt+N) instead of kitty panes.** The pane keys stay in kitty as a fallback.
- `caps:escape` stays on the laptop keyboard.

Decided on the Mac (2026-11-30):
- **AeroSpace instead of Rectangle**, with every bind on Ctrl+Option (or Ctrl+Option+Cmd), never plain Option (qwerty-fr accents).
- **NAV's W and N stay Cmd+W / Cmd+N on the Mac** (app keys), not AeroSpace binds.
- **No power menu on the Mac**: EXTRA + T does nothing there.
- **No Alt+Shift+H/J/K/L window move on the Mac** (it would need plain Option); MOV_WIN + arrows swap instead.

## Other computers (for reference)

- **Mac**: see "Mac side: results". NAV sends Ctrl+Option+key (AeroSpace), W/N send Cmd+W/Cmd+N, the right outer thumb is Option, MOV_WIN sends Ctrl+Option+Cmd+… (AeroSpace swaps on the arrows).
- **Windows** (later): install qwerty-fr; GlazeWM binds for NAV/MOV_WIN (bind `lalt`, not `alt`, so AltGr accents do not trigger them; Win+U/I/K are Windows shortcuts); lock with [28]+L (Win+L) because the Lock key sends Super+Backspace; EXTRA + T sends Win+Esc there (closes Magnifier, otherwise nothing); test Ctrl+Alt+letter shortcuts in Visual Studio (Windows treats Ctrl+Alt as AltGr).
