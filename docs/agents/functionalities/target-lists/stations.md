# Stations

The stations (client devices) found by a scan, each linked to the access point it talks to. Selecting, removing, IDs and the manufacturer lookup work as described in [Target lists](../target-lists.md).

## What it does

A stations scan or a full scan adds every device seen exchanging frames with a known access point. The list is ordered by packet count, highest first. Each entry shows its MAC address, channel, saved name (if any), manufacturer, packet count, access point and when it was last seen.

## How to use it

### Display

`SHOW` → `Stations` lists the stations, each with its selection mark and either its saved name or, when it has none, the manufacturer followed by the last three bytes of its MAC address. The last three entries select all, deselect all and remove all.

Holding the A button on a station opens its details:

- the name or manufacturer and address, which toggles the selection
- MAC address and manufacturer
- `AP`, the name of its access point. Clicking it opens that access point's details.
- packet count, channel and when it was last seen
- `SELECT` or `DESELECT`
- `REMOVE`

### Serial command line

```text
show stations                 # list the stations
select stations 4             # select by ID
select stations "My Network"  # select every station of the access point with this SSID
deselect stations -a          # deselect them all
remove stations 4             # remove one
```

`select` and `deselect` also accept text, but it is compared with the SSID of the station's access point (ignoring case), not with anything about the station, and it applies to every station of that access point. `remove` takes only an ID. See [serialcommands.md](../../../../serialcommands.md) for the full reference.

### Web interface

The scan page shows the table under `Stations`, with the access point's SSID and a last seen column. Each row has a checkbox and an `X` button, and an `add` button in the name column when no name is saved for its MAC address.

## How it works

Each entry (`struct Station` in `Stations.h`) holds the MAC address, the channel the station was first seen on, the packet count, the time it was last seen, the access point and the selected flag. A repeated sighting only increases the packet count and updates the last seen time (`Stations::add()`).

The access point is stored as its scan result ID. `Stations::getAP()` turns it into a position in the [access points](access-points.md) list, or -1 when that access point was removed from the list, in which case no access point is shown for the station.

Last seen is shown as `<1sec`, `<1min`, a number of minutes (`5min`) or `>1h` (`Stations::getTimeStr()`).

The list is not kept across restarts. [Scanning](../scanning.md) explains when it is cleared and how it is saved to `scan.json`.

## Related files and settings

- `esp8266_deauther/Stations.{h,cpp}`: the list.
- `esp8266_deauther/Scan.cpp`: fills and sorts the list.
- `esp8266_deauther/DisplayUI.cpp`: the station menus.
- `esp8266_deauther/CLI.cpp`: `show`, `select`, `deselect` and `remove`.
- `web_interface/js/scan.js`: the scan page.

## Limitations

- At most 60 stations are kept (`STATION_LIST_SIZE`).
- The list is sorted by packet count only when a stations scan or a full scan ends on its own. Stopping a scan by hand, or running one without a time limit, leaves the entries in the order they were found.

### Known mismatches

Found by reading the code, not tested on a device:

- When the list is full, the most recently seen station is removed instead of the oldest ([#40](https://github.com/darthjee/esp8266_deauther/issues/40)).
- The `AP` entry of the display's station menu can open the wrong access point, or none ([#43](https://github.com/darthjee/esp8266_deauther/issues/43)).
- Adding a station without a listed access point from the web interface fails ([#43](https://github.com/darthjee/esp8266_deauther/issues/43)). See [Names](names.md#known-mismatches).
