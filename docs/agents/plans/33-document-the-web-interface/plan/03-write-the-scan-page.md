# Write the scan page

Create `docs/agents/functionalities/web-interface/scan.md` from `web_interface/scan.html` and `web_interface/js/scan.js`. This is the largest page file: it covers three tables, and it is the page where the temptation to restate [scanning.md](../../scanning.md) and [target-lists.md](../../target-lists.md) is strongest. Describe the controls and the requests; link for the meaning.

Open, as the other page files do, by deferring the shared behavior to [Web interface](../web-interface.md).

## What it does

The site's main page, served at `/scan.html`. It runs scans, shows what was found, and selects targets for a test. It renders three tables from two data files: access points and stations from `scan.json`, saved names from `names.json`.

## What it shows

One subsection per table, listing the columns as the JavaScript draws them, since the column set is the page's real contract with the firmware:

- **Access points** (`#apTable`, count in `#apNum`): id, SSID, name, channel, RSSI, encryption, a lock glyph, MAC, vendor, a select checkbox and a remove button. The RSSI cell is a coloured meter, not a number: the bar width is `RSSI + 130` percent, red under 50, orange under 70, green above. The name cell shows the saved name, or an **add** button when there is none. Selected rows get the `selected` class.
- **Stations** (`#stTable`, count in `#stNum`): id, vendor, MAC, channel, name, packet count, the access point it belongs to, last seen, select, remove. The access point cell is resolved by looking the index up in the access point table, so it is blank when the station has no listed access point.
- **Saved names** (`#nTable`, count in `#nNum`): id, MAC, vendor, name, AP-BSSID, channel, a save button, select, remove. The MAC, name, AP-BSSID and channel cells are `contentEditable`; **save** sends the edit.

Above the tables: the two scan buttons, a reload button, a channel selector (`All`, then 1 to 14) and a station scan time in seconds, defaulting to 15.

## How to use it

The exact requests, each verified against `scan.js` before being written:

| Action | Request |
|---|---|
| Scan access points | `run?cmd=scan aps -ch <ch>` |
| Scan stations | `run?cmd=scan stations -t <n>s -ch <ch>` |
| Reload | `run?cmd=save scan` then `scan.json`; `run?cmd=save names` then `names.json` |
| Select / deselect a row | `run?cmd=[de]select ap\|station\|name <id>` |
| Select / deselect all | `run?cmd=[de]select aps\|stations\|names` |
| Remove a row | `run?cmd=remove ap\|station\|name <id>` |
| Add a name from an access point | `run?cmd=add name "<ssid>" -ap <id>` |
| Add a name from a station | `run?cmd=add name "<mac>" station <id>` |
| Add an empty name | `run?cmd=add name device_<n> -m 00:00:00:00:00:00 -ch 1` |
| Save an edited name | `run?cmd=replace name <id> -n "<name>" -m "<mac>" -ch <ch> -b "<bssid>" [-s]` |

Link [serialcommands.md](../../../../serialcommands.md) for what each command does, and [scanning.md](../../scanning.md), [target-lists.md](../../target-lists.md) with its [access points](../../target-lists/access-points.md), [stations](../../target-lists/stations.md) and [names](../../target-lists/names.md) pages for the lists themselves.

## How it works

- Both scan buttons disable themselves and the reload button, then re-enable on a `setTimeout` — 2450 ms for an access point scan, the station scan time plus 1500 ms for a station scan — and reload on the same timer. Nothing checks whether the scan actually finished, so the table can be read back before the device is done.
- Selecting, removing and adding all update the page's own copy of the JSON first and redraw immediately, then send the command. The page therefore shows the intended state, not a confirmed one.
- Saving a name only sends anything when one of the four editable cells actually changed, and refuses a MAC that is not 17 characters, showing `ERROR: MAC invalid` in the status badge.
- Adding a name is refused client-side once the list holds 25 entries, with `Device Name List is full!`.

## Limitations

- The buttons re-enable on a timer rather than on the scan finishing, so a reload can land early and show stale rows.
- The page is served from the device's own access point, and a scan stops the server, so the page cannot be refreshed while a scan runs. Link the hub.
- Local edits are drawn before the firmware confirms them, so a rejected command leaves the page disagreeing with the device until the next reload.
- Adding a station that has no listed access point fails; this is already recorded in [stations.md](../../target-lists/stations.md) and tracked in [#43](https://github.com/darthjee/esp8266_deauther/issues/43). Link it rather than restating the cause.

## Files to Change

- `docs/agents/functionalities/web-interface/scan.md` — new; the scan page.
