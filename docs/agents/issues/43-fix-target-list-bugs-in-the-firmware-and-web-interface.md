# Issue: Fix target list bugs in the firmware and web interface

## Description

Bugs in the access point, station and saved name lists, found by reading the code while preparing #26. They have not been reproduced on a device.

## Problems

### Firmware

- **Saved names get the wrong channel.** `add name <name> -ap <id>` and `-st <id>` (`CLI.cpp`) save the device's current channel (`wifi_channel`), not the channel of the chosen access point or station. Attacks on saved names use the saved channel.
- **A failed edit deletes the saved name.** `Names::replace()` removes the entry before the new MAC address is validated. With an invalid MAC, the entry is lost and "replaced" is still printed. `Names::add()` also prints "added" when an invalid MAC made it add nothing.
- **`remove <type> <text>` removes entry 0.** The ID is read with `toInt()`, which returns 0 for text.
- **An unknown type selects access points.** `select <unknown>` and `deselect <unknown>` report a parameter error, then continue and apply to the access points.
- **The station menu can open the wrong access point.** The `AP` entry in `DisplayUI.cpp` calls `accesspoints.find(stations.getAP(...))`, but `getAP()` already returns the list position, so it is converted twice.
- **List order is not restored after an attack.** `Attack::start()` sorts the access points and stations by channel, and `Attack::stop()` does not sort them back. IDs are list positions, so they change, and a scan page loaded earlier acts on the wrong entries.

### Web interface

- **The name shown is not the name saved.** Adding a station from the scan page (`add()` in `scan.js`) saves its MAC address as the name, but shows `device_<n>` until the page is reloaded.
- **Adding a station without a listed access point fails.** Its access point index is -1, so `scanJson.aps[-1][5]` throws and the page is not updated.

## Expected behavior

- `-ap` and `-st` save the target's channel, unless `-ch` is given.
- An invalid MAC leaves the list unchanged and reports only the error.
- Non-numeric IDs in `remove` and unknown types in `select`/`deselect` report an error and change nothing.
- The station menu opens the station's own access point.
- When an attack stops, access points are sorted by signal strength and stations by packet count again.
- The scan page shows the name that was saved, and handles stations without a listed access point.

## Solution

### Acceptance criteria

- The problems above are fixed, and the firmware compiles.
- `webfiles.h` is regenerated if the web interface changes.
- `serialcommands.md` describes the new default channel of `add name`.
- If `docs/agents/functionalities/target-lists.md` or its option files exist, the mismatches fixed here are removed from them.

### Implementation notes

Firmware (each fix reuses a pattern already present elsewhere in the same files):

- **Channel on `add name -ap/-st`**: track the target's channel separately from an explicit `-ch` during argument parsing, so the final channel is `-ch` if given, else the AP's/station's current channel, else `wifi_channel` — independent of the order `-ap`/`-st`/`-ch` appear on the command line.
- **Failed edit deletes the name**: `strToMac()` (`functions.h`) already prints `F_ERROR_MAC` and returns `false` on an invalid MAC; `Names::internal_add(String, ...)` just needs to propagate that failure (return `bool`) so `Names::add()`/`Names::replace()` only print `N_ADDED`/`N_REPLACED` and set `changed` on success, and `Names::replace()` validates before calling `remove()` so a failed edit never deletes the existing entry.
- **`remove <type> <text>` removes entry 0**: reuse the `isInt()` check already used by `select`/`deselect` (`CLI.cpp:380`) before calling `.toInt()`, and call `parameterError()` instead when it fails.
- **Unknown type in `select`/`deselect`**: the `mode` determination at `CLI.cpp:383-386` falls through to `mode = 0` (APs) after `parameterError()`; add a `return;` there instead of letting execution continue.
- **Station menu opens wrong AP**: `DisplayUI.cpp:333` calls `accesspoints.find(stations.getAP(selectedID))`, but `Stations::getAP()` already returns the list position — drop the `accesspoints.find()` call and use the id directly.
- **List order not restored after an attack**: `Attack::stop()` is missing the `accesspoints.sort(); stations.sort();` pair already used elsewhere (e.g. `Attack::start(bool, ...)`'s no-mode-error branch) — add it there so the lists go back to their default RSSI/packet-count order.

Web interface:

- **Name shown ≠ name saved**: in `scan.js add()`, the station branch (`type == 1`) sets the displayed name to `"device_" + nameJson.length`, while the actual `add name` command sent to the firmware uses the station's MAC as the name — set the displayed name (and the pushed `nameJson` entry) to that same MAC string, mirroring what the AP branch (`type == 0`) already does with the SSID.
- **Adding a station without a listed AP**: guard the `scanJson.aps[scanJson.stations[id][5]][5]` lookup for `scanJson.stations[id][5] === -1` (no known AP) and fall back to an empty BSSID in that case, instead of indexing `scanJson.aps[-1]`.

### Scope boundaries

In scope: the 6 firmware bugs and 2 web bugs listed above, each in the function already named, plus the matching doc/acceptance-criteria updates. Out of scope: any other target-list bug not listed here (file a separate issue if one turns up) and on-device reproduction — the acceptance criteria only require a clean compile (see **Testing strategy**).

### Alternative solutions considered

- For the MAC-validation bugs: validate before mutating the list (reusing the existing `strToMac`/`check()` early-return pattern) rather than mutating first and rolling back on failure — simpler, and avoids a rollback path entirely.
- For the channel default: keep `wifi_channel` as the fallback and let `-ap`/`-st` supply a better default, rather than requiring `-ch` explicitly — preserves the existing convenience of `add name` without `-ch`.
- For the web name mismatch: update the UI optimistically to the value actually sent (no extra round-trip to the server) rather than waiting for a reload or a server confirmation.

### Edge cases

- Invalid/out-of-range `-ap <id>` or `-st <id>` when adding a name: `Accesspoints::getMacStr()`/`Stations::getMacStr()` already return an empty string via their `check()` guard, which the existing `mac.length() == 0` check in `CLI.cpp` already turns into `CLI_ERROR_MAC_LEN` — no extra handling needed once the fixes above are in place.
- `remove`/`select`/`deselect` with an out-of-range but numeric id: already bounds-checked by each list's own `check()`, unaffected by this issue.

### Backward compatibility

No changes to the saved-name storage format or to any CLI command's syntax — only validation order and sort/selection logic change, so existing saved names and scripts keep working.

### Testing strategy

- Firmware: extend `tests/firmware/` (the existing GoogleTest + Arduino-host-library harness) with unit tests for the testable, non-hardware-dependent pieces — `Names::add()`/`replace()` with valid and invalid MACs, and the `isInt()`-based id validation. CLI command parsing and the WiFi/display-dependent sorting can't run in that harness, so they're verified by compiling and by manual exercise of the CLI/menu on a device, as the issue already notes.
- Web interface: no JS test harness exists in this repo yet; verify the `scan.js` changes manually (adding a station with and without a listed AP, confirming the name shown).

### Performance & security considerations

Pure logic/validation fixes — no new attack surface, and no measurable performance impact (the same sort/validation work, just invoked correctly and in the right place).

### Hardware impact

No display layout or new feature involved — all boards/displays are affected equally and in the same (corrective) way; no measurable flash/RAM footprint change expected.

## Benefits

- Attacks and the display/menu act on the access point, station or saved name actually selected, with the channel that was actually saved.
- The web scan page shows the name that was actually saved, including for a station without a listed access point.
