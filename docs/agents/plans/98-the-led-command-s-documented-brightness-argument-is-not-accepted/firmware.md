# Firmware Plan: The led command's documented brightness argument is not accepted

Main plan: [plan.md](plan.md)

## Shared contracts

The only valid forms are `led <r> <g> <b>` and `led <#rrggbb>`.

## Implementation Steps

### Step 1 — Correct the LED comments
In the `// ===== LED ===== //` block, remove `[<brightness>]` from the comment above each of the two `led` branches. Change comments only; leave the code as it is.

## Files to Change
- `esp8266_deauther/CLI.cpp` — the two comments above the `led` branches.

## CI Checks
- `esp8266_deauther/`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

## Notes
- No new tests are needed for a comment-only change.
