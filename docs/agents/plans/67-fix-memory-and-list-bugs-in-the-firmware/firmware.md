# Firmware Plan: Fix memory and list bugs in the firmware

Main plan: [plan.md](plan.md)

## Overview

All the work belongs to the firmware: three source files, their tests in `tests/firmware/` and `docs/agents/testing.md`. No web interface, utility or font changes are needed.

## Context

- `str()` and `keyword()` (`functions.h`) declare `char keyword[strlen_P(ptr)]`, one byte short. `eqls()` already uses `strlen_P(...) + 1`. No other `strlen_P`/`strcpy_P` buffer exists in the sketch outside the vendored code.
- `searchVendor()` computes `realPos` from `data_macs` before testing `pos >= 0`.
- `SimpleList.h`:
  - `remove(0)` of the only item leaves `listEnd` dangling. `DisplayUI::clearMenu()` empties menus this way, so it happens on every menu change.
  - `add(0, obj)` does not link the new node to the old first one.
  - `add(index, obj)` at 0, `insert()` and the node-relinking branch of `swap()` leave the `getNode()` cache stale.
  - `search()` and `searchNext()` dereference `NULL` when nothing matches. `searchNext()` also reads `lastNodeGot` without checking `isCached`.
  - `moveToEnd()` on one item sets `listBegin` to `NULL` and links the node to itself before clearing `next`.
- `Stations::remove(String)` removes while iterating forward.
- Tests for this issue already exist, marked `GTEST_SKIP() << "Known bug #67";`, in `simple_list_test.cpp`, `functions_test.cpp`, `stations_test.cpp`, `wifi_test.cpp`, `display_screen_test.cpp` and `display_menu_test.cpp`.

## Steps

1. [String buffers and vendor lookup](firmware/01-string-buffers-and-vendor-lookup.md)
2. [SimpleList fixes](firmware/02-simple-list-fixes.md)
3. [Remove stations by SSID](firmware/03-remove-stations-by-ssid.md)
4. [Sanitizer verification and documentation](firmware/04-sanitizer-verification-and-documentation.md)

Each of steps 1 to 3 is one commit, with its tests enabled and its rows removed from the "Pending tests" table of `docs/agents/testing.md`. Keep the order: the display menu clone test enabled in step 2 also needs step 1.

## CI Checks

- `esp8266_deauther/`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
- `esp8266_deauther/`, `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

`firmware_build` needs `arduino-cli` 1.6.1 and the `deauther:esp8266` 2.7.5 package. For a quick single-board compile: `arduino-cli compile --config-file arduino-cli.yaml --fqbn deauther:esp8266:generic esp8266_deauther`. The tests can also run in Docker, as in CI (on Linux): `docker compose -f tests/firmware/docker-compose.yml run --rm firmware_tests`.

## Notes

- `SimpleList.h` is used by every list in the firmware, including the display menus. Keep the changes small and do not reformat upstream code.
- On the board the listed types are small enough for `swap()` to copy them, so the relinking branch is mostly exercised on the 64-bit host.
- `swap()` with an index past the end still dereferences `NULL`. Nothing calls it that way and the issue does not list it, so it is left alone.
- `NamesEditTest.ReplaceOverwritesEveryField` is documented as failing on macOS. Its cause was not investigated. Check it again after step 1: if it passes, remove that sentence from `docs/agents/testing.md`; if not, leave it, and confirm the test on Linux (Docker or CI).
- Nothing here has been reproduced on a device. The PR should say that it was not tried on hardware, unless it was.
