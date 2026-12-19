# Scanning

Use scanning only against networks and devices you own or are authorized to test. Results contain the MAC addresses of nearby devices.

## What it does

The firmware looks for nearby access points and the stations (client devices) connected to them. There are three scan types:

| Type | Finds | Needs known access points | Default station time |
|------|-------|---------------------------|----------------------|
| Access points | Access points | No | Not applicable |
| Stations | Stations of the known access points | Yes, otherwise it becomes a full scan | 30 s on the display, 15 s elsewhere |
| Both | Access points, then their stations | No | 15 s (not offered by the web page) |

A fourth mode, `wifi` (sniffer), scans for traffic without requiring an access point scan first. It is used by the packet monitor rather than by the scan screens above.

## How to use it

### Display

The `SCAN` menu offers `SCAN AP + ST`, `SCAN APs` and `SCAN Stations`. Selecting any of them switches to a loading screen that shows the scan's progress, the packets seen per second and (while sniffing) a live packet-rate graph. Pressing either the A or the B button stops the scan and returns to the menu.

### Serial command line

```text
scan                              # both access points and stations, 15 s
scan aps                          # access points only
scan stations -t 30s -ch 6        # stations only, 30 s, channel 6
scan -c 60s                       # restart the same scan every 60 s
stop scan                         # stop the current scan
```

The scan mode, when given, must come before `-c`/`-t`/`-ch`. A time value without a unit (`-t 15`) is read as milliseconds; append `s` (`-t 15s`) for seconds. See [serialcommands.md](../../../serialcommands.md) for the full `scan` and `stop` command reference.

### Web interface

The scan page has two buttons, `Scan APs` and `Scan Stations`, a channel selector (a specific channel or all of them) and a station scan time field. Clicking a button sends the equivalent serial command and waits before reloading the page; because a station scan stops the device's own access point, the browser needs to reconnect once the scan ends and the reload completes.

## How it works

`Scan::start()` begins a scan and `Scan::update()` (polled from the main loop) drives and ends it:

- An access point scan calls `WiFi.scanNetworks()`. Once results are ready, `Accesspoints::sort()` orders them by signal strength (RSSI).
- A stations (or `wifi`) scan enables promiscuous mode and `Scan::sniffer()` processes each captured frame: short frames, beacons, probe requests/responses, and broadcast, multicast or invalid addresses are ignored; deauthentication and disassociation frames are only counted. For every other frame, if either address belongs to a known access point, the other address is saved as one of its stations (`Stations::add()`), or that station's packet count is increased if already known.
- While sniffing, `Scan::update()` hops channels every `chTime` milliseconds (`Scan::nextChannel()` for a stations scan, moving to the next channel used by a known access point; one channel up otherwise), unless a specific channel was requested.
- When a scan with a continue mode stops, it restarts automatically after `continueTime`.
- `Scan::save()` writes `/scan.json`: at startup, when a scan stops, and on `save scan`.

Fields of `scan.json`, in order:

| `aps` entry | `stations` entry |
|-------------|------------------|
| SSID | MAC |
| saved name | channel |
| channel | saved name |
| RSSI | vendor |
| encryption | packet count |
| MAC | index of its access point in `aps` (-1 if none) |
| vendor | last seen |
| selected | selected |

## Related files and settings

- `esp8266_deauther/Scan.{h,cpp}` — scan modes, the sniffer callback and `scan.json` persistence.
- `esp8266_deauther/Accesspoints.{h,cpp}` and `esp8266_deauther/Stations.{h,cpp}` — the access point and station lists.
- `esp8266_deauther/DisplayUI.cpp` — the `SCAN` menu and the loading screen.
- `esp8266_deauther/CLI.cpp` — the `scan`, `stop`, `show`, `select`/`deselect` and `save`/`load` commands.
- `web_interface/scan.html` and `web_interface/js/scan.js` — the scan page.
- The `channel` and `chTime` settings, documented in [settings.md](../../../settings.md).

## Limitations

- A station scan with no known access points runs a full scan instead.
- An access point scan and a full scan clear both the access point and station lists when they start. A station scan keeps the existing lists.
- Sniffing stops the device's own access point, so the web interface is unavailable until the scan ends. Requests are not served during an access point scan either.
- Attacks and queued serial commands wait while a scan runs.
- Scan times between 0 and 1 s are raised to 1 s. A time of 0 means no time limit.
- Continuous scans (`-c`) are available only from the serial command line.
- Choosing a specific channel (`-ch`) also filters which access points an access point or full scan keeps.
- A station scan hops only across the channels used by its known access points.
- At most 60 stations are kept, and only 2.4 GHz channels 1 to 14 are covered.

### Known mismatches

Found by reading the code, not tested on a device. Fixing them is tracked separately (firmware in #40, documentation in #41):

- [settings.md](../../../settings.md) describes a `maxCh` setting, but the firmware does not implement it: channel hopping always goes up to channel 14.
- [settings.md](../../../settings.md) gives 384 ms as the default `chTime`; the code's default is 200 ms.
- [serialcommands.md](../../../serialcommands.md) says `-t` and `-c` are in seconds, but a number without a unit is read as milliseconds (`15s` is 15 seconds, `15` is 15 milliseconds).
- The command index in [serialcommands.md](../../../serialcommands.md) leaves out the `wifi` scan mode.
- With exactly one known access point, a station scan does not hop channels: it stays on the starting channel even if that access point uses another one.
- When the station list is full, `Stations::removeOldest()` removes the most recently seen station, not the oldest one.
- `Scan::getPercentage()` divides by zero when sniffing without a time limit, which the display's scan screen can trigger.
