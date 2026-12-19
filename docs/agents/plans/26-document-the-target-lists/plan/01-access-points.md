# Document the access points

Write `access-points.md` with the functionality template, covering only what is specific to this list.

Facts to cover:

- The list stores only the WiFi scan result ID and the selected flag (`struct AP` in `Accesspoints.h`). SSID, channel, RSSI, encryption, BSSID and hidden state are read from the WiFi library's last scan through that ID, so the entries are not kept across restarts.
- A scan adds entries and sorts them by RSSI, strongest first (`Accesspoints::sort()`, called in `Scan.cpp`).
- Hidden networks show a placeholder instead of the SSID (`getSSID()`).
- `select aps <ssid>` and `deselect aps <ssid>` ignore case and apply to every match. `remove` takes an ID only.
- The display's detail menu shows encryption, RSSI, channel, MAC address and vendor, and offers select, clone and remove. Clone adds the SSID 60 times to the SSID list, replacing entries if it is full.
- The saved name shown for an access point comes from the names list, matched by MAC address.

Known mismatches for this file: none specific. The shared ones go in the hub.

## Files to Change

- `docs/agents/functionalities/target-lists/access-points.md` — new file
