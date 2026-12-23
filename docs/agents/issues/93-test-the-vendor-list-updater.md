**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

**Agent(s):** `firmware`

## Context

`utils/vendor_list_updater/update_manuf.py` has no tests. It keeps its state (`macs`, `vendors`, `tempVendors`) in three module-level globals, which would leak between a test and the next conversion in the same process. The shared `tests/utils/` scaffolding already exists, from the web converter issue.

This issue implements part of the spec for #59. The spec hub is the path in this issue's `**Spec hub:**` pointer. The hub is the technical source of truth: where it and this issue disagree on technical detail, the hub wins.

**Implements:** [python-utilities.md](docs/agents/specs/component-tests/python-utilities.md)

## What to do

Per `python-utilities.md`'s `## What is tested` (the `update_manuf.py` item) and `## Layout and tools`:

- Refactor `update_manuf.py`'s three module-level globals (`macs`, `vendors`, `tempVendors`) into locals, adding `generate_files(output, vendors, macs)`, `parse_options(argv=None)` and `main(argv=None)`.
- Add `tests/utils/vendor_list_updater/fixtures/manuf.sample` (about nine lines) and `tests/utils/vendor_list_updater/test_update_manuf.py`, reaching the sample through a `file://` URL (`urlopen` accepts it, so no network and no mocking). Cover:
  - `padhex` padding.
  - The header guards and `ENABLE_MAC_LIST` define.
  - One eight-byte, null-padded vendor row per name, with names truncated to eight characters.
  - One five-byte mac row per three-octet OUI, carrying the right vendor index; long-prefix rows (`…/28`, `…/24`) skipped.
  - Comments and blank lines skipped.
  - `-s` ordering vendors by how many OUIs use them (not shortening the list — that mismatch with the README is #78's business, out of scope here).
  - A line without a tab raising `ValueError` before any file is written.
- Add `--cov=update_manuf` to `.claude/scripts/check_utils.sh`'s `pytest` call, alongside the existing `--cov=webConverter`, matching the hub's `## Layout and tools`.
- Carry the `**Implements:**` link above to the hub sections this issue implements.

## Acceptance criteria

- `tests/utils/vendor_list_updater/test_update_manuf.py` passes on CI and locally via `.claude/scripts/check_utils.sh`.
- `update_manuf.py` keeps no module-level mutable state; a second conversion in the same process needs no fixture that resets it.
- The refactor (globals replaced by locals, `generate_files`/`parse_options`/`main` added) changes no behavior: `generate_files`' output is unchanged for equivalent inputs, and `esp8266_deauther/oui.h` is neither regenerated nor touched by this issue.
- `docs/agents/contributing.md`'s checks table entry for `tests/utils/` still matches what this issue runs; update it if it does not.
- `docs/agents/folder-structure.md` and the `firmware` agent's scope in `.claude/agents/` are updated to add `tests/utils/vendor_list_updater/` to the folders it owns.

## Dependencies

- Blocked by: Make the web converter repeatable and testable (issue 7 of the breakdown) — **resolved**, merged as #91 (PR #114). The shared `tests/utils/` scaffolding (`conftest.py`, `pytest.ini`, `requirements.txt`) is already in place, with `vendor_list_updater` already on `sys.path` via `conftest.py`; this issue is unblocked.

## Out of scope

- The web converter and the generated-files check (issues 7 and 8 of the breakdown).
- Shortening the vendor list with `-s` — that mismatch with the README stays #78's business.
- The shared `tests/utils/` scaffolding (`conftest.py`, `pytest.ini`, `requirements.txt`), created by issue 7 of the breakdown.

## Enhancement notes

Checklist from `issue-enhancement.md`, resolved by reading the hub (`python-utilities.md`), the component-tests hub (`specs.md`), the current `update_manuf.py` source, `tests/utils/conftest.py`, `.claude/scripts/check_utils.sh`, and the live state of issue #91 and its sibling #92:

- **Scope boundaries** — already explicit above (`What to do` / `Out of scope`); confirmed against the repo: `update_manuf.py`'s only output is `oui.h`, which this issue never regenerates or checks for freshness (the hub explicitly excludes that), keeping the change confined to the script's internal structure and its new test suite.
- **Alternative solutions** — none: reaching the fixture through a `file://` URL instead of mocking `urlopen`, and testing but not fixing the `-s`/README mismatch, are hub decisions already fixed in `python-utilities.md`'s `## Decisions`; not re-litigated here.
- **Edge cases** — the eight cases enumerated above (`padhex`, header guards, vendor/mac row encoding, long-prefix skipping, comment/blank-line skipping, `-s` ordering, the tab-less `ValueError`) were checked against the current `update_manuf.py` logic; nothing further stood out.
- **Backward compatibility** — no committed output changes: `oui.h` is not touched by this issue (see Acceptance criteria), and the globals-to-locals refactor is a pure restructuring with no intended behavior change, now pinned down as its own acceptance criterion above.
- **Testing strategy** — this issue's own subject; see `What to do` and `Acceptance criteria`. One gap found and fixed: `check_utils.sh` only passed `--cov=webConverter` (left over from #91, before `update_manuf.py` had tests); `--cov=update_manuf` is now added to `What to do` to match the hub.
- **Performance & security** — build-time only: the new tests run during development and CI, never on the device; no network access (the `file://` fixture), matching #91/#92's resolution for the same question.
- **Hardware impact** — none: no generated file is regenerated or touched here, so `oui.h`'s PROGMEM payload stays byte-for-byte what is committed today.
