# firmware Plan: Test the vendor list updater

Main plan: [plan.md](plan.md)

Spec: [Component tests](../../specs/component-tests/specs.md)
Spec revision: `sha256:a5c697a0c06d0dd354e8fe994dabb72f49090757cbbf3b9cecf89fac265caba4`
The spec wins on technical detail; the issue on scope.

## Context

`update_manuf.py` keeps `macs`, `vendors` and `tempVendors` as module-level globals that `generate_lists()` and `generate_files()` mutate via `global`. That would leak state between a test and the next conversion in the same process, so the hub requires the refactor before any test is written. The shared `tests/utils/` scaffolding (`conftest.py`, `pytest.ini`, `requirements.txt`) already exists from #91 (merged as PR #114) and already puts `utils/vendor_list_updater` on `sys.path`, so this plan only adds the `vendor_list_updater/` subfolder and its contents.

## Implementation Steps

### Step 1 — Refactor `update_manuf.py` and add its test suite

Replace the three `global` declarations with locals threaded through function arguments/returns, without changing any parsing or encoding logic:

- `generate_lists(url, output, small)` stops mutating module globals and instead builds `tempVendors`, `vendors` and `macs` as locals, passing `vendors`/`macs` to `generate_files`.
- `generate_files(output, vendors, macs)` takes `vendors` and `macs` as parameters instead of reading the globals.
- `parse_options(argv=None)` passes `argv` to `argparse.ArgumentParser.parse_args` instead of reading `sys.argv` implicitly, so a test can call it with an explicit list.
- Add `main(argv=None)` that calls `parse_options(argv)` then `generate_lists(...)`, and change the `if __name__ == "__main__":` guard to call `main()`.

Then add the test suite, reaching `tests/utils/vendor_list_updater/fixtures/manuf.sample` (about nine lines, modeled on the real Wireshark `manuf` file's tab-separated `<mac>\t<short_desc>` lines, including at least one comment line, one blank line, one `/28`-or-longer prefix row, and enough distinct vendors to exercise `-s` ordering) through a `file://` URL built from the fixture's own path — `urlopen` accepts `file://` natively, so no network call and no mocking is needed.

`tests/utils/vendor_list_updater/test_update_manuf.py` covers, per the hub's `## What is tested` (the `update_manuf.py` item):

- `padhex` padding a single hex digit to two.
- `generate_files`' header guards (`#ifndef oui_h` / `#define oui_h`) and the `ENABLE_MAC_LIST` define, present in its output regardless of content.
- One eight-byte, null-padded vendor row per distinct vendor name, with names longer than eight characters truncated.
- One five-byte mac row per three-octet OUI line, carrying the right vendor index into the `vendors` array; rows with a longer prefix (`.../28`, `.../24` — more than three octets in the MAC field) are skipped, never emitted as a mac row.
- Comment lines (`#...`) and blank lines are skipped and never reach `vendors`/`macs`.
- `-s`/`small=True` orders `vendors` by descending OUI count (most-used vendor first) without shortening the list — the README's claim that `-s` keeps only the top 10,000 is `generate_lists`' existing, unimplemented behavior and stays unimplemented; this issue tests the ordering it does do, not the shortening it does not (that mismatch is #78's business).
- A line with no tab character raises `ValueError` while parsing, before `generate_files` is called and before any output file is written.

Relies on: [python-utilities.md](../../specs/component-tests/python-utilities.md#what-is-tested) ("`utils/vendor_list_updater/update_manuf.py`" item) and [python-utilities.md](../../specs/component-tests/python-utilities.md#layout-and-tools) (the `tests/utils/` layout, `conftest.py`'s `sys.path` entry, and `pytest-cov`'s `--cov=update_manuf`).

### Step 2 — Wire up coverage and ownership docs

- Add `--cov=update_manuf` to the `pytest` invocation in `.claude/scripts/check_utils.sh`, alongside the existing `--cov=webConverter`, so the new suite's coverage is reported too (today the script predates `update_manuf.py` having any tests).
- Add `tests/utils/vendor_list_updater/` to the `firmware` agent's scope list in `.claude/agents/firmware.md` (the file this plan is written for), next to its existing `utils/vendor_list_updater/` entry.
- Check `docs/agents/contributing.md`'s checks table entry for `tests/utils/` and `docs/agents/folder-structure.md`'s `utils/` row against what this issue actually runs/owns — both already name `vendor_list_updater`/`tests/utils/` generically and need no wording change, but re-verify once Step 1 lands, per the issue's acceptance criteria.

## Files to Change

- `utils/vendor_list_updater/update_manuf.py` — globals to locals; add `generate_files(output, vendors, macs)` (now parameterized), `parse_options(argv=None)`, `main(argv=None)`.
- `tests/utils/vendor_list_updater/fixtures/manuf.sample` — new, ~9 lines.
- `tests/utils/vendor_list_updater/test_update_manuf.py` — new.
- `.claude/scripts/check_utils.sh` — add `--cov=update_manuf`.
- `.claude/agents/firmware.md` — add `tests/utils/vendor_list_updater/` to scope.
- `docs/agents/contributing.md`, `docs/agents/folder-structure.md` — re-verify against the above; edit only if they no longer match.

## CI Checks

- `tests/utils/`: `.claude/scripts/check_utils.sh` (CI job: `utils_tests`)

## Notes

- `oui.h` is not regenerated or touched by this issue — the refactor must not change `generate_files`' output for equivalent inputs (per the issue's acceptance criteria), so no device-facing behavior changes.
- The dependency on #91 (the `tests/utils/` scaffolding) is resolved: merged as PR #114, confirmed on disk (`tests/utils/conftest.py` already lists `vendor_list_updater` in its `sys.path` loop).
