# web Plan: Fix target list bugs in the firmware and web interface

Main plan: [plan.md](plan.md)

## Shared contracts

- `add name <name> -ap <id>` / `add name <name> station <id>` will, once the firmware fix lands, default the saved channel to the target's own channel instead of `wifi_channel`. `scan.js`'s existing calls already omit `-ch` for both adds, so **no command string needs to change** here to pick up that fix.

## Implementation Steps

### Step 1 — Show the name actually saved when adding a station

In `web_interface/js/scan.js`, `add()`'s station branch (`case 1`) sends `add name "<mac>" station <id>` — the station's MAC address is the name actually saved — but sets both the displayed name (`scanJson.stations[id][2]`) and the pushed `nameJson` entry's name field to `"device_" + nameJson.length`, a placeholder that has nothing to do with what was sent. The scan page therefore shows a name that doesn't match `/names.json` until the page is reloaded (which re-reads the real saved name).

Fix: set `scanJson.stations[id][2]` and the name field of the pushed `nameJson` entry to `scanJson.stations[id][0]` (the station's MAC, the same value already interpolated into the `add name` command), mirroring how the AP branch (`case 0`) already sets `scanJson.aps[id][1] = scanJson.aps[id][0]` (the SSID, which is what it actually sends).

### Step 2 — Handle adding a station without a listed access point

Still in `add()`'s station branch, the pushed `nameJson` entry's BSSID field looks up `scanJson.aps[scanJson.stations[id][5]][5]`. When the station has no known access point, `scanJson.stations[id][5]` is `-1`, so `scanJson.aps[-1]` is `undefined` and indexing `[5]` on it throws a `TypeError` — the whole `add()` call aborts partway through (after the `getFile()` request already fired), and the scan page is never updated to reflect the (partially) added entry.

Fix: guard the lookup for `scanJson.stations[id][5] === -1` and use an empty string for the BSSID in that case, instead of indexing `scanJson.aps[-1]`.

## Files to Change

- `web_interface/js/scan.js` — in `add()`'s `case 1` (station), set the displayed/stored name to the station's MAC instead of a `device_<n>` placeholder, and guard the AP-index lookup against `-1`.
- `esp8266_deauther/webfiles.h` — regenerate with the web converter (`utils/web_converter/webConverter.py`, see `docs/agents/functionalities/development-tools/web-converter.md`) after `scan.js` changes, per this issue's acceptance criteria.

## Notes

- No JS test harness exists in this repo (`.circleci/config.yml`'s `web_interface_checks` job is a placeholder: "nothing was tested"). Verify both fixes manually: add a station that has a listed access point and confirm the shown name matches the MAC sent, then add a station with no listed access point and confirm the row is added without a thrown error.
