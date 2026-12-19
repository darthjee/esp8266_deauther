# Write the hub and link it

Write `target-lists.md` with the hub template, last, so it can collect what the three lists share.

- Start with the authorized-use note from `scanning.md`, adding that saved names store MAC addresses on the device.
- Comparison table: where entries come from, size limit, sort order, kept across restarts.
- Selecting, deselecting and removing, one or all, from:
  - the display: each list is under `SHOW`; clicking an entry toggles it, holding it opens its details
  - the serial command line: `show`, `select`, `deselect` and `remove`, with a short example and a link to `serialcommands.md`
  - the web interface: the checkbox and `X` of each row on the scan page, and the buttons that select or deselect all
- IDs are list positions. They change when a list is sorted or an entry is removed, and starting an attack sorts access points and stations by channel.
- Vendor lookup (`searchVendor()` in `functions.h`): a binary search in `oui.h` by the first three bytes of the MAC address. Names have up to 8 characters and are empty when unknown.
- A table linking to the three option files.
- Known mismatches shared by the lists:
  - `remove <type> <text>` removes entry 0 (#43).
  - `select` or `deselect` with an unknown type applies to the access points (#43).
  - The order by signal strength or packet count is not restored after an attack (#43).
  - `serialcommands.md` gives `-b` as the short option for names; the code uses `-n` (#44).

In `functionalities.md`, turn `Target lists` into a link to `functionalities/target-lists.md`.

## Files to Change

- `docs/agents/functionalities/target-lists.md` — new file
- `docs/agents/functionalities.md` — link the `Target lists` row
