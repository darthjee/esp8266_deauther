# Firmware Plan: Fix the send commands transmitting frames with an invalid MAC address

Main plan: [plan.md](plan.md)

## Implementation Steps

### Step 1 — Check `strToMac()`'s result in the `send` branches

In `esp8266_deauther/CLI.cpp`, the `send deauth`, `send beacon` and `send probe` branches of `CLI::runCommand()` each call `strToMac()` and discard its boolean return value:

- `send deauth` (around lines 1075-1087): `strToMac(list->get(2), apMac);` (line 1078) and `strToMac(list->get(3), stMac);` (line 1079), followed unconditionally by the "Deauthing ... -> ..." output (lines 1082-1085) and `attack.deauthDevice(...)` (line 1086).
- `send beacon` (around lines 1090-1101): `strToMac(list->get(2), mac);` (line 1092), followed by the "Sending Beacon ..." output (lines 1097-1099) and `attack.sendBeacon(...)` (line 1100).
- `send probe` (around lines 1104-1115): `strToMac(list->get(2), mac);` (line 1106), followed by the "Sending Probe ..." output (lines 1111-1113) and `attack.sendProbe(...)` (line 1114).

`runCommand()` returns `void`, and the existing convention elsewhere in the same function (`set` branch, `CLI.cpp:804` and `:807`) and in `Names::internal_add` (`Names.cpp:493`) is `if (!strToMac(...)) return;`. Apply the same pattern here, guarding each call site right where it happens, **before** any of that branch's "sending"/"deauthing" output or its attack-method call:

- `send deauth`: guard both `apMac` and `stMac` conversions — either one failing must stop the command with no output beyond `strToMac()`'s own "ERROR: MAC address invalid" line, and no call to `attack.deauthDevice(...)`.
- `send beacon` and `send probe`: guard their single `mac` conversion the same way, before their "Sending ..." message and before calling `attack.sendBeacon(...)`/`attack.sendProbe(...)` respectively.

Do not change `strToMac()` itself, its error message, or any other caller (e.g. `Names.cpp`'s `setMac`/`setBSSID`, which still discard the return value and are out of scope for this issue). Valid commands must keep behaving exactly as before, including their existing "Deauthing"/"Sending Beacon"/"Sending Probe" output.

### Step 2 — Enable and extend the CLI tests

In `tests/firmware/cli_attack_test.cpp`:

- Remove the `GTEST_SKIP() << "Known bug #154";` line (and its preceding comment, if any) from `CliSendTest.SendsNoDeauthFrameToAnInvalidAddress` (around line 305) and from `CliSendTest.SendsNoBeaconOrProbeFromAnInvalidAddress` (around line 312), so both tests run for real.
- `SendsNoDeauthFrameToAnInvalidAddress` currently only exercises an invalid AP MAC (`run("send deauth bogus 00:aa:bb:cc:dd:02 3 6")`) with a valid station MAC. Since Step 1 must reject either invalid address, extend this test (or add a sibling case in the same test) to also cover an invalid station MAC with a valid AP MAC, e.g. `run("send deauth 00:aa:bb:cc:dd:01 bogus 3 6")`, asserting the same "ERROR: MAC address invalid" output and `fake::radio.frames.empty()`.
- `SendsNoBeaconOrProbeFromAnInvalidAddress` already covers both `send beacon bogus fake 6` and `send probe bogus fake 6` — no new case needed there, just un-skip it.
- Confirm the already-passing tests for valid input (`DeauthenticatesAStation`, `SendsABeacon`, `SendsAProbeRequest`, and `SendsNothingWithMissingOrExtraArguments`) still pass unmodified, since they check for the "Deauthing"/"Sending Beacon"/"Sending Probe" output and transmitted frame contents that Step 1 must preserve for valid commands.

## Files to Change
- `esp8266_deauther/CLI.cpp` — guard each `strToMac()` call in the `send deauth`, `send beacon` and `send probe` branches with an early return on failure, before any output or attack-method call.
- `tests/firmware/cli_attack_test.cpp` — un-skip `CliSendTest.SendsNoDeauthFrameToAnInvalidAddress` and `CliSendTest.SendsNoBeaconOrProbeFromAnInvalidAddress`; extend the deauth test to also cover an invalid station MAC with a valid AP MAC.

## CI Checks
- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

## Notes
- `apMac`/`stMac`/`mac` are zero-initialized buffers (not truly uninitialized), but on a failed `strToMac()` they are left at that zero value and currently still get echoed and transmitted — the fix must stop processing before either happens.
- `Names.cpp`'s `setMac`/`setBSSID` and the bssid leg of `internal_add` still discard `strToMac()`'s return value; they are unrelated existing behavior, explicitly out of scope per the issue.
