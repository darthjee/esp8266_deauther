# Issue: Document settings and persistence

## Description

Document how settings and data are kept across restarts, and how to reset or wipe them.

This page owns the **storage mechanism** and the **reset paths**. It is the counterpart to the two settings pages that already exist: the root `settings.md` lists what each individual setting means, and `docs/agents/functionalities/web-interface/settings.md` describes the browser form — that page already defers "how they are stored" to this issue.

### Files

- `docs/agents/functionalities/settings.md`
- `docs/agents/functionalities.md`: turn this functionality's name into a link

### Shape

A single flat page, not a hub. The clock is a hub because each mode is a distinct option the user picks between; autosave, the boot counter and the reset paths are aspects of one mechanism, not alternatives. Size it like `display.md`.

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface), **How it works**, **Related files and settings**, **Limitations**.

All links below are written as they should appear on the finished page, which lives at `docs/agents/functionalities/settings.md`: siblings are bare names, the hub is `../functionalities.md`, and the repository root is `../../../`.

## Problem

Settings and persistence are the last undocumented part of how the device behaves between restarts, and the one most likely to surprise someone reading the code:

- There are two copies of the settings — the EEPROM blob and `/settings.json` — and nothing says which one is authoritative or who reads which.
- Five different things reset or wipe data, at three different scopes (settings, LittleFS, the whole EEPROM plus WiFi credentials), and they are spread across `esp8266_deauther.ino`, `CLI.cpp`, `A_config.h` and `Reset_Sketch/`.
- The boot counter silently formats storage after repeated failed boots, which looks like data loss with no cause unless you know it exists.

`web-interface/settings.md` already points here for "how they are stored", so the gap is referenced from documentation that is already published.

## Expected Behavior

### Where the data lives

Make the split explicit, because it is counter-intuitive:

- **EEPROM is the only copy the firmware reads back.** `EEPROMHelper` (a thin wrapper over the Arduino `EEPROM` library) stores the whole `settings_t` struct as one binary blob at `SETTINGS_ADDR` (100), inside an EEPROM of `EEPROM_SIZE` (4095) bytes. `BOOT_COUNTER_ADDR` (1) holds the boot counter.
- **`/settings.json` is written on every save and never read by the firmware** — but it is not dead: the web interface fetches it directly to build its form (`web_interface/js/settings.js`). So the file is the web UI's view of the last save, which is why a setting changed over serial but not saved does not show up in the browser.
- The struct layout *is* the storage format. `MAGIC_NUM` (3416245) only proves something was written by this firmware, not that the field layout matches.

### The settings lifecycle

- `settings::load()` at setup: reads the blob, and if `magic_num` matches, adopts it, overwrites the three version fields with the compiled-in version, and **saves again**; if it does not match, calls `reset()` and saves. Either way it repairs an invalid station or AP MAC with a random one and ends by setting `changed = true`.
- Changing a setting goes through the `set*` setters, each of which sets `changed = true`. A change takes effect immediately; it is not persisted until a save.
- `settings::save(force)` writes only when `force` is set or `changed` is true, then writes `/settings.json` and clears `changed`.
- `settings::print()` dumps the same JSON to the console in a flattened form.

### How to use it

- **Serial command line**: `get <setting>`, `set <setting> <value>`, `save settings`, `load settings`, `reset`, plus `format` and `sysinfo` for the filesystem side. Link to [serialcommands.md](../../../serialcommands.md) for each rather than restating the syntax.
- **Web interface**: link to [web-interface/settings.md](web-interface/settings.md), which already covers the form and its buttons. Do not restate them.
- **Display**: there is no settings screen; the only display involvement is the `Resetting...` screen shown while the reset button is held.

### Autosave

What it saves and how often: `loop()` calls `names.save(false)`, `ssids.save(false)` and `settings::save(false)` when `autosave.enabled` is set and the interval has elapsed. The same comparison is duplicated in `CLI.cpp` for the script/queue path. Because each `save(false)` is a no-op unless that object is dirty, an idle device does not rewrite flash.

Document the interval as the code computes it, and link the mismatch to the filed issues below rather than repeating the analysis.

### Resetting and wiping

Cover all six paths, as a table of what each one clears:

| Path | Clears |
|---|---|
| Reset button held 5 s | Settings only — `reset()` then `save(true)`. Shows `Resetting...` on the display, sets the LED to scan mode, blocks for 2 s, then restores the previous screen. |
| `reset` serial command | Settings in RAM only — it does **not** save, so a reboot undoes it. This is why the web interface sends `reset;;save settings`. |
| `RESET_SETTINGS` build flag | Settings — `reset()` + `save()` instead of `load()` at setup. |
| `FORMAT_SPIFFS` / `FORMAT_EEPROM` build flags | LittleFS / the whole EEPROM, at every boot while defined. |
| Boot counter | LittleFS **and** the whole EEPROM, after 3 boots that never reached `loop()`. |
| `Reset_Sketch/` | EEPROM, LittleFS, and the stored WiFi credentials (`ESP.eraseConfig()`), then reboots. Also replaces the firmware. Its `README.md` gives three ways to apply it: the sketch, the `reset_*.bin` images, and `blank_1MB.bin`. |

### The boot counter

`checkBootNum()` reads a `{magic_num, boot_num}` struct, and returns true only when the magic number matches *and* `boot_num < 3`, incrementing it as it goes. A failing check formats LittleFS and the EEPROM and resets the counter to 1. The counter is cleared back to 1 on the first pass through `loop()` (`booted`), so only a crash before that point counts as a failed boot.

### Persisted files

One table listing every file kept in LittleFS, each pointing at the functionality that owns its content, so this page stays about the mechanism:

| File | Owner |
|---|---|
| `/settings.json` | this page, plus the root [settings.md](../../../settings.md) for the values |
| `/names.json` | [Target lists](target-lists.md) |
| `/ssids.json` | [SSID list](ssid-list.md) |
| `/scan.json` | [Scanning](scanning.md) |
| `/autostart.txt` | [Serial command line](command-line.md) |

### Limitations to state

- **The AP password is stored and served in cleartext**: in the EEPROM blob, in `/settings.json`, which the web interface serves to any client connected to the access point, and in the output of `print` and `get password`.
- **A struct change silently invalidates saved settings.** `MAGIC_NUM` does not encode the layout and is not bumped per version, so firmware whose `settings_t` differs reads an old blob as valid and interprets the bytes at the new offsets.
- **Not every board has a reset button.** `RESET_BUTTON` falls back to pin 0 only when no other button already uses pin 0; otherwise it is 255, and `SimpleButton` treats 255 as "no pin" — `enable()` skips `pinMode` and `read()`/`update()` are guarded, so the button is inert rather than broken. `MALTRONICS` sets it to pin 5.
- **Autosave defects**: see the filed issues below; document the behavior as it is today.
- `EEPROM_SIZE` is 4095 while `Reset_Sketch/` clears 4096 bytes — harmless, but worth a line since the two numbers look like they should match.

## Solution

### Sources

`settings.{h,cpp}`, `EEPROMHelper.h`, `A_config.h`, `esp8266_deauther.ino` (setup and loop), `CLI.cpp` (`get`/`set`/`reset`/`load`/`save`), `Reset_Sketch/`, `web_interface/js/settings.js`.

### Scope

- Only documentation files change. Bugs found while documenting go in separate issues.
- Link to `serialcommands.md` and `settings.md` for the command and settings references instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.
- The individual settings stay in the root `settings.md`. The browser form stays in `web-interface/settings.md`.
- The content of `names.json`, `ssids.json`, `scan.json` and `autostart.txt` stays with the functionality that owns each; this page only lists them and links out.

### Bugs already filed

Found while enhancing this issue and filed separately, per the scope rule above. The page documents current behavior and links to them in **Limitations**; none of them blocks this work:

- [#82](https://github.com/darthjee/esp8266_deauther/issues/82) — `settings::reset()` never applies the autosave defaults, so `AUTOSAVE_ENABLED` and `AUTOSAVE_TIME` reach no code path and a reset can leave autosave disabled.
- [#83](https://github.com/darthjee/esp8266_deauther/issues/83) — the autosave interval is compared against a `millis()` delta, but `AUTOSAVE_TIME` is `60` and `settings.md` documents `30000` ms; the three disagree.
- [#84](https://github.com/darthjee/esp8266_deauther/issues/84) — `load/save settings <file>` is documented in `serialcommands.md` but the CLI branch is commented out, so it fails with a parameter error.

Once #83 is fixed, the autosave interval stated on this page needs a one-line correction. That is accepted rather than blocking: the page documents behavior as it is today, the same way `clock.md` documents its four known bugs.

### Testing strategy

Same as the other documentation issues: every statement checked against the current code, and all relative links resolve. There is no firmware test suite to extend.

### Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/settings.md`.
- The page covers all six reset/wipe paths and says what each one clears.
- The page states that EEPROM is the firmware's source of truth and that `/settings.json` exists for the web interface.
- Every persisted file is listed with a link to the functionality that owns its content.
- The three limitations above (cleartext password, struct-layout hazard, boards without a reset button) are stated.
- Every statement about behavior has been checked against the current code.
- All relative links resolve.

### Dependencies

None outstanding. This was a sub-issue of [#23](https://github.com/darthjee/esp8266_deauther/issues/23) and depended on [#24](https://github.com/darthjee/esp8266_deauther/issues/24) ("Create the functionalities documentation hub") for `functionalities.md` and the template; #24 is closed and both exist. It does not depend on the other functionality sub-issues, nor on the bug issues above.
