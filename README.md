# Keyball61

This is the custom C keymap for the split RP2040 Keyball61, built as `keyball/keyball61:default`. It keeps the same physical layout on macOS and Windows, with OS-specific shortcuts, trackball controls, and synchronized lighting.

## Layers and thumb controls

| Role | macOS | Windows | What it provides |
| --- | --- | --- | --- |
| Base | `0` (`MAC_BASE`, startup) | `3` (`WIN_BASE`) | QWERTY, number row, modifiers, Leader, and shortcuts. |
| Symbols | `1` (`MAC_SYMBOL`) | `4` (`WIN_SYMBOL`) | F1–F11, digits, shifted symbols, and brackets. Hold the Symbols thumb key (`MO`). |
| Navigation | `2` (`MAC_NAVIGATION`) | `5` (`WIN_NAVIGATION`) | `H`/`J`/`K`/`L` arrows, Page Up/Down, tab and screenshot shortcuts, media, and mouse controls. |
| Options | `6` (`OPTIONS`) | Shared | OS switching, underglow toggle, mouse controls on both sides, and keep-awake. |

- **Navigation:** Hold the Navigation thumb key for momentary access, or tap it five times to latch the layer (`TT`). When latched, press the same physical key again to return to Base.
- **Options:** While Navigation is active, press the Symbols thumb position. In Options, press the backtick position for macOS or `1` for Windows. These are manual layer switches (`TO`), not OS detection or a saved boot preference. `Tab` toggles underglow from Options.

## QMK shortcuts and key reuse

- **Mod-Tap:** The inner Space and Minus keys double as Ctrl and Alt when held, without replacing the plain Space thumb key. Esc becomes Hyper (Ctrl+Shift+Alt+GUI) on macOS or Windows/GUI on Windows. The macOS `F13` thumb key becomes Meh (Ctrl+Shift+Alt) when held.
- **Combos:** There are 17 definitions, including OS variants. On the Base layers, `A+Z`, `S+X`, `D+C`, and `F+V` are undo, cut, copy, and paste (Command on macOS, Ctrl on Windows). `F+R` is Alfred paste on macOS and clipboard history on Windows; macOS also has `S+W` for Alfred snippets and `Q+A` for Mission Control. Both modes share `;` + `'` for Enter, `D+F` or `J+K` for Ctrl, and `C+V` or `M+,` for Alt.
- **Leader:** Tap the thumb key between GUI and Enter, then type a sequence with up to 350 ms between keys. For example, `Leader` then `C` opens a tmux window and `Z` or `V` splits a pane using the `Ctrl+B` prefix. `Leader` then `Tab` sends Command+Tab on macOS or Alt+Tab on Windows. There are also browser and other app shortcuts in `leader_end_user()`; the host apps still need to recognize the emitted shortcuts.
- **Tap Dance + Extra Keys:** On either Navigation layer, the `/` and `\` positions send volume down/up on a single tap and rewind/fast-forward on a double tap. Mute and play/pause dances are defined but not assigned to keys.

## Trackball and Mouse Keys

The custom PMW3360 driver defaults to **500 CPI** and a scroll divider of **4** (one-eighth of the raw movement), unless overridden by saved Keyball settings. Hold a scroll key to use the ball as a wheel, and release it to return to pointer movement.

| Action | Position on Navigation and Options | Extra position on Options |
| --- | --- | --- |
| Scroll with the current snap mode (`SCRL_MO`, vertical by default) | `D` | `K` |
| Horizontal-only scroll (`SCRL_MO_HOR`) | `C` | `,` |
| Left click | `F` | `J` |
| Right click | `V` | `M` |

Positions are named by their Base-layer labels. Releasing `SCRL_MO_HOR` restores **vertical** snapping, not the previous snap setting. Auto Mouse support is compiled in, but this keymap does not bind an Auto Mouse toggle or define a dedicated Auto Mouse layer.

**Keep-awake:** On Options, the inner right `Alt/Minus` position is assigned `INSOMNIA`. When enabled, it uses Mouse Keys to nudge the pointer left and right about every two seconds. Selecting either Base layer turns it off. Currently `INSOMNIA` shares the value of `KC_NO`, so other physically populated but unassigned positions on Options can also toggle it.

## Lighting and OLED burn-in mitigation

RGBLight underglow uses **green** for macOS layers, **teal** for Windows layers, and **pink** for Options. The USB-connected half displays key, trackball (including CPI and scroll mode), and layer status. The secondary OLED shows an icon for the highest active layer: a Mac face, Windows logo, infinity symbol, navigation arrows, or gear. It gets layer flags through `RGBLIGHT_SPLIT`.

| Default | Behavior |
| --- | --- |
| OLED contrast `96` out of `255` | Limits the active contrast on both panels. |
| OLED off after **60 s** idle | Dims in steps over the final **500 ms**, then turns both panels off. |
| Icon shifts **1 px every 30 s** | The secondary icon moves horizontally between offsets of **−8 and +8 px** while the display is active. It redraws only when the artwork or offset changes. |
| Underglow off after **5 min** idle | A blackout layer blanks the LEDs without changing the saved RGB settings. |

The idle cutoff limits screen-on time, lower contrast reduces brightness, and pixel shifting spreads wear on the secondary display. The OLEDs and underglow share the primary half's key/trackball activity timer. The keymap disables QMK's separate OLED idle timer (`OLED_TIMEOUT = 0`) so the halves do not time out independently. When USB is configured, key or trackball activity wakes the displays and restores the underglow if it was enabled.

The primary sends `KEYBALL_LIGHTING_SYNC` on state changes, with a **250 ms** heartbeat while lighting is requested. If the secondary hears nothing for **1 s**, it goes dark on its own.

## Build and customize

To compile and flash for RP2040:
```
qmk compile -kb keyball/keyball61 -km default -j8
qmk flash -kb keyball/keyball61 -km default -j8
```


| File | What to change there |
| --- | --- |
| [`keymap.c`](keymap.c) | Key bindings, combos, Leader sequences, tap dances, layer colors, and split lighting logic. |
| [`config.h`](config.h) | OLED brightness and idle/pixel-shift timings, RGB idle timeout, Leader settings, and split lighting transaction ID. |
| [`rules.mk`](rules.mk) | Keymap feature flags: split keyboard, RGBLight, OLED, Leader, Combos, Mouse Keys, Tap Dance, and Extra Keys. |
| [`oled_artwork.h`](oled_artwork.h) | Secondary OLED bitmaps. |
| [`../../keyboard.json`](../../keyboard.json), [`../../config.h`](../../config.h), [`../../rules.mk`](../../rules.mk) | Board layouts, pin and matrix settings, and driver selection. |
| [`keyball.c`](../../../lib/keyball/keyball.c), [`keyball.h`](../../../lib/keyball/keyball.h) | Shared Keyball motion, scroll, and CPI code. Changes here can affect other Keyball builds. |

