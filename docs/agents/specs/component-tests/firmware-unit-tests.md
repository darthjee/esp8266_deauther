# Firmware unit tests

Part of the [component tests spec](specs.md).

## Goal

Test the firmware logic that does not need the radio or the display, on the CI machine and without a board. The firmware has no unit tests today.

## Decisions

- Use GoogleTest with CMake, compiled and run on the CI machine, as in the maintainer's `pipboy` project. No board is needed.
- Put the tests and the stand-ins for the Arduino types in `tests/firmware/`, outside the sketch folder, so `arduino-cli` never compiles them.
- Test the firmware sources as they are. A small extraction is acceptable when something cannot be tested otherwise, if behavior does not change.
- Test the code in the order given in [What is tested](#what-is-tested).
- `Clock`'s random mode uses `rand()`: check the number of lit dots, not the exact text.

## Layout and tools

- `tests/firmware/`: the GoogleTest tests, the CMake files, and the stand-ins for `String`, `Serial` and `LittleFS`.
- The folder belongs to the `firmware` agent.

## What is tested

In this order:

1. `SimpleList` and `Clock`.
2. The text and MAC address helpers in `functions.h`.
3. `Names`, `SSIDs` and `Stations`.

`Attack`, `Scan`, `wifi`, `DisplayUI`, `CLI` and `led` get no unit tests for now. They are only compiled, as described in [firmware-build.md](firmware-build.md).

Cases that run into a known bug follow the [known bugs](specs.md#known-bugs) policy.

## CI job

A job in the `test` workflow builds and runs the tests. It fails when the tests do not compile or when one fails. It follows the shared [CI rules](specs.md#ci-rules).

## Open points

To be settled by #56:

- How to provide `String`, `Serial`, `LittleFS`, `PROGMEM` and the WiFi headers: hand-written stand-ins or an existing library.
- How to include `functions.h`, which defines functions and variables in a header, without duplicate definitions.
- The cases to cover for `SimpleList`, `Clock`, the `functions.h` helpers, `Names`, `SSIDs` and `Stations`.
- The CMake layout in `tests/firmware/`, and how GoogleTest is installed.
- Which cases run into the known bugs in #40, #43 and #46, and how they are left pending.
