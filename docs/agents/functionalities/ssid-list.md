# SSID list

Use the SSID list only against networks and devices you own or are authorized to test. Entries can carry access point SSIDs copied from a scan.

## What it does

The list holds up to 60 network names (SSIDs), each optionally marked as WPA2, used by the beacon and probe attacks (not documented yet). Entries can be typed in, copied from access points found by a scan, or generated at random on a timer ("random mode"). The list is saved to `/ssids.json` and can be reloaded, including from another file.

## How to use it

### Display

`SHOW` → `SSIDs` lists the entries. Pressing the A button on an entry opens its details (its name, its encryption, which can be toggled, and `REMOVE`); holding it removes the entry directly.

- `CLONE APs`: clones every selected access point into the list (see [Target lists](target-lists.md)), forced.
- `*RANDOM MODE`: toggles random mode. Turning it on from the display always uses a 10 second interval.
- `REMOVE ALL`: empties the list.

An access point's own detail menu also clones its SSID into this list, forced, with all 60 slots — see [Access points](target-lists/access-points.md).

### Serial command line

```text
add ssid "test network" -wpa2         # add one SSID
add ssid -ap 2 -cl 5 -f                # clone access point 2's SSID 5 times, forced
add ssid -s -f                         # clone every selected access point
replace ssid 0 -n "new name" -wpa2     # edit entry 0
remove ssid 0                          # remove entry 0
remove ssid                            # empty the list
enable random 10                       # random mode, 10 second interval
disable random                         # turn it off (also empties the list)
show ssids                             # print the list
save ssids                             # save to /ssids.json
load ssids                             # load from /ssids.json
```

See [serialcommands.md](../../../serialcommands.md) for the full reference.

### Web interface

The SSIDs page lists the entries in a table; a name cell can be edited in place and sent with its own `Save` button. The form above the table adds one SSID, or several clones of it, with its own WPA2 and force checkboxes; a second button clones every selected access point. Below, an interval field and button enable or disable random mode. `Remove All` empties the list, and `Reload` re-reads the list from the device — needed after cloning, since cloning does not update the table by itself.

## How it works

From `SSIDs.h` and `SSIDs.cpp`:

- The list holds at most 60 entries (`SSID_LIST_SIZE`). Adding to a full list is refused unless forced, in which case the oldest entry is removed to make room.
- A name longer than 32 bytes is cut to 32. Adding a single SSID keeps the given name as-is (up to that cut); adding several clones, or editing a name (`replace`), pads it to exactly 32 characters with spaces, no-break spaces and zero-width spaces, chosen at random, so clones of the same name don't look identical. Either way, the length before padding is kept in a third, separate field, which the display and web interface use to show only the original-looking name.
- Cloning the selected access points (`CLONE APs` / `add ssid -s`) splits the free room (or all 60 entries, when forced) evenly across the selected access points, then clones each one's SSID that many times.
- Random mode replaces all 60 entries with random 32-character names and random WPA2 flags, once per interval. Turning it off empties the list.
- The list is saved to `/ssids.json`, shaped `{"random":<bool>,"ssids":[["name",<wpa2>,<length>],...]}`. A change only marks the list dirty; it is actually written by the next `save`, or by [autosave](../../../settings.md#autosave) once its own interval passes. It can be loaded from, or saved to, a different file.

## Related files and settings

- `esp8266_deauther/SSIDs.{h,cpp}`: the list.
- `esp8266_deauther/DisplayUI.cpp`: the SSID list and SSID detail menus.
- `esp8266_deauther/CLI.cpp`: `add ssid`, `replace ssid`, `remove ssid`, `enable random`, `disable random`, `save`/`load`.
- `web_interface/ssids.html` and `web_interface/js/ssids.js`: the SSIDs page.
- `/ssids.json`: the saved list.
- [settings.md](../../../settings.md): `probesPerSSID` controls how many probe request frames are sent for each SSID in the list, and `autosave`/`autosaveTime` control whether and how often the list is saved automatically.

## Limitations

- At most 60 entries; adding more without forcing is refused instead of replacing anything.
- Only the pre-padding length survives a clone or an edit — the random characters added to fill 32 characters are invisible, but still occupy the stored name.

### Known mismatches

Found by reading the code, not tested on a device. Fixing them is tracked in [#46](https://github.com/darthjee/esp8266_deauther/issues/46) (firmware) and [#47](https://github.com/darthjee/esp8266_deauther/issues/47) (`serialcommands.md`):

- `add ssid -ap <id>` and `add ssid -s`/`CLONE APs` always mark the copied SSID as WPA2, regardless of the source access point's actual encryption ([#46](https://github.com/darthjee/esp8266_deauther/issues/46)).
- Random mode is not restored after a reload: the `random` flag is saved to `/ssids.json` but never read back ([#46](https://github.com/darthjee/esp8266_deauther/issues/46)).
- `enable random <interval>` treats a bare number as seconds correctly, but an `s` or `m`/`min` suffix multiplies the interval by 1000 or 60000 instead of converting it, so `enable random 10s` runs far slower than intended ([#46](https://github.com/darthjee/esp8266_deauther/issues/46)).
- [serialcommands.md](../../../serialcommands.md) documents the `-cl`/`clones` default as `0`; the code defaults to `1` ([#47](https://github.com/darthjee/esp8266_deauther/issues/47)).
- [serialcommands.md](../../../serialcommands.md) says `add ssid -s -f` "overwrites old SSIDs"; the code removes only the oldest entries to make room ([#47](https://github.com/darthjee/esp8266_deauther/issues/47)).
- `replace ssid` is not documented in [serialcommands.md](../../../serialcommands.md) at all ([#47](https://github.com/darthjee/esp8266_deauther/issues/47)).
