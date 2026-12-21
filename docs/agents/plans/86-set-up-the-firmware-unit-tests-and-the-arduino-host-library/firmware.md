# Firmware Plan: Set up the firmware unit tests and the Arduino host library

Main plan: [plan.md](plan.md)

## Shared contracts

You produce the CMake project in `tests/firmware/`. `architect` relies on:

- the CMake options `FIRMWARE_TESTS_COVERAGE` and `FIRMWARE_TESTS_SANITIZE`, both `OFF` by default;
- the downloads being in `tests/firmware/build/_deps/` when the build folder is `tests/firmware/build/`;
- `ctest --test-dir tests/firmware/build --output-on-failure --no-tests=error` running every test.

Do not edit `.claude/`, `.circleci/`, `.gitignore` or `docs/agents/`: they belong to `architect`.

Spec: [Component tests](docs/agents/specs/component-tests/specs.md)
Spec revision: `sha256:f5852fc2c37243931076db574798ef7387a773ecf9775f9482eb7ecf908e7ada`
The spec wins on technical detail; the issue on scope.

## Steps

- [01 — Set up the CMake project and the host library](firmware/01-set-up-cmake-and-host-library.md)
- [02 — Test SimpleList](firmware/02-test-simple-list.md)
- [03 — Test Clock](firmware/03-test-clock.md)

## CI Checks

- `tests/firmware/`: the three commands in [plan.md](plan.md#shared-contracts), or `.claude/scripts/check_firmware_tests.sh` once `architect` has added it (CI job: `firmware_tests`)

## Notes

- The first configure downloads the 166 MB package. It took 68 seconds in the prototype; later ones take about 3.
- Do not commit anything from the package, and do not change `esp8266_deauther/`.
- If a test finds a bug that is not in the issue's list, do not fix it or record the wrong behavior. Report it to `architect`, who opens or extends an issue; then skip the test with that number.
- The issue says that random mode at 00:00:00 draws a new arrangement on every call (#63). The text is recomputed, but every digit is 0 then, so it is always `0 000/00 000`. Test that the cached text is used, as step 03 says, not that two texts are equal: that test would pass with the bug.
