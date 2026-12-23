# Issue: Correct the web interface settings documentation

## Description

While enhancing #33 (document the web interface), the web-related defaults in `esp8266_deauther/A_config.h` were checked against [`settings.md`](../../settings.md). Two of them are documented with the opposite value of what the code sets. This follows the same pattern as the earlier documentation corrections #41, #44 and #47.

## Problem

`settings::setDefaults()` (`esp8266_deauther/settings.cpp`) assigns `data.web.enabled = WEB_ENABLED` and `data.web.captive_portal = WEB_CAPTIVE_PORTAL`. Both macros are defined in `A_config.h`:

- **`webInterface`.** `WEB_ENABLED` is `true`, so the web interface is on by default and `setup()` starts the access point without any command. `settings.md` documents `bool webInterface = false;`.
- **`captivePortal`.** `WEB_CAPTIVE_PORTAL` is `false`, so unknown paths return `404 FileNotFound` rather than the landing page. `settings.md` documents `bool captivePortal = true;`.

Both macros are guarded by `#ifndef`, and the one board block that redefines them (`A_config.h`, around lines 637-644) repeats the same values, so no supported board changes either default.

This matters beyond the text: a reader of `settings.md` would conclude the device does not bring up its access point until told to, when in fact it does so on every boot with the default SSID and password.

## Expected behavior

`settings.md` states the value the code actually uses for both settings.

## Solution

### Scope boundaries

Only `settings.md` changes. The defaults in `A_config.h` stay as they are. No other file needs a change: `docs/agents/functionalities/web-interface.md` already documents the real behavior and links to this issue for the `settings.md` fix.

### Alternative solutions

Changing the code instead (setting `WEB_ENABLED` to `false` and `WEB_CAPTIVE_PORTAL` to `true` so the defaults match today's `settings.md`) was considered and rejected: that would silently change real device behavior — the access point and captive portal are on for every existing board and user today — for a text mismatch. Correcting the documentation is the only change that fixes the mismatch without altering behavior.

### Testing strategy

No automated check applies to a markdown prose file. Verification is the manual diff against `A_config.h`/`settings.cpp` described above, extended here to the rest of the web-related entries: `ssid` (`AP_SSID = "pwned"`), `password` (`AP_PASSWD = "deauther"`), `channel` (`data.wifi.channel = 1` in `settings::setDefaults()`), `hidden` (`AP_HIDDEN = false`), `webSpiffs` (`WEB_USE_SPIFFS = false`) and `lang` (`DEFAULT_LANG = "en"`) were each checked against `settings.md` and all six already match — only `webInterface` and `captivePortal` are wrong. A repo-wide search also found no other file repeating the wrong defaults.

### Acceptance criteria

- `settings.md`'s `webInterface` entry reads `bool webInterface = true;`.
- `settings.md`'s `captivePortal` entry reads `bool captivePortal = false;`.
- Each entry's prose still matches its corrected default, and any wording implying the opposite behavior is adjusted.
- No firmware change: the code is correct, the documentation is not.
- Every other web-related entry in `settings.md` (`webSpiffs`, `lang`, `ssid`, `password`, `hidden`, `channel`) is checked against `A_config.h` in the same pass — already done above, with no further mismatch found.

## Benefits

`settings.md` matches actual firmware behavior, so a reader configuring or auditing a device is not misled into thinking the web interface and captive portal are off by default when they are in fact on for every supported board.
