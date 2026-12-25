# Firmware Plan: Test the firmware's command line interface

Main plan: [plan.md](plan.md)

## Overview
Test the real `CLI.cpp` on the host, with the real firmware modules it drives, and run the suite in Docker and on CI.

## Context
`CLI.cpp` is only compiled by the firmware build. `tests/firmware/` already tests `Attack`, `Scan` and `wifi` in `radio_tests`, whose stand-ins `cli_tests` reuses. See [the issue](../../issues/136-test-the-firmware-s-command-line-interface.md).

## Steps

- [01 — Add the cli_tests executable and its stand-ins](firmware/01-cli-test-harness.md)
- [02 — Test the command line](firmware/02-cli-tests.md)
- [03 — Run the firmware tests in Docker](firmware/03-docker.md)
- [04 — Document the tests](firmware/04-docs.md)

## CI Checks
- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- Docker: `docker compose -f tests/firmware/docker-compose.yml run --rm firmware_tests`

## Notes
- `CLI.cpp` is not changed, unless something cannot be tested otherwise, and then behavior is kept.
- `.circleci/config.yml` needs no change.
- A test that hits a known bug (#67, #151) is written for the correct behavior and skipped with the issue number. Do not assert the rejections of #84 and #98 as expected. #73 is not observable beyond its message.
- A new bug gets its own issue (`arcanum/_lib/spawn_issue.sh`), and its test is skipped with that number.
