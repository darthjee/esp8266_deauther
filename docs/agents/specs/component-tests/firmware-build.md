# Firmware build

Part of the [component tests spec](specs.md).

## Goal

Compile the firmware and the reset sketch on every pull request, so a change that does not compile fails the pipeline. Today the `firmware_build` job is a placeholder that always passes.

## Decisions

- Build with `arduino-cli`, called directly. `utils/arduino-cli-compile.py` ignores the compiler's exit status and prints `OK` for every board, so CI cannot rely on it.
- Pin the versions of `arduino-cli` and of the `deauther:esp8266` package, so a new release cannot break the build.
- Cache the installed package.
- Compile six boards instead of all 37. Together they cover every LED and display type used by a supported board, and most boards differ only in pin numbers.

## Layout and tools

- `arduino-cli`, with the `deauther:esp8266` package from the board manager URL in `arduino-cli.yaml`.
- The board is chosen with a build flag, as `utils/arduino-cli-compile.py` does: the board name is passed as a `-D` define to the generic `deauther:esp8266:generic` target, and `A_config.h` selects the pins, display and LEDs from it.
- Local script: `.claude/scripts/check_firmware.sh` exists, but compiles only the sketch, with the default board.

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

The build replaces the `firmware_build` placeholder. It fails when any of the six boards or the reset sketch does not compile. It follows the shared [CI rules](specs.md#ci-rules).

## Open points

To be settled by #56:

- Whether the firmware and `Reset_Sketch/` compile in a clean Linux container. This has not been tried yet.
- The versions of `arduino-cli` and of the `deauther:esp8266` package to pin, the Docker image, and what to cache.
- Whether the six boards are the right set, and how long the job takes.
- Whether to fix `utils/arduino-cli-compile.py`, which ignores compile errors, or leave it. CI must not rely on it either way.
