# Issue: Compile the firmware and the reset sketch on CI

**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

**Agent(s):** `firmware`

## Context

The `firmware_build` CircleCI job is a placeholder that always passes: the firmware and `Reset_Sketch/` have no real compile check today. `utils/arduino-cli-compile.py` also ignores `arduino-cli`'s exit status and prints `OK` for every board, which would hide a compile failure in the script that makes the release binaries.

This issue implements part of the spec for #59. The spec hub is the path in this issue's `**Spec hub:**` pointer. The hub is the technical source of truth: where it and this issue disagree on technical detail, the hub wins.

**Implements:** [firmware-build.md](docs/agents/specs/component-tests/firmware-build.md)

## What to do

Per `firmware-build.md`'s `## Decisions`, `## Layout and tools` and `## CI job`:

- Replace the `firmware_build` placeholder in `.circleci/config.yml` with a real job, in `cimg/base:2026.11`, that compiles — one after the other — the six representative boards (`NODEMCU`, `DSTIKE_DEAUTHER_OLED`, `DISPLAY_EXAMPLE_SPI`, `DSTIKE_DEAUTHER_WATCH_V2`, `MALTRONICS`, `LYASI_7W_E27_LAMP`) and `Reset_Sketch/`, printing each build's flash and RAM sizes without enforcing a limit, and following the shared `## CI rules` in the hub.
- Pin `arduino-cli` to 1.6.1, verified against its SHA-256, and the `deauther:esp8266` package to 2.7.5.
- Cache `~/.arduino15/packages`, keyed on both pinned versions.
- Extend `.claude/scripts/check_firmware.sh` so it compiles the same targets as CI by default and accepts board names to compile fewer, and have CI call this script. Validate any board name argument against the known board list first, exiting non-zero with the list of valid names on an unknown one rather than passing it straight to `arduino-cli`.
- Fix `utils/arduino-cli-compile.py` to exit non-zero when a board fails to compile, since it ignores the compiler's exit status today and this script makes the release binaries. It has no automated caller today — only the maintainer, running it by hand to cut release binaries — so the stricter behavior cannot break anything else. Keep compiling the remaining boards after one fails, so a single bad board doesn't block the other release binaries in the same run, but track failures and exit non-zero at the end, printing which boards failed.
- Measure the real CircleCI job time, and record it in the part's `## Measured results`. If the single job exceeds 10 minutes, open a follow-up issue to split it rather than growing it in place.
- Carry the `**Implements:**` links above to the hub sections this issue implements.

## Acceptance criteria

- The six boards and `Reset_Sketch/` compile on CI; a broken source file fails the job.
- `utils/arduino-cli-compile.py` exits non-zero when any board fails to compile.
- No placeholder job is left where this issue's job replaces `firmware_build`; say so in the pull request, since once this and the web interface issue (#5 of the breakdown) have both landed, no placeholder job remains and the maintainer can protect `main`.
- The checks table in `docs/agents/contributing.md` is updated for the new/changed check.
- `check_firmware.sh` rejects an unknown board name with a clear error instead of passing it through to `arduino-cli`.
- Before opening the pull request, confirm locally that a deliberately broken source file fails both `check_firmware.sh` and `arduino-cli-compile.py` (then revert the breakage), the same way `firmware-build.md`'s `## Measured results` were produced.

## Dependencies

None.

## Out of scope

- Unit tests for firmware logic (issues 2, 3 and 4 of the breakdown).
- The web interface and Python utilities checks (issues 5 through 9).
- Fixing the known bugs (#40, #43, #46, #50, #67), releases, deploys, and `.github/workflows/nightly.yml`.
- Compiling all 37 boards — the hub decided six representative ones are enough.
- Retrying or specially handling transient CI infrastructure failures (a flaky download, an unreachable board-manager index, a corrupted CircleCI cache) — these are generic CI risks already present for every other job in this pipeline, not specific to this issue.
