# Write the packet monitor page

Create the page with the template sections below. Open with the authorized-use sentence that `scanning.md` starts with. Keep it about as long as the sibling pages, and recheck each fact against the code before writing it.

**What it does**

- The headline, for example `Ch 6 [2]   134pkts`: channel, deauthentication and disassociation frames in the last second, packets in the last second (`DisplayUI::drawPacketMonitor()`).
- The graph: 64 bars (`SCAN_PACKET_LIST_SIZE`), one per second, each 2 pixels wide, newest on the right. The tallest bar fills the graph, and there is no axis.

**How to use it**

- Display: `PACKET MONITOR` in the main menu starts on the current channel, without hopping and without a time limit. UP is one channel up and DOWN one channel down, wrapping between 14 and 1, and both repeat while held. A or B stops the scan and returns to the menu.
- Serial: an example with `scan wifi -t 65s -ch 1`, `draw` and `screen mode packetmonitor`. Without options, `scan wifi` hops channels and stops after 15 s. Link to `serialcommands.md` for the options.
- Web interface: there is no packet monitor page.

**How it works**

- `Scan::sniffer()` counts every captured frame before any filtering, and counts deauthentication and disassociation frames separately.
- Once per second, `Scan::update()` appends the count to the list, drops the oldest entry past 64 and resets the counters.
- `Scan::getScaleFactor()` divides the graph height by the highest value in the list (`Scan::getMaxPacket()`). Both `drawPacketMonitor()` and `draw` use it.
- Changing the channel goes through `Scan::setChannel()`.
- Link to `scanning.md` for promiscuous mode and station collection.

**Related files and settings**

- `Scan.{h,cpp}`, `DisplayUI.{h,cpp}` and the `draw`, `scan` and `screen` commands in `CLI.cpp`.
- The `displayTimeout` and `chTime` settings, linked to `settings.md`. `chTime` matters only when `scan wifi` hops channels.

**Limitations**

- Only the screen needs a display. `scan wifi` and `draw` work without one.
- The list is never cleared, so for up to 64 s after a channel change or a new scan the graph can include older traffic.
- Bar heights are relative to the highest bar, so they cannot be compared between moments.
- The device's own access point is off while monitoring. `Scan::start()` resumes it on leaving if the web interface is enabled.
- Attacks and queued serial commands wait. Commands typed over serial still run, which is why `draw` works during a scan.
- The display can time out while capturing continues. The first button press only turns it back on.
- Only 2.4 GHz channels 1 to 14 are covered.

**Known mismatches** (subsection of Limitations, same introduction as `ssid-list.md`, linking #50)

- `draw` labels the axis with the graph height when the highest count is lower than it, although the bars are scaled to the highest count.
- A `draw` width of 6 or more writes past the end of a 6-byte buffer.

## Files to Change

- `docs/agents/functionalities/packet-monitor.md` — new page
