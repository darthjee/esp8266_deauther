# firmware Plan: Fix SSID list encryption-copy and random-mode bugs

Main plan: [plan.md](plan.md)

## Context

Four independent bugs in the SSID list (`esp8266_deauther/`), found by reading the code while preparing #27:

- `add ssid -ap <id>` (`CLI.cpp:425`) always marks the clone as WPA2.
- `SSIDs::cloneSelected()` (`SSIDs.cpp`) always marks clones as WPA2.
- `SSIDs::load()` never restores the `random` flag saved in `/ssids.json`.
- `enable random <interval>` (`CLI.cpp:555`) treats an `s`/`m`/`min`-suffixed interval as 1000x/60000x too long.

Each fix is scoped to its own function; none changes the on-disk `/ssids.json` format. See the issue's "Alternative solutions considered" for why each approach below was chosen over the alternatives.

## Steps

- [01 — Fix add ssid -ap's encryption copy](firmware/01-fix-add-ssid-ap-encryption-copy.md)
- [02 — Fix cloneSelected's encryption copy](firmware/02-fix-cloneselected-encryption-copy.md)
- [03 — Restore random mode on load](firmware/03-restore-random-mode-on-load.md)
- [04 — Fix enable random's interval units](firmware/04-fix-enable-random-interval-units.md)

## CI Checks

- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

## Notes

- Steps 2 and 3 each have a corresponding test already written and skipped in `tests/firmware/ssids_test.cpp` (`SSIDsPendingTest.CloneSelectedDoesNotMarkAnOpenNetworkAsWpa2`, `SSIDsPendingTest.LoadRestoresRandomMode`); each step's own file says exactly how to un-skip it.
- Steps 1 and 4 touch only `CLI.cpp`, which has no unit-test harness yet (no `cli_test.cpp`) — verify those two by code reading and by `firmware_build` compiling cleanly, per the issue's acceptance criteria.
- If `docs/agents/functionalities/ssid-list.md` exists and documents any of these four bugs as a known mismatch, remove that mismatch once its fix lands (per the issue's acceptance criteria).
