# Plan: Document The Attacks

Issue: [28-document-the-attacks.md](../../issues/28-document-the-attacks.md)

## Overview

Document the firmware's three network tests — deauth (with its serial-only deauth-all mode), beacon and probe — as a functionality hub plus one option file per test, following the established functionality-doc template already used by `scanning.md` and `ssid-list.md`. The work is documentation-only under `docs/agents/functionalities/`; every behavioral statement is checked against the firmware source, and any disagreement with `serialcommands.md`/`settings.md` is recorded as a *Known mismatches* subsection with separate tracking issues.

This is a cross-cutting documentation task (architect-owned): it touches no firmware, web or font-helper code, only the docs tree. The firmware/web sources are read as reference material to verify behavior, not modified.

## Context

The repository documents each functionality under `docs/agents/functionalities/`, with multi-option functionalities shaped as a hub (`<name>.md`) plus one file per option in `<name>/`. Issue #28 adds the `attacks` hub and its `deauth`/`beacon`/`probe` option files, and links the functionality from `docs/agents/functionalities.md`.

Key facts established from the source during refinement (`Attack.{h,cpp}`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/attack.html`):

- One `Attack` engine runs up to three tests concurrently, each with a per-second packet budget recomputed every second (`updateCounter`), one shared `running` flag, and a single START control.
- **Deauth-all** (`attack deauthall` / `-da`) is a mode of the deauth test (`deauth.active = true`, `deauthAll = true`), not a fourth test. It is reachable **only from the serial command line** — the display (`DisplayUI.cpp`) and web interface (`attack.html`) always start with deauth-all off.
- Beacon and probe operate on the SSID list; deauth operates on the target lists (APs, stations, saved names).
- Relevant settings live in `settings.md`: `attackTimeout`, `deauthsPerTarget`, `deauthReason`, `beaconChannel`, `beaconInterval`, `randomTx`, `probesPerSSID` (and `minDeauths` for the LED tie-in).

Depends on the "Create the functionalities documentation hub" sub-issue, which creates `functionalities.md` and the shared template.

## Steps

- [01 — Attacks hub and functionalities link](plan/01-hub-and-index-link.md)
- [02 — Deauth option file (with deauth-all mode)](plan/02-deauth.md)
- [03 — Beacon option file](plan/03-beacon.md)
- [04 — Probe option file](plan/04-probe.md)
- [05 — Cross-link and verification pass](plan/05-crosslink-and-verify.md)

## Notes

- Documentation-only: no firmware, web or font-helper code changes. No CI check runs on the docs tree (the only workflow, `.github/workflows/nightly.yml`, just triggers a nightly build), so there is no local check command to run; verification is by review.
- Behavior is documented as the code actually does it. Where `serialcommands.md` or `settings.md` disagree with the code, record the discrepancy in a *Known mismatches* subsection under *Limitations*, each item linked to a separate tracking issue (keep firmware vs. reference-doc issues distinct), as `ssid-list.md` already does.
- Do not edit the generated web assets or firmware; read them only to verify statements.
