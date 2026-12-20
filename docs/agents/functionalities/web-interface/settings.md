# Settings

The access point, the server and the translations work as described in [Web interface](../web-interface.md).

## What it does

Served at `/settings.html`. Shows every setting the firmware exposes and lets each one be changed. The settings themselves are documented in the root [settings.md](../../../../settings.md), and how they are stored belongs to [#34](https://github.com/darthjee/esp8266_deauther/issues/34) (not documented yet) — no setting values are listed here.

## What it shows

The form is generated entirely from `settings.json`, with no hardcoded field list: for each key, the input type follows the JSON value's type — a checkbox for a boolean, a number input for a number, a text input for a string — and `version` is rendered read-only. Under each field the page prints the `setting_<key>` translation as its description, so a key missing from a `.lang` file leaves that setting undescribed; see [#72](https://github.com/darthjee/esp8266_deauther/issues/72).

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

- A change is sent the moment a field changes, so **save** is about persisting to flash, not about applying the change. The page's own text ("Click save to make sure that your changes are applied") is looser than what the code does.
- **Reset** sends two commands in one request, separated by `;;` — the command line's own separator, documented in [command-line.md](../command-line.md). It resets the settings and immediately saves them, so the reset is persistent.

See [serialcommands.md](../../../../serialcommands.md#set) for `set`, [`save`](../../../../serialcommands.md#load-save), [`reset`](../../../../serialcommands.md#reset), [`reboot`](../../../../serialcommands.md#reboot) and [`stopap`](../../../../serialcommands.md#startap).

## How it works

- Loading reads `settings.json` straight from LittleFS; unlike the scan and SSID pages there is no `save` step first, so the file reflects the last save rather than the live values. A setting changed from the serial command line but not saved does not appear here until it is saved.
- **WiFi off** is the one button that ends the session: it runs `stopap` and then shows a browser alert saying the device must be restarted before it can be connected to again. There is no way back from the web interface, since the page it would be served from is gone.

## Limitations

- The form is generated from whatever keys `settings.json` holds, so a new firmware setting appears here automatically but without a description until a matching `setting_<key>` translation is added.
- Changes are applied immediately but not persisted until **save**; a reboot in between loses them.
- **WiFi off** cannot be undone from the browser.
- The root `settings.md` this page links out to documents the wrong defaults for `webInterface` and `captivePortal`; see [Web interface](../web-interface.md#limitations) and [#77](https://github.com/darthjee/esp8266_deauther/issues/77).
