# Firmware build

Part of the [component tests spec](specs.md).

## Goal

Compile the firmware and the reset sketch on every pull request, so a change that does not compile fails the pipeline. Today the `firmware_build` job is a placeholder that always passes.

## Decisions

- Build with `arduino-cli`, called directly. `utils/arduino-cli-compile.py` ignores the compiler's exit status and prints `OK` for every board, so CI cannot rely on it. CI does not use it; the first implementation issue (issue 1 in the hub's [order of work](specs.md#order-of-work)) makes it stop with a non-zero status when a board fails to compile, because it makes the release binaries and a hidden failure there matters.
- Pin `arduino-cli` to **1.6.1**, verified against the SHA-256 of its archive (`dfc19ec8da960ac5ab8b527a8964ce1ba9252b29bf025971c496efc3294f24c4` for the Linux 64-bit build), so a new release cannot break the build.
- Pin the `deauther:esp8266` package to **2.7.5**, the newest version in the Spacehuhn index. `arduino-cli` checks the package against the index itself.
- Image: `cimg/base:2026.11`, already used by the placeholder jobs. No extra system package is needed.
- Cache `~/.arduino15/packages` (about 210 MB compressed). The cache key holds both pinned versions. Restoring only this folder is enough to compile.
- Compile six boards instead of all 37. Together they cover every LED and display type used by a supported board, and most boards differ only in pin numbers.

## Layout and tools

- `arduino-cli`, with the `deauther:esp8266` package from the board manager URL in `arduino-cli.yaml`.
- The board is chosen with a build flag, as `utils/arduino-cli-compile.py` does: the board name is passed as a `-D` define to the generic `deauther:esp8266:generic` target, and `A_config.h` selects the pins, display and LEDs from it. Compile a board and the reset sketch with:

  ```bash
  arduino-cli compile --config-file arduino-cli.yaml --fqbn deauther:esp8266:generic \
    --build-property "build.extra_flags=-DESP8266 -D<BOARD>" esp8266_deauther
  arduino-cli compile --config-file arduino-cli.yaml --fqbn deauther:esp8266:generic Reset_Sketch
  ```

- Local script: `.claude/scripts/check_firmware.sh` compiles the same targets as CI by default, and accepts board names to compile fewer. CI calls this script. (Today it exists but compiles only the sketch, with the default board; the implementation issue extends it.)

## What is tested

`Reset_Sketch/`, and `esp8266_deauther/` for these boards:

| Board | Covers |
| --- | --- |
| `NODEMCU` | Digital LED, no display |
| `DSTIKE_DEAUTHER_OLED` | Digital LED, SSD1306 display |
| `DISPLAY_EXAMPLE_SPI` | NeoPixel, SH1106 display over SPI |
| `DSTIKE_DEAUTHER_WATCH_V2` | NeoPixel, SH1106 display over I2C, real-time clock |
| `MALTRONICS` | DotStar LED |
| `LYASI_7W_E27_LAMP` | MY92 LED |

The build only proves that the code compiles. Behavior is covered by [firmware-unit-tests.md](firmware-unit-tests.md), for the code that can run without a board.

## CI job

The build replaces the `firmware_build` placeholder. It is one job that compiles the six boards one after the other, then the reset sketch, calling `.claude/scripts/check_firmware.sh`. It prints each build's flash and RAM sizes but enforces no limit. It fails when any of the six boards or the reset sketch does not compile. It follows the shared [CI rules](specs.md#ci-rules).

## Measured results

Measured in a throwaway copy, in `cimg/base:2026.11` (amd64), with 2 CPUs under amd64 emulation:

- The six boards and `Reset_Sketch/` all compile, with no extra system package installed.
- A broken source file makes `arduino-cli` exit with status 1, so a change that does not compile fails the job.
- Compiling took 44 to 113 seconds per board, about 7 minutes in total.
- The package cache (`~/.arduino15/packages`) is about 210 MB compressed.
- Flash and RAM: every board uses 86% of the program space and 39% of the RAM today.

Still to be measured by the implementation issue: the time on CircleCI (the figures above are from emulation). Keep the single job; split it only if it takes more than 10 minutes.
