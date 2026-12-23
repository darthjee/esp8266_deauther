# Plan: Correct the web interface settings documentation

Issue: [77-correct-the-web-interface-settings-documentation.md](../issues/77-correct-the-web-interface-settings-documentation.md)

## Overview

`settings.md` documents `webInterface` and `captivePortal` with the opposite of the value `A_config.h`/`settings.cpp` actually default them to. This plan corrects only those two entries (and their prose) in `settings.md`; no firmware change.

## Context

`settings::setDefaults()` (`esp8266_deauther/settings.cpp`) assigns `data.web.enabled = WEB_ENABLED` (`true` in `A_config.h`) and `data.web.captive_portal = WEB_CAPTIVE_PORTAL` (`false` in `A_config.h`). `settings.md` currently says the opposite for both (`webInterface = false`, `captivePortal = true`). The one board override block in `A_config.h` (around lines 637-644) repeats the same values, so this is wrong for every supported board.

The other web-related entries (`ssid`, `password`, `channel`, `hidden`, `webSpiffs`, `lang`) were already checked against `A_config.h`/`settings.cpp` during discussion and all six already match — no further correction needed there. `docs/agents/functionalities/web-interface.md` already documents the real behavior and cross-links to issue #77, so it needs no change either.

## Implementation Steps

### Step 1 — Correct `webInterface` and `captivePortal` in `settings.md`

- Change the `webInterface` entry's code line to `bool webInterface = true;` and adjust its prose ("Enables web interface.") if it implies the interface starts off.
- Change the `captivePortal` entry's code line to `bool captivePortal = false;` and adjust its prose ("Enables captive portal for access point (if enabled).") if it implies the portal starts on.
- Leave every other entry in the file untouched.

## Files to Change

- `settings.md` — correct the `webInterface` and `captivePortal` default values and any prose that assumed the old (wrong) defaults.

## Notes

- No firmware change: `A_config.h`/`settings.cpp` are already correct and stay as they are.
- Verified during discussion that `ssid`, `password`, `channel`, `hidden`, `webSpiffs` and `lang` already match the code — only `webInterface` and `captivePortal` need fixing.
