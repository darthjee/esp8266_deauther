# Write the settings page

Create `docs/agents/functionalities/web-interface/settings.md` from `web_interface/settings.html` and `web_interface/js/settings.js`. Open by deferring the shared behavior to [Web interface](../web-interface.md).

Mind the depth when linking the repo-root settings reference from here: it is `../../../../settings.md`, four levels up, not the sibling `settings.md` this file is named after. Getting this wrong would make the page link to itself.

## What it does

Served at `/settings.html`. Shows every setting the firmware exposes and lets each one be changed. The settings themselves are documented in the root [settings.md](../../../../settings.md) and how they are stored belongs to [#34](https://github.com/darthjee/esp8266_deauther/issues/34) — link both; list no setting values here.

## What it shows

The form is generated entirely from `settings.json`, with no hardcoded field list: for each key, the input type follows the JSON value's type — a checkbox for a boolean, a number input for a number, a text input for a string — and `version` is rendered read-only. Under each field the page prints the `setting_<key>` translation as its description, so a key missing from a `.lang` file leaves a setting undescribed. Say that explicitly and link [#72](https://github.com/darthjee/esp8266_deauther/issues/72).

Four buttons above the form: **save**, **reload**, **WiFi off** and **Reset**, plus **reboot**. The page's own info text notes that some settings need a reboot and that save should be clicked to be sure changes are applied.

## How to use it

| Action | Request |
|---|---|
| Load the form | `settings.json` directly |
| Change one setting | `run?cmd=set <key> "<value>"`, sent on every field change |
| Save | `run?cmd=save settings`, then reload |
| WiFi off | `run?cmd=stopap`, then a browser alert |
| Reset | `run?cmd=reset;;save settings` |
| Reboot | `run?cmd=reboot` |

Two points worth drawing out:

- A change is sent the moment a field changes, so **save** is about persisting to flash, not about applying the change. The page's own text ("Click save to make sure that your changes are applied") is looser than what the code does; document what the code does.
- **Reset** sends two commands in one request, separated by `;;` — the command line's own separator, documented in [command-line.md](../../command-line.md). It resets the settings and immediately saves them, so the reset is persistent.

Link [serialcommands.md](../../../../serialcommands.md) for `set`, `save`, `reset`, `reboot`, `stopap`.

## How it works

- Loading reads `settings.json` straight from LittleFS; unlike the scan and SSID pages there is no `save` step first, so the file reflects the last save rather than the live values. Confirm this against `wifi.cpp`'s handler set and `settings.cpp` before stating it, and note the consequence: a setting changed from the serial command line but not saved will not appear here.
- **WiFi off** is the one button that ends the session: it runs `stopap` and then shows a browser alert saying the device must be restarted before it can be connected to again. There is no way back from the web interface, since the page it would be served from is gone.

## Limitations

- The form is generated from whatever keys `settings.json` holds, so a new firmware setting appears here automatically but without a description until a `setting_<key>` translation is added.
- Changes are applied immediately but not persisted until **save**; a reboot in between loses them.
- **WiFi off** cannot be undone from the browser.
- The root `settings.md` documents the wrong defaults for `webInterface` and `captivePortal`; link [#77](https://github.com/darthjee/esp8266_deauther/issues/77) wherever this page points a reader at those two entries.

## Files to Change

- `docs/agents/functionalities/web-interface/settings.md` — new; the settings page.
