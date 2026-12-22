# Issue: Fix scanning bugs in the firmware

## Description

Three bugs in the scanning code, found by reading it while preparing #25. They have not been reproduced on a device.

## Problems

- **No channel hopping with a single access point.** `Scan::nextChannel()` only hops when `accesspoints.count() > 1`. With exactly one known access point, a station scan stays on the starting channel, even if the access point uses another one.
- **The newest station is dropped when the list is full.** `Stations::removeOldest()` picks the entry with the highest last-seen time, which is the most recently seen station, not the oldest.
- **Division by zero in `Scan::getPercentage()`.** It divides by `sniffTime / 100`, which is zero when sniffing without a time limit (`-t 0`). The display's scan screen calls it without checking.

## Expected behavior

- With one known access point, a station scan with channel hopping enabled moves to that access point's channel.
- When the station list is full, the station that was seen longest ago is removed.
- A scan without a time limit never divides by zero, and the display shows something sensible instead of a percentage.

## Solution

### Fix approach

- **`Scan::nextChannel()`.** Change the guard from `accesspoints.count() > 1` to `accesspoints.count() > 0`. A plain `> 0` (rather than dropping the guard) also protects against a separate regression: with zero known access points, `apWithChannel()` would never match and the `do … while` would spin forever.
- **`Stations::removeOldest()`.** Invert the comparison: track the *lowest* `*getTime(i)` instead of the highest, so the entry kept as "oldest" is the one actually seen longest ago.
- **`Scan::getPercentage()`.** Guard the division (`sniffTime == 0` as well as `!isSniffing()`) so it always returns safely. On the display side, `DisplayUI::drawLoadingScan()` needs a way to tell a real 0% from "no limit set" — add a small public getter (e.g. `Scan::hasTimeLimit()` wrapping `sniffTime > 0`) and a new display string next to `DSP_SCAN_DONE` in `language.h` (e.g. `DSP_NO_LIMIT = "No limit"`, 8 characters, well under the 18-character `maxLen` line width) shown instead of a percentage when there is no time limit — mirroring the `SC_OUTPUT_A`/`SC_OUTPUT_B` branch already used for the serial output in `Scan::update()`.

### Scope

- `docs/agents/functionalities/scanning.md` already lists all three bugs under "Known mismatches", noting the firmware fix is tracked here and the documentation fix in #41. There is no real overlap: #41 is scoped to only `serialcommands.md` and `settings.md`, never touching `scanning.md`. So this issue removes just its own three bullets from `scanning.md`'s "Known mismatches" list (see acceptance criteria below) and, since the remaining bullets there are then all documentation-only mismatches, also drops the "firmware in #40" half of that section's intro sentence, leaving only the "#41" reference.
- Everything else mentioned in that same doc section (`maxCh`, the `chTime` default, command time units, the missing `wifi` mode in `serialcommands.md`) stays out of scope here — that is #41's work.

### Edge cases

- Exactly one known access point that is already on the current channel: `nextChannel()` must leave the channel unchanged (it will, since the `do … while` immediately matches).
- Zero known access points reaching `nextChannel()` (shouldn't normally happen — a station scan with none becomes a full scan per the docs): must not hang; covered by the `> 0` guard above.
- Several stations tied on the same last-seen time: `removeOldest()` keeps whichever one it meets first while scanning for the minimum — no behavior beyond picking a true minimum is required.
- `sniffTime == 0` is the normal "no limit" case (`-t 0` or the `wifi` sniffer mode), not an error state — the fix must treat it as such, not just avoid crashing.

### Testing strategy

Unit-testing any of the three fixes on the host would mean wiring either `Scan.cpp` (its `wifi.h`/`settings.h`/WiFi dependencies) or `Stations.cpp` (which, through `functions.h`, pulls in vendor lookup, `LittleFS`, and more) into `tests/firmware`, which today only builds `Clock.cpp` and `SimpleList` (#86). That's a test-infrastructure undertaking of its own, disproportionate to three small logic fixes. This issue relies on manual/device verification instead, as its "not reproduced on a device" note already implies; expanding the host test harness to cover `Scan.cpp`/`Stations.cpp` is better left to a future, dedicated infra issue if it's ever needed.

### Non-concerns

- **Backward compatibility:** already covered by the acceptance criterion below ("scans with several access points and a time limit behave as before").
- **Performance & security:** not applicable — pure logic fixes, no new attack surface or hot-path cost.
- **Hardware impact:** minimal — one new short display string (see `DSP_NO_LIMIT` above), no other board- or display-specific change.

### Acceptance criteria

- The three problems are fixed, and the firmware compiles.
- Scans with several access points and a time limit behave as before.
- If `docs/agents/functionalities/scanning.md` exists, the three limitations fixed here are removed from its "Known mismatches" list, and that list's intro sentence no longer mentions #40 once only #41's items remain in it.

## Benefits

Correct channel hopping, accurate station eviction, and a crash/hang-free display during untimed scans — the firmware starts matching the behavior `docs/agents/functionalities/scanning.md` already describes as intended.
