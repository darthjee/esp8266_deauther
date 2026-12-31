# Fix the draw command's axis labels and buffer overflow

## Context

Two bugs in the serial `draw` command, found by reading the code while preparing #29. They have not been reproduced on a device.

- **Wrong axis labels with little traffic.** `draw` scales the bars to the highest packet count, but when that count is below the graph height (25 by default) it labels the axis with the height instead.
- **Buffer overflow with wide bars.** The bottom axis is built in `char s[6]`. A `width` of 6 or more writes past its end.

## What needs to be done

Firmware (serial only; no display, packet-monitor, radio or web-interface behaviour changes, and no board, pin, LED or flash-layout changes):

- Derive the axis labels from the same maximum packet count used to scale the bars. The top label is `getMaxPacket()`, the middle label is `getMaxPacket() / 2`, and the bottom label is `0`. Labeling against `height` only was rejected, because the bars already scale to `getMaxPacket()`.
- For a zero packet maximum, keep the graph scale and labels valid and avoid division by zero (use the existing graph height as the scale fallback, or a fixed `0`-to-`0` scale). Do not change the current rendering of the zero-packet case unnecessarily.
- Replace the width-dependent or fixed-format label handling with a bounded formatting approach whose destination size is explicit. `width` must not determine or overflow a label buffer. Avoid unbounded or repeated heap allocation.
- A `width` that is `0`, negative or greater than 6 must not corrupt memory or write past a label buffer. Either reject invalid values or clamp them to a safe positive range, and document the behaviour in tests.
- Keep the existing defaults (`height = 25`, `width = 2`) and the output format. The only intentional output change is the corrected axis labels for packet maxima below the selected height.

Tests:

- Add or extend the CLI tests to execute `draw` through the serial command path and assert the emitted labels and bars. Cover the defaults, a maximum below the height, a maximum above the height, a zero maximum, and widths in the normal range plus 6 and above.
- Use AddressSanitizer/UndefinedBehaviorSanitizer for a targeted overflow regression if practical.
- Run the firmware build and the CLI tests through the project scripts.

Docs:

- If `docs/agents/functionalities/packet-monitor.md` exists, remove from it the mismatches fixed here.

Out of scope: redesigning the graph format, changing channel capture behaviour, or changing the default `height` and `width` values.

## Acceptance criteria

- [ ] The axis labels match the scale used for the bars.
- [ ] No `width` value writes outside the buffer.
- [ ] Both problems are fixed, and the firmware compiles.
- [ ] `draw` with its default options and a highest count above 25 prints the same graph as before.
- [ ] If `docs/agents/functionalities/packet-monitor.md` exists, the mismatches fixed here are removed from it.
