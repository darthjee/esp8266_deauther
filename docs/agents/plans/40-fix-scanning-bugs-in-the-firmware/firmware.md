# Firmware Plan: Fix scanning bugs in the firmware

Main plan: [plan.md](plan.md)

## Steps

- [01 — Fix channel hopping with a single known access point](firmware/01-fix-single-ap-channel-hop.md)
- [02 — Fix oldest-station eviction](firmware/02-fix-remove-oldest-station.md)
- [03 — Fix the scan percentage's division by zero](firmware/03-fix-scan-percentage-no-limit.md)
- [04 — Update the scanning functionality doc](firmware/04-update-scanning-doc.md)

## CI Checks

- `esp8266_deauther/`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

## Notes

- No new unit tests: wiring `Scan.cpp` or `Stations.cpp` into the host test harness (`tests/firmware`, which today only builds `Clock.cpp` and `SimpleList`, #86) would be a disproportionate test-infrastructure lift for three small logic fixes. Verification is manual/on-device, matching the issue's own "not reproduced on a device" note.
- `docs/agents/functionalities/scanning.md`'s remaining "Known mismatches" bullets (`maxCh`, the `chTime` default, command time units, the missing `wifi` mode) are #41's scope, not this issue's — Step 4 only touches the three bullets this issue fixes.
