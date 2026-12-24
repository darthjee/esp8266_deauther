# Update the firmware-side docs for these fixes

`serialcommands.md` and the `target-lists` functionality docs already describe several of these bugs as known mismatches, tagged with this issue's number, and need updating once the fixes above land.

1. `serialcommands.md` (`## ADD-NAME`, the `**channel** [-ch]` line) says the default is "the current channel". Update it to describe the new precedence: `-ch` if given, otherwise the access point's/station's own channel when `-ap`/`-st` was used, otherwise the current channel.
2. `docs/agents/functionalities/target-lists.md`, "Known mismatches": remove the three bullets tagged `#43` (the `remove <type> <text>` entry-0 bug, the `select`/`deselect` unknown-type bug, and the attack-stop sort-order bug). Leave the two bullets tagged `#44` untouched — they belong to a different issue.
3. `docs/agents/functionalities/target-lists/names.md`, "Known mismatches": remove the four bullets tagged `#43` (the `-ap`/`-st` channel bug, the `replace name` invalid-MAC bug, the `add name` invalid-MAC bug, and the scan-page name/`-1` bug). Leave the `#44` bullet untouched.
4. `docs/agents/functionalities/target-lists/stations.md`, "Known mismatches": remove the two bullets tagged `#43` (the station-menu AP bug and the "adding a station without a listed access point fails" bug — the latter is the web interface's `-1` bug, also referenced from `names.md`). Leave the `#40` bullet untouched.

Do not touch `docs/agents/functionalities/target-lists/access-points.md` — it has no bullet tagged `#43`.

## Files to Change

- `serialcommands.md` — update the `add name` `**channel** [-ch]` default description.
- `docs/agents/functionalities/target-lists.md` — remove the three `#43`-tagged "Known mismatches" bullets.
- `docs/agents/functionalities/target-lists/names.md` — remove the four `#43`-tagged "Known mismatches" bullets.
- `docs/agents/functionalities/target-lists/stations.md` — remove the two `#43`-tagged "Known mismatches" bullets.
