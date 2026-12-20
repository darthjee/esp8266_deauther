# SSIDs

The access point, the server and the translations work as described in [Web interface](../web-interface.md).

## What it does

Served at `/ssids.html`. Edits the SSID list that the beacon and probe tests use. What the list is and how the firmware treats it belongs to [ssid-list.md](../ssid-list.md) — see it for the padding, the 60-entry cap and the random-mode semantics.

## What it shows

- An add form: an SSID field capped at 32 characters, a WPA2 checkbox, a number of clones (1 to 60) and an **Overwrite** checkbox, which is **checked by default**.
- Two add buttons: **add**, and **clone selected APs**.
- The list table (`#ssidTable`): id, the SSID in a `contenteditable` cell, a clickable lock glyph toggling WPA2, a save button and a remove button.
- A random-mode button (`#randomBtn`) whose label switches between the `enable_random` and `disable_random` translations depending on `ssidJson.random`, with an interval field beside it.
- A reload button and the page's own info text.

## How to use it

The exact requests, verified against `ssids.js`:

| Action | Request |
|---|---|
| Reload | `run?cmd=save ssids` then `ssids.json` |
| Add | `run?cmd=add ssid "<name>"[-f] -cl <clones> [-wpa2]` |
| Clone selected access points | `run?cmd=add ssid -s[ -f]` |
| Save an edited row | `run?cmd=replace ssid <id> -n "<name>" [-wpa2]` |
| Toggle the lock | the same `replace ssid` request, with the flag flipped |
| Remove a row | `run?cmd=remove ssid <id>` |
| Remove all | `run?cmd=remove ssids` |
| Enable random mode | `run?cmd=enable random <interval>` |
| Disable random mode | `run?cmd=disable random` |

`-f` comes from the **Overwrite** checkbox, so the default is to force. `add ssid`, `remove ssid`/`remove ssids` and `enable`/`disable random` are documented in [serialcommands.md](../../../../serialcommands.md); `replace ssid` is not documented there at all — see [#47](https://github.com/darthjee/esp8266_deauther/issues/47).

## How it works

- **add** does nothing at all when the SSID field is empty; there is no message.
- After sending the command, the page pushes the new entries onto its own copy of the list, dropping the oldest entry once it holds 60, and redraws. It does not reload, so what is shown is the page's prediction of the result.
- **clone selected APs** sends its command and redraws nothing — the page's own info text tells the user to click Reload afterwards. This is designed behavior, not a bug.
- Toggling the lock flips the flag in the local copy, redraws, then saves that row.
- **remove all** empties the local list before sending `remove ssids`.
- Saving a row cuts the name to 32 characters client-side.
- Both random-mode buttons reload when their command returns, so random mode is the one action on this page whose result is read back from the device.
- The page's `disableRandom()` function is empty and unused; `enableRandom()` sends `enable random` or `disable random` depending on the current state and handles both directions by itself.

## Limitations

- The add form silently does nothing on an empty SSID.
- Cloning the selected access points does not refresh the table; the user must reload.
- Everything but random mode is drawn optimistically, so a command the firmware refuses leaves the page wrong until a reload.
- `serialcommands.md` has no entry for `replace ssid`, the command this page sends to save an edited row or toggle its lock; see [#47](https://github.com/darthjee/esp8266_deauther/issues/47).
