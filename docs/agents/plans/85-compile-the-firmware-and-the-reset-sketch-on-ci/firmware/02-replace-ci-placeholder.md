# Replace the CircleCI placeholder with a real build job

Replace the `firmware_build` placeholder in `.circleci/config.yml` with a real job, in `cimg/base:2026.11`, that pins and installs `arduino-cli` 1.6.1 (verified against the SHA-256 `dfc19ec8da960ac5ab8b527a8964ce1ba9252b29bf025971c496efc3294f24c4` of its Linux 64-bit archive) and the `deauther:esp8266` 2.7.5 board package (via the board manager URL already in `arduino-cli.yaml`, checked by `arduino-cli` itself against the Spacehuhn index), caches `~/.arduino15/packages` keyed on both pinned versions, then calls `.claude/scripts/check_firmware.sh` (from Step 01) to compile the six boards and `Reset_Sketch/` one after the other, printing each build's flash and RAM sizes without enforcing a limit. It follows the shared CI rules: stays in the `test` workflow, runs on every branch and tag, needs no secrets.

Relies on: [firmware-build.md](../../../specs/component-tests/firmware-build.md#decisions), [firmware-build.md](../../../specs/component-tests/firmware-build.md#ci-job), [specs.md](../../../specs/component-tests/specs.md#ci-rules)

## Files to Change

- `.circleci/config.yml` — remove the `firmware_build` placeholder job invocation and define a real `firmware_build` job: download and SHA-256-verify the pinned `arduino-cli` archive, install the pinned board package, restore/save the `~/.arduino15/packages` cache keyed on both pinned versions, then run `.claude/scripts/check_firmware.sh`.
