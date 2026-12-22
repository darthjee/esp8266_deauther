# Update the scanning functionality doc

`docs/agents/functionalities/scanning.md`'s "Known mismatches" section lists all three bugs fixed by this issue, alongside four unrelated documentation mismatches tracked separately in #41 (`maxCh`, the `chTime` default, command time units, the missing `wifi` mode).

- Remove the three bullets this issue fixes:
  - "With exactly one known access point, a station scan does not hop channels: ..."
  - "When the station list is full, `Stations::removeOldest()` removes the most recently seen station, not the oldest one."
  - "`Scan::getPercentage()` divides by zero when sniffing without a time limit, which the display's scan screen can trigger."
- Update the section's intro sentence: since every remaining bullet is now documentation-only (#41's scope), drop the "firmware in #40" half of "Fixing them is tracked separately (firmware in #40, documentation in #41)" — it becomes "Fixing them is tracked in #41."
- Leave the four remaining bullets (`maxCh`, `chTime` default, time units, missing `wifi` mode) untouched — that's #41's work, out of scope here.

## Files to Change
- `docs/agents/functionalities/scanning.md` — remove the three fixed-bug bullets from "Known mismatches" and simplify its intro sentence to reference only #41.
