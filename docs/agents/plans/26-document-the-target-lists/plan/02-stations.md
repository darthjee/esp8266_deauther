# Document the stations

Write `stations.md` with the functionality template, covering only what is specific to this list.

Facts to cover:

- Each entry holds the MAC address, the channel it was seen on, packet count, last seen time, access point and selected flag (`struct Station` in `Stations.h`). Entries are not kept across restarts.
- The access point is stored as its scan result ID. `getAP()` turns it into a list position, or -1 when that access point was removed from the list.
- A repeated sighting only increases the packet count and updates the last seen time (`Stations::add()`).
- Sorted by packet count after a scan, highest first.
- At most 60 stations (`STATION_LIST_SIZE`).
- `select stations <text>` and `deselect stations <text>` match the SSID of the station's access point, ignoring case, and apply to every match.
- Last seen is shown as under a second, under a minute, a number of minutes, or over an hour (`getTimeStr()`).
- The display shows the saved name, or the vendor followed by the last three bytes of the MAC address.

Known mismatches:

- A full list drops the most recently seen station instead of the oldest (#40).
- The display's `AP` entry can open the wrong access point, or none (#43).

## Files to Change

- `docs/agents/functionalities/target-lists/stations.md` — new file
