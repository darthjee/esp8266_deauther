# Architect Plan: The led command's documented brightness argument is not accepted

Main plan: [plan.md](plan.md)

## Shared contracts

The only valid forms are `led <r> <g> <b>` and `led <#rrggbb>`.

## Implementation Steps

### Step 1 — Correct the command index
Remove `[<brightness>]` from both `led` entries in the index of `serialcommands.md`, keeping their `(#led)` links. The `## LED` section is already correct.

### Step 2 — Remove the known-bug entry
In the "Known bugs" list of the status LED page, delete only the #98 entry. Keep the other entries.

## Files to Change
- `serialcommands.md` — the two `led` index entries.
- `docs/agents/functionalities/status-led.md` — the #98 known-bug entry.
