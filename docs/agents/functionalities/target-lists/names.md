# Names

Devices saved by the user, kept across restarts. Selecting, removing, IDs and the manufacturer lookup work as described in [Target lists](../target-lists.md).

## What it does

A saved name gives a device a label and keeps it as a target even when no scan has found it. Each entry holds:

- the MAC address of the device
- the name
- optionally the MAC address of its access point (BSSID). This is what makes the entry a station: an entry with a BSSID is a station of that access point, one without is an access point (or any other device).
- the WiFi channel of the device
- the selected flag

The manufacturer is not stored: it is looked up from the MAC address when needed. The saved name is also shown in the [access points](access-points.md) and [stations](stations.md) lists, and in `scan.json`, for every entry with the same MAC address.

## How to use it

### Display

`SHOW` → `Names` lists the saved names, each with its selection mark. The last three entries select all, deselect all and remove all. Holding the A button on a name opens its details: the name (which toggles the selection), MAC address, manufacturer, BSSID, channel, `SELECT` or `DESELECT`, and `REMOVE`. The display cannot add or edit names.

### Serial command line

```text
add name Laptop -m 00:11:22:33:44:55 -ch 6    # save a device by MAC address
add name Router -ap 2                         # save access point 2 of the list
add name Phone -st 4 -s                       # save station 4, with its access point, and select it
add name Tablet -m 00:11:22:33:44:56 -f       # on a full list, remove the first entry to make room
set name 0 Desktop                            # change a name
replace name 0 -n Desktop -ch 11              # change several fields
select names Laptop                           # select by name
remove names 0                                # remove one
save names                                    # write /names.json now
```

- `add name` takes the MAC address from `-m`, from an access point (`-ap`) or from a station (`-st`, which also saves its access point as the BSSID). A BSSID can also be given with `-b`. `-s` selects the new entry, and `-f` makes room on a full list.
- `set name <id> <newname>` changes only the name. `replace name <id>` replaces the fields that are given with `-n` (name), `-m`, `-ch`, `-b` and `-s`, and keeps the others. Quote names with spaces.
- `select names <text>` compares the text with the names, case sensitive, and selects only the first match. Text made only of digits is read as an ID.
- A channel outside 1 to 14 is saved as 1.
- `save`, `save all`, `load` and `load all` also handle the SSID list and the settings. `save names <file>` and `load names <file>` use another file.

See [serialcommands.md](../../../../serialcommands.md) for the full reference.

### Web interface

The scan page shows the table under `Saved Devices`. The MAC address, name, access point address and channel of each row can be edited in place and are sent as a `replace name` command when its `save` button, or its checkbox, is clicked and a field was changed. `new` adds a placeholder entry (`device_<n>`, MAC address `00:00:00:00:00:00`) to edit. The `add` button of an access point row saves it under its SSID, and the one of a station row saves it under its MAC address, with its access point as the BSSID. The page cannot add more than 25 names.

## How it works

`Names` keeps the entries in a list sorted by MAC address, lowest first (`Names::sort()`), so an entry's ID changes when others are added or removed. Nothing prevents saving the same MAC address twice; lookups by MAC address return the first match.

The entries are stored in `/names.json`, one array per entry, with the fields in this order:

| MAC | vendor | name | BSSID | channel | selected |
|-----|--------|------|-------|---------|----------|

The file is loaded at startup (`names.load()`) and by `load`. Loading replaces the whole list, ignores the vendor field and starts every entry deselected, so the selection is written to the file but never restored. Entries beyond the 25th are ignored.

The file is written by `save names`, and by `save` and the autosave only when the list changed since the last write. The autosave runs when the `autosave` setting is enabled, see [settings.md](../../../../settings.md). The scan page asks for a `save names` before it reads the file, so it always shows the current list.

## Related files and settings

- `esp8266_deauther/Names.{h,cpp}`: the list and its file.
- `esp8266_deauther/CLI.cpp`: `add name`, `set name`, `replace name`, `select`, `remove`, `save` and `load`.
- `esp8266_deauther/DisplayUI.cpp`: the name menus.
- `web_interface/js/scan.js`: the `Saved Devices` table.
- The `autosave` and `autosaveTime` settings, documented in [settings.md](../../../../settings.md).

## Limitations

- At most 25 names (`NAME_LIST_SIZE`) of up to 17 characters (`NAME_MAX_LENGTH`); longer names are cut. A full list refuses a new name unless `-f` is given. `-f` removes the first entry, which is the one with the lowest MAC address, not the oldest.
- Selecting by name is case sensitive and selects only the first match, while access points and stations match every entry.
- The scan page shows only the first 16 characters of a name, so saving or selecting a 17-character name there shortens it.
- The display cannot add or edit names.

### Known mismatches

Found by reading the code, not tested on a device:

- `add name` with `-ap` or `-st` saves the current channel of the device, not the channel of the access point or station ([#43](https://github.com/darthjee/esp8266_deauther/issues/43)).
- `replace name` with an invalid MAC address removes the entry and still prints that it was replaced ([#43](https://github.com/darthjee/esp8266_deauther/issues/43)).
- `add name` with an invalid MAC address prints that the name was added, but adds nothing ([#43](https://github.com/darthjee/esp8266_deauther/issues/43)).
- On the scan page, a station added with `add` is shown as `device_<n>` until the page is reloaded, but its MAC address is what was saved as the name. Adding a station without a listed access point fails and the page is not updated ([#43](https://github.com/darthjee/esp8266_deauther/issues/43)).
- [serialcommands.md](../../../../serialcommands.md) gives 16 characters as the limit of a name, and does not say that `-f` removes the first entry ([#44](https://github.com/darthjee/esp8266_deauther/issues/44)).
