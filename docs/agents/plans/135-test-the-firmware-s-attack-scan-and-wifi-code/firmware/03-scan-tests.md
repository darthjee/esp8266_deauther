# Scan tests

- Every mode and transition: APs, stations (with no APs it starts an all scan), all, sniffer, off and an unknown mode; minimum sniff time; continuous restart; resuming the AP when the web interface is enabled.
- AP scan results, with and without channel hopping.
- `sniffer()`: short frames, deauth and disassociation counting, ignored management frames, broadcast, multicast and invalid addresses, station detection in both directions.
- Packet statistics (`getPackets`, `getMaxPacket`, `getScaleFactor`, `getPacketRate`, `getPercentage`), the 64-sample limit, periodic output and channel hopping.
- `save()`: JSON content, escaping, lists large enough to be written in chunks, nothing changed, another path, and write failures.
- Counting, selection, printing and `getMode()`.

## Files to Change
- `tests/firmware/scan_test.cpp` — new
- `tests/firmware/CMakeLists.txt` — add the test file
