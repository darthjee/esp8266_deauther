# Access points

The access points found by a scan. Selecting, removing, IDs and the manufacturer lookup work as described in [Target lists](../target-lists.md).

## What it does

After an access point scan or a full scan, the list holds the networks that were found, ordered by signal strength (RSSI), strongest first. Each entry shows its SSID, its saved name (if any), channel, signal strength, encryption, MAC address and manufacturer.

## How to use it

### Display

`SHOW` → `Accesspoints` lists the networks, each with its selection mark. The last three entries select all, deselect all and remove all.

Holding the A button on a network opens its details:

- the SSID, which toggles the selection
- encryption, signal strength, channel, MAC address and manufacturer
- `SELECT` or `DESELECT`
- `CLONE`, which adds the SSID to the SSID list 60 times. The SSID list is not documented yet.
- `REMOVE`

### Serial command line

```text
show aps                  # list the access points
select aps 2              # select by ID
select aps "My Network"   # select every access point with this SSID
deselect aps -a           # deselect them all
remove aps 2              # remove one
```

`select` and `deselect` also accept the SSID: the match ignores case and applies to every access point with that name. `remove` takes only an ID. Text made only of digits is read as an ID. See [serialcommands.md](../../../../serialcommands.md) for the full reference.

### Web interface

The scan page shows the table under `Access Points`, with the signal strength as a colored bar and a lock for encrypted networks. Each row has a checkbox and an `X` button, and an `add` button in the name column when no name is saved for its MAC address.

## How it works

The list (`Accesspoints`) stores only the scan result ID and the selected flag of each entry (`struct AP`). The SSID, channel, signal strength, encryption, MAC address (BSSID) and hidden flag are read from the WiFi library's last scan through that ID, so the entries are not kept across restarts and are not valid after a new scan replaces the results. The saved name is looked up in the [names](names.md) list by MAC address.

Hidden networks are listed as `*HIDDEN*`, and that placeholder is also the text matched by `select aps <ssid>`.

## Related files and settings

- `esp8266_deauther/Accesspoints.{h,cpp}`: the list.
- `esp8266_deauther/Scan.cpp`: fills and sorts the list.
- `esp8266_deauther/DisplayUI.cpp`: the access point menus.
- `esp8266_deauther/CLI.cpp`: `show`, `select`, `deselect` and `remove`.
- `web_interface/js/scan.js`: the scan page.

## Limitations

- The list is empty after a restart. [Scanning](../scanning.md) explains when it is cleared.
- At most 256 networks are taken from one scan.
- The list is not sorted again after an attack: see the known mismatches in [Target lists](../target-lists.md#known-mismatches).
