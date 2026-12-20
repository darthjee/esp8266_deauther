# Packet monitor

Use the packet monitor only against networks and devices you own or are authorized to test. It reports a live packet rate, not any content, so it carries no device identifiers.

## What it does

A headline shows the current channel, the deauthentication and disassociation frames seen in the last second, and the total packets seen in the last second, for example `Ch 6 [2]   134pkts`. Below it, a graph of 64 bars, one per second and 2 pixels wide, shows the packet count history with the newest second on the right. The tallest bar always fills the graph, so bar heights are relative and the graph has no axis.

## How to use it

### Display

`PACKET MONITOR` in the main menu starts monitoring on the current channel, with no channel hopping and no time limit. UP moves one channel up and DOWN one channel down, wrapping between 14 and 1; both repeat while held. Pressing A or B stops the monitor and returns to the menu.

### Serial command line

```text
scan wifi -t 65s -ch 1       # capture on channel 1 for 65 s
draw                         # print the graph as text
screen mode packetmonitor    # show the graph on the display instead
```

Without `-t`/`-ch`, `scan wifi` hops channels and stops after 15 s by default — the display's monitor above instead stays on one channel with no time limit. See [serialcommands.md](../../../serialcommands.md) for the full `scan`, `draw` and `screen` reference.

### Web interface

There is no packet monitor page.

## How it works

- `Scan::sniffer()` counts every captured frame, before any filtering, in `packets`. It counts deauthentication and disassociation frames separately, in `tmpDeauths`.
- Once per second, `Scan::update()` appends `packets` to a 64-entry list, drops the oldest entry once the list grows past 64, copies `tmpDeauths` into `deauths`, and resets both counters.
- `Scan::getScaleFactor()` divides the graph height by the highest value in the list (`Scan::getMaxPacket()`). Both `DisplayUI::drawPacketMonitor()` and the `draw` command use it to scale their bars.
- Changing the channel, from either button, goes through `Scan::setChannel()`.
- See [scanning.md](scanning.md) for promiscuous mode and how stations are collected from the same captured frames.

## Related files and settings

- `esp8266_deauther/Scan.{h,cpp}` — the sniffer callback, the packet list and the scale factor.
- `esp8266_deauther/DisplayUI.{h,cpp}` — the `PACKET MONITOR` menu entry and `drawPacketMonitor()`.
- `esp8266_deauther/CLI.cpp` — the `scan`, `draw` and `screen` commands.
- [settings.md](../../../settings.md): `displayTimeout` turns the display off when idle, and `chTime` sets how long `scan wifi` stays on each channel when it hops — it has no effect on the display's monitor, which never hops on its own.

## Limitations

- Only the display screen needs a display; `scan wifi` and `draw` work without one.
- The list is never cleared on a channel change or when the monitor screen is reopened, so for up to 64 s after either the graph can still include traffic captured on another channel or during an earlier scan.
- Bar heights are relative to the highest bar in the list, so they cannot be compared between moments.
- The device's own access point is off while monitoring. `Scan::start()` turns it back on when the scan ends, if the web interface is enabled.
- Attacks and queued serial commands wait while a scan runs. Commands typed directly over serial still run, which is why `draw` works while a capture is in progress.
- The display can still time out while a capture continues in the background; the first button press only turns the display back on, it does not change the monitor.
- Only 2.4 GHz channels 1 to 14 are covered.

### Known mismatches

Found by reading the code, not tested on a device. Fixing them is tracked in [#50](https://github.com/darthjee/esp8266_deauther/issues/50):

- `draw` labels its axis with the graph height whenever the highest packet count in the list is below it, even though the bars themselves are always scaled to the highest count, not to the graph height.
- `draw` with a `width` of 6 or more writes one byte past the end of a 6-byte buffer used to format its axis labels.
