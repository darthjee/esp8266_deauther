**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

**Agent(s):** `web`

## Context

`webfiles.h` and `data/web/` are out of date: they were generated before the latest web interface changes, so seven committed files differ from their sources (the six pages show version 2.6.0 instead of 2.6.1, and `site.js` lacks the "loading..." banner). There is no check that fails when the committed generated files drift from `web_interface/`. The repeatable, testable web converter already exists, from the issue that refactors it.

This issue implements part of the spec for #59. The spec hub is the path in this issue's `**Spec hub:**` pointer. The hub is the technical source of truth: where it and this issue disagree on technical detail, the hub wins.

**Implements:** [python-utilities.md](docs/agents/specs/component-tests/python-utilities.md)

## What to do

Per `python-utilities.md`'s `## What is tested` (the generated-files item) and `## Decisions`:

- Add `tests/utils/web_converter/test_generated_files.py`, which regenerates into a `tmp_path` copy of the real sources and compares, against the committed tree:
  - The `data/web/` file-name sets are equal (catching both a missing output and an output with no source).
  - Each `data/web/*.gz` decompresses to the same bytes as the committed one.
  - `webfiles.h`'s PROGMEM arrays, parsed back to bytes and gunzipped, match the committed ones.
  - The non-array lines of `webfiles.h` match as a sorted set, tolerating the sort-order reorder the repeatable converter introduces.
- Regenerate `data/web/` and `webfiles.h` in this same commit, since the check fails on today's stale files. This is the one change in the whole spec that alters what the device serves: the PROGMEM payload grows from 83,295 to 83,333 bytes (+38 bytes, about 0.05%), with no RAM change, and `data/web/lang/pt-br.lang.gz` is deleted (it was never in `webfiles.h`, so no device ever served it).
- Carry the `**Implements:**` link above to the hub sections this issue implements.

## Acceptance criteria

- `tests/utils/web_converter/test_generated_files.py` passes against the regenerated `data/web/` and `webfiles.h`, on CI and locally via `.claude/scripts/check_utils.sh`.
- `data/web/` and `webfiles.h` match what the repeatable converter produces from the current `web_interface/` sources, with no unrelated content change.
- `docs/agents/contributing.md`'s checks table entry for `tests/utils/` still matches what this issue runs; update it if it does not.
- No source file under `web_interface/` is changed by this issue — only the generated output.

## Backward compatibility

Firmware behavior does not change, except that the device will serve the current web interface (2.6.1) once the web files are regenerated: the PROGMEM payload grows by 38 bytes (83,295 → 83,333), with no RAM change. `data/web/lang/pt-br.lang.gz` is removed; it was never referenced in `webfiles.h`, so no device ever served it from PROGMEM, and dropping it changes nothing a user can observe. No supported board or setting is removed.

## Dependencies

- Blocked by: Make the web converter repeatable and testable (issue 7 of the breakdown) — **resolved**, merged as #91 (PR #114). The refactored, repeatable `webConverter.py` and the `tests/utils/` scaffolding (`conftest.py`, `pytest.ini`, `requirements.txt`, `test_web_converter.py`) are already in place; this issue is unblocked.

## Out of scope

- The `webConverter.py` refactor itself (issue 7 of the breakdown).
- Any source change under `web_interface/` — only the generated output changes here.
- The vendor list updater (issue 9 of the breakdown).
