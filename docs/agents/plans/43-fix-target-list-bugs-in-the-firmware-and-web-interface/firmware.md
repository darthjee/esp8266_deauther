# firmware Plan: Fix target list bugs in the firmware and web interface

Main plan: [plan.md](plan.md)

## Shared contracts

- `add name <name> -ap <id>` / `-st <id>` will default the saved channel to the target's own channel instead of `wifi_channel`, unless `-ch` is given explicitly — the web agent relies on this: its existing `scan.js` calls already omit `-ch` for AP/station adds, so they need no change to pick up the fix.

## Steps

- [01 — Fix the saved channel on `add name -ap`/`-st`](firmware/01-add-name-channel.md)
- [02 — Stop a failed name edit from deleting the entry](firmware/02-names-invalid-mac.md)
- [03 — Validate the numeric id in `remove`](firmware/03-remove-id-validation.md)
- [04 — Stop an unknown `select`/`deselect` type from falling through to access points](firmware/04-select-deselect-unknown-type.md)
- [05 — Fix the station menu opening the wrong access point](firmware/05-station-menu-ap.md)
- [06 — Restore sort order when an attack stops](firmware/06-attack-stop-sort.md)
- [07 — Update the firmware-side docs for these fixes](firmware/07-docs.md)

## CI Checks

- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

## Notes

- None of the six bugs get a new automated test. `docs/agents/specs/component-tests/firmware-unit-tests.md` ("What is tested") already states that `Attack`, `Scan`, `wifi`, `DisplayUI`, `CLI` and `led` "get no unit tests for now. They are only compiled" — this rules out tests for bugs 1, 3, 4, 5 and 6 (all in `CLI.cpp`, `DisplayUI.cpp` or `Attack.cpp`). Bug 2 (`Names`) has no test file yet either (`tests/firmware/` has no `names_test.cpp`); the same spec doc's "Pending tests" table already lists `Names::replace()` with an invalid MAC as a known-#43 case to cover once the (separately tracked) `Names`/`SSIDs`/`Stations` test suite is written — adding that whole suite is bigger than this issue and is left to that future work. All six bugs are instead verified by a clean compile (`firmware_build`) and the existing `firmware_tests` suite continuing to pass, plus manual exercise of the CLI/menu on a device, as the issue itself already expects (it was found by reading the code, not reproduced on a device).
- The web interface's `add name` calls already omit `-ch`, so step 01 alone fixes the channel shown there too — no coordination needed beyond the shared contract noted above.
