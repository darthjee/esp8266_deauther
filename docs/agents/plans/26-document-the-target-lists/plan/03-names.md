# Document the saved names

Write `names.md` with the functionality template, covering only what is specific to this list.

Facts to cover:

- Each entry holds the MAC address, name, optional access point address (BSSID), channel and selected flag (`struct Device` in `Names.h`). A BSSID is what makes the entry a station (`isStation()`).
- Adding: `add name` from the serial command line (from an access point ID, a station ID or a MAC address) or the web interface. The display can only list, select and remove.
- Editing: `set name`, `replace name`, or the table on the web interface's scan page, which sends `replace name`.
- At most 25 names (`NAME_LIST_SIZE`) of up to 17 characters (`NAME_MAX_LENGTH`). A full list refuses new names unless `-f` is given, which removes the first entry: the lowest MAC address, not the oldest.
- Always sorted by MAC address. Nothing prevents saving the same MAC address twice; lookups return the first match.
- A channel outside 1 to 14 is saved as 1.
- Selecting by name is case sensitive and applies only to the first match.
- Stored in `/names.json`, loaded at startup. Written by `save`, `save names` and autosave; autosave and plain `save` write only if something changed. `load names <file>` and `save names <file>` use another file.
- The scan page shows only the first 16 characters of a name, so saving or selecting a 17-character name there shortens it (`drawNames()` and `save()` in `scan.js`).
- Entry fields, in order: MAC, vendor, name, BSSID, channel, selected. On load, the vendor is ignored and every entry starts deselected.

Known mismatches (#43 unless noted):

- `add name` with `-ap` or `-st` saves the device's current channel, not the target's.
- `replace name` with an invalid MAC address deletes the entry.
- `add name` with an invalid MAC address prints that it was added, but adds nothing.
- The scan page shows `device_<n>` for an added station until it is reloaded, but its MAC address is saved as the name. Adding a station without a listed access point fails on that page.
- `serialcommands.md` gives 16 characters as the limit (#44).

## Files to Change

- `docs/agents/functionalities/target-lists/names.md` — new file
