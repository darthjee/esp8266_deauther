# Cross-link and verification pass

With the hub and three option files drafted, apply the mandatory cross-links and verify the whole set against the acceptance criteria. This is the final pass before commit.

Required cross-links (relative paths from each file's location, each confirmed to resolve):

- Hub `attacks.md` → `functionalities.md` (back to the index), `scanning.md` (targets come from a scan), `target-lists.md`, `ssid-list.md`, and each option file.
- `deauth.md` → `target-lists.md`, plus `serialcommands.md#attack` and `settings.md`.
- `beacon.md` and `probe.md` → `ssid-list.md`, plus `serialcommands.md#attack` and `settings.md`.
- Cite the relevant `settings.md` anchors where used: `#attacktimeout`, `#deauths-per-target`, `#deauth-reason`, `#beacon-channel`, `#beacon-interval`, `#randomtx`, `#probesperssid` (and `#mindeauths` if the LED tie-in is mentioned).

Verification (documentation-only, by review — matches `scanning.md` / `ssid-list.md`):

- Re-check every behavioral statement against the cited source files.
- Confirm all relative links and settings/serialcommands anchors resolve. Note the depth from `docs/agents/functionalities/attacks/` back to repo-root docs (`serialcommands.md`, `settings.md`) — e.g. `../../../serialcommands.md`, as `ssid-list.md` uses.
- Collect any discrepancy found against `serialcommands.md` or `settings.md` into a *Known mismatches* subsection under *Limitations* in the affected file, each item linked to a separate tracking issue spawned for it (keep firmware vs. reference-doc issues distinct), exactly as `ssid-list.md` does. The docs always describe what the code does.

Confirm against the issue's acceptance criteria: all four files exist and follow the template; `functionalities.md` links the hub and the hub links every option; deauth-all is documented inside `deauth.md` as serial-only; all required cross-links resolve.

## Files to Change
- `docs/agents/functionalities/attacks.md` — add/confirm required links; Known mismatches if any.
- `docs/agents/functionalities/attacks/deauth.md` — add/confirm required links; Known mismatches if any.
- `docs/agents/functionalities/attacks/beacon.md` — add/confirm required links; Known mismatches if any.
- `docs/agents/functionalities/attacks/probe.md` — add/confirm required links; Known mismatches if any.
