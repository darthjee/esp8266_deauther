# scan.js spec

Add `tests/web_interface/spec/scan.spec.js`, loading `scan.html` with `harness.loadPage("scan.html", ["site.js", "scan.js"])`. `scan.js` keeps module-level `nameJson`/`scanJson`, populated either by calling `load()` against the real `scan.json`/`names.json` fixtures or by assigning them directly in a spec's `beforeEach` for tests that don't need the fetch chain.

Relies on: [web-interface.md](../../specs/component-tests/web-interface.md#what-is-tested) (the `scan.js` row) and [#pending-tests](../../specs/component-tests/web-interface.md#pending-tests) for the `#43` cases.

Cover, each as its own `describe`:

- **`drawScan()`** — assign `scanJson` from the `scan.json` fixture shape (6 APs, 3 stations) and assert:
  - AP row RSSI meter colour class from `width = parseInt(rssi) + 130`: red when `< 50`, orange when `< 70`, green otherwise (use fixture RSSIs -57/-80/-81/-82/-83/-90, which land in orange/red across the set — pick at least one of each threshold).
  - The lock emoji (`&#x1f512;`) appears only when `enc != "-"`.
  - A row gets the `selected` class when the AP's/station's last array element is `true`.
  - An AP/station with an empty name renders the `<button onclick='add(...)'>` add button instead of the name.
  - Station-to-AP name lookup: a station whose AP index (`stations[i][5]`) is `>= 0` shows that AP's SSID in the `ap` column; one with no match (use a fixture row or a `beforeEach`-assigned one) shows an empty cell.
- **`drawNames()`** — assert the names table renders one row per `nameJson` entry, with the name cell truncated to 16 characters (`substring(0, 16)`).
- **`load()`** — with `harness.installClock(window)` installed, call `load()` and assert `page.commands` contains `"save scan"` and `"save names"` (any order, since both chains fire independently); after both `getFile` callbacks resolve (synchronous in the stub), assert `window.scanJson`/`window.nameJson` match the fixtures and that `drawScan()`/`drawNames()` ran (e.g. via the rendered table row counts).
- **`scan(type)`** — with the clock installed:
  - `scan(0)`: asserts the last pushed command is `"scan aps -ch <ch>"` (read the `#ch` select's selected value from the real `scan.html` markup), `#scanOne`/`#scanZero`/`#RButton` end up disabled/hidden as `scan.js` sets them, and that ticking the clock past `elxtime` (2450ms) fires both `buttonFunc` (re-enables the paired button) and `load()`.
  - `scan(1)`: set `#scanTime`'s value, assert the command is `"scan stations -t <n>s -ch <ch>"`, and that the scheduled tick uses `parseInt(scanTime) * 1000 + 1500`.
- **`selectRow(type, id, selected)`** — for `type` 0 and 1, assert the command is `"select ap <id>"`/`"deselect ap <id>"` or the `station` equivalent depending on `selected`; for `type` 2, assert `save(id)` is invoked (a command for the name's `replace name` is pushed when the field changed) before the `"select name <id>"`/`"deselect name <id>"` command.
- **`selectAll(type, select)`** — assert the command is `"select aps"`/`"deselect aps"`, `"select stations"`/`"deselect stations"`, or `"select names"`/`"deselect names"`, and that every row's trailing flag is set to `select`.
- **`remove(type, id)`** — for each of the three types, assert the matching array (`scanJson.aps`, `scanJson.stations`, `nameJson`) is spliced at `id` and the command is `"remove ap <id>"`/`"remove station <id>"`/`"remove name <id>"`.
- **`save(id)`** — seed a `nameJson` row and the page's `#name_<id>_mac`/`_name`/`_apbssid`/`_ch` cells; changing at least one cell and calling `save(id)` sends `replace name <id> -n "<name>" -m "<mac>" -ch <ch> -b "<apbssid>" [-s]` only when something changed (calling it again unchanged sends no new command); a MAC not 17 characters long shows `"ERROR: MAC invalid"` via `showMessage` instead of sending the command.
- **`add()`**, AP case (`type` 0) and manual case (`type` 2) — tested normally per the hub:
  - AP: assert the command `add name "<ssid>" -ap <id>"`, that `scanJson.aps[id][1]` becomes the SSID, and a new `nameJson` row is pushed.
  - Manual: assert the command `add name device_<n> -m 00:00:00:00:00:00 -ch 1`, and the pushed `nameJson` row's defaults (`"00:00:00:00:00:00"`, `""`, `"device_<n>"`, `""`, `1`, `false`).
- **The two `#43` pending cases**, both in `add(1, id)` (the station branch), each an `it` whose first statement is `pending("Known bug #43")` followed by the assertion for the **correct** behaviour (dead code today, live once the bug is fixed and the `pending()` line is removed):
  1. The displayed name (`scanJson.stations[id][2]` set to `"device_" + nameJson.length`) should match the name actually sent to the device (`"<station MAC>"`) — assert they are equal.
  2. Adding a station whose AP index (`scanJson.stations[id][5]`) is `-1` should not throw — assert calling `add(1, id)` does not throw (today it does, from `scanJson.aps[-1][5]`).

## Files to Change

- `tests/web_interface/spec/scan.spec.js` — new spec file, created.
