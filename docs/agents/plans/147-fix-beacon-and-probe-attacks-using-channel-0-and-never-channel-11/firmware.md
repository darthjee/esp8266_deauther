# Firmware Plan: Fix beacon and probe attacks using channel 0 and never channel 11

Main plan: [plan.md](plan.md)

## Implementation Steps

### Step 1 — Correct channel selection and regression coverage

Change the three `attack_all_ch` mappings in `Attack::probeUpdate()`, `Attack::sendBeacon(uint8_t)`, and `Attack::sendProbe(uint8_t)` from `tc % 11` to `(tc % 11) + 1`. Keep the explicit-channel overloads and deauthentication path unchanged. Unskip `AttackAllChannelsUsesTheChannelsOneToEleven` and retain its exact channel-set assertion for the combined beacon and probe sends. Keep `StaysOnTheCurrentChannelByDefault` as coverage for the disabled setting; add a beacon advertised-channel assertion if it can be checked cleanly from the fake frame.

### Step 2 — Align the functionality documentation

Update the Beacon and Probe functionality pages to explain that enabling `beaconChannel` chooses channels 1 through 11 by SSID position and wraps after channel 11. Remove their current description of modulo 11 selecting the channel.

## Files to Change

- `esp8266_deauther/Attack.cpp` — map all-channel beacon and probe sends into the supported 1–11 range.
- `tests/firmware/attack_test.cpp` — enable the pending regression test and verify exact channel coverage, plus beacon advertised channel consistency if practical.
- `docs/agents/functionalities/attacks/beacon.md` — document corrected beacon channel selection.
- `docs/agents/functionalities/attacks/probe.md` — document corrected probe channel selection.

## CI Checks

- Firmware: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`).

## Notes

- The change is limited to the opt-in all-channel setting; default channel behavior and deauthentication are unchanged.
- Board verification is useful but not required for this arithmetic fix; the firmware host tests exercise the attack code with a fake radio.
