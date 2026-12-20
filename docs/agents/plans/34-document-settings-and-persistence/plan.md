# Plan: Document settings and persistence

Issue: [34-document-settings-and-persistence.md](../../issues/34-document-settings-and-persistence.md)

## Overview

Add `docs/agents/functionalities/settings.md`, the functionality page for how settings and data are kept across restarts and how they are reset, and link it from the functionalities hub. Documentation only — no firmware, web interface or font helper code changes.

## Context

Settings and persistence is one of the five functionalities still unlinked in [functionalities.md](../../functionalities.md). It is the last part of the device's between-restarts behavior that is undocumented, and `web-interface/settings.md` already points at this issue for "how they are stored", so the gap is referenced from a published page.

The issue carries the full outline of what the page must cover, already checked against the code. This plan does not restate it: the implementing agent works from the issue body, which is the source of truth for content.

Two boundaries matter, because the page sits between three existing documents:

- The root [settings.md](../../../../settings.md) owns what each individual setting means. This page never restates setting values.
- [web-interface/settings.md](../../functionalities/web-interface/settings.md) owns the browser form. This page links to it instead of describing the form.
- Each other persisted file (`names.json`, `ssids.json`, `scan.json`, `autostart.txt`) belongs to the functionality that owns it. This page lists the files and links out.

### Why this is cross-cutting rather than a firmware task

The page describes firmware behavior, but changes nothing under `esp8266_deauther/`. Per `AGENTS.md`, documentation under `docs/agents/` is the architect's; none of the `firmware`, `web` or `font-helper` specialists have work here. Hence a single `plan.md` with no agent split.

## Implementation Steps

### Step 1 — Write `docs/agents/functionalities/settings.md`

Create the page following the functionality template declared in [functionalities.md](../../functionalities.md): **What it does**, **How to use it**, **How it works**, **Related files and settings**, **Limitations**. A single flat page, not a hub — autosave, the boot counter and the reset paths are aspects of one mechanism, not options the user picks between. Use [clock.md](../../functionalities/clock.md) and [display.md](../../functionalities/display.md) as the reference for tone, depth and link style; size it like `display.md`.

Map the issue's outline onto the template sections:

| Issue section | Template section |
|---|---|
| Where the data lives, The settings lifecycle, Autosave, The boot counter | **How it works** |
| How to use it | **How to use it** |
| Resetting and wiping, Persisted files | **How it works** (the two tables) |
| Sources | **Related files and settings** |
| Limitations to state | **Limitations** |

Start the page with the `Part of the [Functionalities](../functionalities.md) index.` line that every sibling page carries.

Verify every statement against the code as you write it rather than afterwards — this is the issue's main acceptance criterion. The relevant sources are `esp8266_deauther/settings.{h,cpp}`, `esp8266_deauther/EEPROMHelper.h`, `esp8266_deauther/A_config.h`, `esp8266_deauther/esp8266_deauther.ino` (`setup()` and `loop()`), `esp8266_deauther/CLI.cpp` (the `get`/`set`/`reset`/`load`/`save` branches), `Reset_Sketch/`, and `web_interface/js/settings.js`.

Link the three filed bugs from **Limitations**, the way `clock.md` links its four: [#82](https://github.com/darthjee/esp8266_deauther/issues/82), [#83](https://github.com/darthjee/esp8266_deauther/issues/83) and [#84](https://github.com/darthjee/esp8266_deauther/issues/84). Document current behavior; do not fix anything.

Links are relative to `docs/agents/functionalities/settings.md`: siblings are bare names (`target-lists.md`), the hub is `../functionalities.md`, and the repository root is `../../../` (`../../../settings.md`, `../../../serialcommands.md`).

### Step 2 — Link the page from the functionalities hub

In [functionalities.md](../../functionalities.md), under **Interfaces and device**, turn the `Settings and persistence` cell into `[Settings and persistence](functionalities/settings.md)`. Leave its summary text as it stands — the hub says a name without a link is not documented yet, so the link is the whole change. Change nothing else in the table.

## Files to Change

- `docs/agents/functionalities/settings.md` — new: the functionality page.
- `docs/agents/functionalities.md` — link the `Settings and persistence` entry to the new page.

## CI Checks

No automated checks apply. The CircleCI `test` workflow's jobs (`font_helper_tests`, `font_helper_checks`, `firmware_build`, `web_interface_checks`) all cover folders this plan does not touch, and `docs/agents/` has no entry in the check table in [contributing.md](../../contributing.md#ci-checks). Verification is by review:

- Every statement about behavior checked against the current code.
- All relative links resolve, including the links out to `settings.md`, `serialcommands.md`, `web-interface/settings.md` and the four sibling functionality pages.

## Notes

- The issue's six reset/wipe paths were counted wrong as five in an earlier revision of the issue; the table has always had six rows. Make sure the page covers all six.
- Once [#83](https://github.com/darthjee/esp8266_deauther/issues/83) is fixed, the autosave interval stated on this page needs a one-line correction. This is accepted rather than blocking, on the `clock.md` precedent of documenting known bugs as they stand.
- `settings::reset()` not assigning `data.autosave` ([#82](https://github.com/darthjee/esp8266_deauther/issues/82)) means the autosave defaults in `A_config.h` reach no code path. State the behavior, not the intended behavior.
- The dependency the issue originally declared, [#24](https://github.com/darthjee/esp8266_deauther/issues/24) ("Create the functionalities documentation hub"), is closed: `functionalities.md` and its template both exist. Nothing blocks this work.
- Per the Definition of Done in [contributing.md](../../contributing.md#definition-of-done-for-prs), a PR that adds a functionality page also adds it to `docs/agents/functionalities.md` — that is Step 2, and it must not be skipped.
