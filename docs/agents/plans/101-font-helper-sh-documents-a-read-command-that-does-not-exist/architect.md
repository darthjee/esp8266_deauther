# architect Plan: font_helper.sh documents a read command that does not exist

Main plan: [plan.md](plan.md)

## Shared contracts

Document the calls, exit codes and usage text listed in the [main plan](plan.md#shared-contracts), as produced by `font-helper`.

## Implementation Steps

### Step 1 — Update the font helper page
In `docs/agents/functionalities/font-helper.md`:
- Under **Requirements and running it**, replace the old help text and the paragraph pointing to #101 with the new usage text, and say that unknown commands and `script` without a path exit 1.
- Correct the sentence about what `docker-compose run font_helper` runs, if it no longer matches.
- Remove the #101 entry under **Limitations**.

## Files to Change
- `docs/agents/functionalities/font-helper.md` — new help text, failure behavior, removed limitation

## Notes
- This file is outside the `font-helper` agent's scope, hence the separate plan.
