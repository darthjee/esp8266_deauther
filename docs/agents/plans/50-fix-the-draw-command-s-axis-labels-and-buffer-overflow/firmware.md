# Firmware Plan: Fix the draw command's axis labels and buffer overflow

Main plan: [plan.md](plan.md)

## Overview

Fix the serial `draw` command so its vertical axis labels follow the scale of the bars, and no `width` value can write past a buffer. The change stays inside the `draw` branch of `esp8266_deauther/CLI.cpp`, plus its host tests.

## Context

The `draw` branch is in `CLI::runCommand` (`esp8266_deauther/CLI.cpp`, `// ===== DRAW ===== //`).

- The bars use `scan.getScaleFactor(height)`, which is `height / scan.getMaxPacket()`. The top and middle labels use `height` and `height / 2` whenever the maximum is not above `height`.
- With a zero maximum the scale is `height / 0` (infinity), and `0 * inf` is NaN, so no bar is drawn. It works by accident.
- The bottom axis builds each cell in `char s[6]`. A `width` of 6 or more overflows it, both in the space-filling loop and in the `sprintf` of the three numbered cells (`%-<width>d`).

`Scan` is shared with the display's packet monitor and must not change.

## Implementation Steps

### Step 1 — Fix the `draw` branch

- **Width:** clamp to `1..10` right after parsing (a named local constant for the maximum). `0`, negative and non-numeric values (`toInt()` returns 0) become 1; larger values become 10. Clamping was chosen over rejecting because the command still prints a graph and needs no new message string. The upper bound also limits a line to about 650 characters, so a huge value cannot stall the loop.
- **Maximum:** read `scan.getMaxPacket()` once into `maxPacket`.
- **Scale:** `double scale = maxPacket > 0 ? (double)height / maxPacket : 0;`, which avoids the division by zero and renders the same empty graph. Do not call `scan.getScaleFactor(height)`: it takes a `uint8_t`, so a `height` above 255 would be truncated and the bars would not match the labels.
- **Labels:** `uint32_t top = maxPacket > 0 ? maxPacket : (uint32_t)height;`. The top row prints `top`, the middle row `top / 2`, the bottom row `0`. A zero maximum keeps the current `25` / `12` / `0`. Keep the order of the `if` branches.
- **Label buffer:** format with `snprintf(s, sizeof(s), ...)` and the existing `CLI_DRAW_OUTPUT`. `s` can shrink from 200 bytes to about 12.
- **Bottom axis:** drop `char s[6]` and the `helper` format `String`. For each of the 64 cells, format the number, if the cell has one (`63`, `32`, `0`), with `snprintf` into a fixed buffer (`char number[4]` or larger, size passed as `sizeof`), print it, then print spaces until `width` characters have been emitted (`for (k = strlen(number); k < width; k++)`). Unnumbered cells use an empty string. This reproduces `%-<width>d` exactly, including `width` 1, where `63` and `32` take 2 characters as they do today.

### Step 2 — Cover `draw` with CLI tests

Extend the `// ===== draw ===== //` section of `tests/firmware/cli_system_test.cpp`, running every case through `run("draw ...")`.

- Add a fixture helper that records given per-second counts: `scan.start(SCAN_MODE_SNIFFER, ...)`, then for each count call `scan.sniffer(frame, sizeof(frame))` that many times, advance `currentTime` by 1001 and call `scan.update()`, as `DrawsThePacketsWithTheGivenSize` does now.
- Add a helper that builds the whole expected graph (top border, rows, bottom border, bottom axis) so the tests compare labels, bars and alignment exactly. Check the line ending `prntln` emits.

Cases:

| Case | Commands / data | Expected |
|---|---|---|
| Defaults, maximum above the height | `draw`, counts such as 25 and 50 | 26 rows, 2 characters per bar, labels `50` / `25` / `0`, same graph as before |
| Maximum below the height | `draw`, maximum 10 | labels `10` / `5` / `0` at rows 25, 12 and 0; tallest bar fills the graph |
| Zero maximum | `draw` | labels `25` / `12` / `0`, no bars (extend `DrawsAnEmptyGraph`) |
| Normal widths | width 1, 2 and 5 | bars, borders and bottom axis match the width |
| Wide bars | width 6 and 10 | same, no truncation |
| Clamped high | width 11 and 1000 | same output as width 10 |
| Clamped low | width 0, -1 and `abc` | same output as width 1 |
| Height above 255 | `draw -height 300` (or the command's real option syntax) | bars reach the rows that match the labels |

Then run the sanitizer build for the overflow regression (see CI Checks). Running the new width 6 test against the unfixed code first should show a `stack-buffer-overflow` report.

## Files to Change

- `esp8266_deauther/CLI.cpp` — the `draw` branch: width clamp, label and scale source, bounded formatting.
- `tests/firmware/cli_system_test.cpp` — helpers and the `draw` cases.

## CI Checks

- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)
- `esp8266_deauther/`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
- Sanitizers, local only (CI runs without them), from the repository root and in a separate build directory:

  ```bash
  cmake -S tests/firmware -B <build-dir> -DFIRMWARE_TESTS_SANITIZE=ON
  cmake --build <build-dir> --target cli_tests --parallel
  ASAN_OPTIONS=detect_leaks=0 <build-dir>/cli_tests --gtest_filter='CliSystemTest.*'
  ```

## Notes

- Documentation (outside the firmware agent's scope):
  - `docs/agents/functionalities/packet-monitor.md`: remove the whole "Known mismatches" subsection, as both of its items are fixed here.
  - `serialcommands.md`, `## DRAW`: state that `width` is limited to 1 to 10.
- `Scan::getScaleFactor` itself is left unchanged, as `Scan` is shared with the display.
- `CLI_DRAW_OUTPUT` (`%+4u`) is left as is to keep the output format.
- No board, pin, display, radio or flash-layout change. No new constant data, and stack use goes down.
