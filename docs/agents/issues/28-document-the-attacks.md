## Description

Document the network tests the firmware can run.

## Files

- `docs/agents/functionalities/attacks.md`: hub with the overview, whatever the options share, and a table linking to each option
- `docs/agents/functionalities/attacks/deauth.md`: deauthentication test, **including its deauth-all mode** (see [Attack list and structure](#attack-list-and-structure))
- `docs/agents/functionalities/attacks/beacon.md`: beacon test
- `docs/agents/functionalities/attacks/probe.md`: probe request test
- `docs/agents/functionalities.md`: turn this functionality's name into a link

Three option files only. Deauth-all is a mode of the deauth test, not a fourth test (see [Attack list and structure](#attack-list-and-structure)).

## What to cover

- Choosing targets, starting and stopping, the timeout and the status output
- What each test does, which list it works on (target lists or SSID list) and what is observed
- How the packet rate is limited, and the settings that affect it
- Known limitations, such as networks that protect management frames

Main sources: `Attack.{h,cpp}`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/attack.html`.

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface), **How it works**, **Related files and settings**, **Limitations**.

The hub must state that these tests are only for networks and devices the user owns or is authorized to test.

## Attack list and structure

Resolved by reading `Attack.{h,cpp}`, `DisplayUI.cpp`, `CLI.cpp` and `web_interface/attack.html`:

- The firmware runs three tests: **deauth**, **beacon** and **probe**. They share one engine (`Attack`) with a per-second packet budget and the single `attack`/START control — several can run at once.
- **Deauth-all** (`deauthall` / `-da`) is not a fourth test: it reuses the deauth machinery with `deauth.active = true` and `deauthAll = true`, targeting every detected access point and station (minus those matched by a *selected* saved name) instead of only the selected targets. It is documented as a **mode inside `deauth.md`**, not its own file.
- **Availability differs by interface** — document this explicitly in `deauth.md`:
  - Display (`DisplayUI.cpp`) and web interface (`attack.html`) expose only deauth / beacon / probe; they always start with deauth-all off.
  - Deauth-all is reachable **only from the serial command line**, via `attack deauthall`.
- Follow the convention in `functionalities.md`: a functionality with several options is a hub plus one file per option. Keep that shape; do not collapse to a single page.

## Required cross-links

Mandatory links, each verified to resolve (see acceptance criteria). Use relative paths from each file's location.

- Hub `attacks.md` → `functionalities.md` (back to the index), `scanning.md` (targets come from a scan), `target-lists.md`, `ssid-list.md`, and each option file.
- `deauth.md` → `target-lists.md` (the AP / station / name lists it acts on), plus `serialcommands.md#attack` and `settings.md`.
- `beacon.md` and `probe.md` → `ssid-list.md` (the network names they use), plus `serialcommands.md#attack` and `settings.md`.
- Settings anchors to cite where relevant: `#attacktimeout`, `#deauths-per-target`, `#deauth-reason`, `#beacon-channel`, `#beacon-interval`, `#randomtx`, `#probesperssid` (and `#mindeauths` for the LED tie-in, if mentioned).

## Scope

- Only documentation files change. Bugs found while documenting go in separate issues.
- Link to `serialcommands.md` and `settings.md` for the command and settings references instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.

## Verification

Documentation-only, so verification is by review, matching the approach already used in `scanning.md` / `ssid-list.md`:

- Every behavioral statement is re-checked against the cited source files during review.
- All relative links (including settings/serialcommands anchors) are confirmed to resolve.
- Any discrepancy found against `serialcommands.md` or `settings.md` is recorded in a **Known mismatches** subsection under **Limitations**, each item linked to a separate tracking issue (firmware vs. reference-doc issues kept distinct), exactly as `ssid-list.md` does. The doc always describes what the code does.

## Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/attacks.md`, which links to every option file.
- The deauth-all mode is documented inside `deauth.md`, including that it is serial-only.
- All links under [Required cross-links](#required-cross-links) are present and resolve.
- Every statement about behavior has been checked against the current code.
- Any code/reference-doc mismatches are captured in a Known mismatches subsection with tracking issues.

## Dependencies

Depends on the sub-issue "Create the functionalities documentation hub", which creates `functionalities.md` and the template. It does not depend on the other functionality sub-issues.
