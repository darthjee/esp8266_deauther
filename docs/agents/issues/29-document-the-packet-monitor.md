# Issue: Document the packet monitor

## Description

Document the packet monitor: the display screen that shows live traffic on a channel, and the serial `draw` command that prints the same graph.

## Files

- `docs/agents/functionalities/packet-monitor.md`
- `docs/agents/functionalities.md`: turn this functionality's name into a link
- `docs/agents/functionalities/scanning.md`: correct one sentence and link to the new page (see [Correction to the scanning page](#correction-to-the-scanning-page))

## What to cover

### What it does

- The headline, such as `Ch 6 [2]   134pkts`: channel, deauthentication and disassociation frames in the last second, and packets in the last second.
- The graph: 64 bars, one per second, newest on the right. The tallest bar always fills the graph, so heights are relative and the screen has no axis.

### How to use it

- **Display:** open it from `PACKET MONITOR` in the main menu. UP and DOWN change the channel, wrapping between 14 and 1, and repeat while held. A or B stops the monitor and returns to the menu.
- **Serial command line:** start a capture with `scan wifi`, then print the graph with `draw`, or show it on the display with `screen mode packetmonitor`. Give one short example and link to `serialcommands.md` for the options. Mention that `scan wifi` hops channels and stops after 15 s by default, while the display's monitor stays on one channel with no time limit.
- **Web interface:** there is no packet monitor page.

### How it works

- `Scan::sniffer()` counts every captured frame, and `Scan::update()` adds the count to a 64-entry list once per second.
- `Scan::getScaleFactor()` scales the bars to the highest value in the list, and `DisplayUI::drawPacketMonitor()` draws them.
- Link to `scanning.md` for promiscuous mode and for how stations are collected, instead of repeating it.

### Limitations

- Only the screen needs a display. `scan wifi` and `draw` work without one.
- The bars are not cleared when the channel changes or the monitor is opened again, so for up to 64 s the graph can include traffic from another channel or an earlier scan.
- Bar heights cannot be compared between moments, because the scale follows the highest bar.
- The device's own access point is off while monitoring, so the web interface is unavailable. It comes back on leaving if the web interface is enabled.
- Attacks and queued serial commands wait while the monitor runs.
- The display timeout still applies. Capturing continues with the display off, and the first button press only turns it back on.
- Only 2.4 GHz channels 1 to 14 are covered.

Under **Known mismatches**, list the `draw` problems and link to their issue (see [Related issue](#related-issue)).

Main sources: `DisplayUI.{h,cpp}`, `Scan.{h,cpp}`, and the `draw`, `scan` and `screen` commands in `CLI.cpp`.

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface), **How it works**, **Related files and settings**, **Limitations**.

## Correction to the scanning page

`scanning.md` says the loading screen shows "a live packet-rate graph". `DisplayUI::drawLoadingScan()` only shows the packet rate as a number. Correct that sentence, and link its mention of the packet monitor to the new page.

## Related issue

The serial `draw` command has two problems, which are fixed in #50:

- When the highest packet count is below the graph height (25 by default), the axis is labelled with the height, although the bars are scaled to the highest count.
- A `width` of 6 or more writes past the end of a 6-byte buffer.

## Scope

- Only documentation files change. Bugs found while documenting go in separate issues.
- This page covers the graph, its counters and its controls. Scanning in general stays in `scanning.md`, the menu tree and display timeout belong to #31, and the command queue belongs to #32. Link to the last two only if their pages exist.
- Link to `serialcommands.md` and `settings.md` for the command and settings references instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.

## Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/packet-monitor.md`.
- `scanning.md` no longer says that the loading screen shows a graph.
- Every statement about behavior has been checked against the current code. Testing on a device is not required, and the page says that its known mismatches were found by reading the code.
- All relative links resolve.

## Dependencies

Depends on the sub-issue "Create the functionalities documentation hub" (#24, done), which created `functionalities.md` and the template. It does not depend on the other functionality sub-issues.
