# Issue: Split the component tests spec into implementation issues

**Spec hub:** [docs/agents/specs/component-tests/specs.md](docs/agents/specs/component-tests/specs.md)

## Description

This is the implementation split for #54. The spec for the component tests was written by #55 and refined by #56, #57 and #58. All three enhancement issues are closed and the hub's `Status` is `Ready`, so the split's readiness gate passes.

Running `/arcanum-split-issue` on this issue breaks the finished spec into the implementation issues that implement it. The spec hub is the path in this issue's `**Spec hub:**` pointer and is the technical source of truth; #54 is kept only as the record of the original decisions.

## Problem

The implementation work has never been divided into issues, and the hub's `## Order of work` can no longer serve as that division:

- It proposes **eight** issues, written before #56, #57 and #58 refined the parts.
- The refinement added work that belongs to no issue in that list: the `.lang` validity check (#57), and the `anglerfish` removal with the Python 3.8 drop (#58).
- One of its eight issues bundles a refactor that needs close reading with a 34-file regeneration of the committed web files. The two cannot be reviewed together.
- Two stale references would be inherited by every issue derived from it: `python-utilities.md` links to `firmware-build.md#open-points`, a section that does not exist, and the hub's `## Order of work` still describes the enhancement issues as pending.

## Expected Behavior

Nine implementation sub-issues exist, each carrying the spec pointer, each readable on its own without the parent open, and each blocked by exactly the issues it depends on. Every fold-map unit of the spec is accounted for — covered by an issue, or waived with a reason — and the hub records that implementation has started.

## Solution

- Run `/arcanum-split-issue` on this issue. The spec pointer and the implementation-split label make it a spec-driven split, which builds the implementation issues from the finished spec rather than from this issue's description.
- Use the breakdown below. The split's own `hint` lookup finds nothing, because #54 titles its list `Planned implementation`, not `Implementation breakdown` — so this issue is the breakdown.
- Record coverage exactly as `### Fold-map coverage plan` sets it out.
- Set the hub's `Status` to `Implementing`, along with the Status column of its row in `docs/agents/specs.md`.
- Rewrite the hub's `## Order of work` with the nine issues and their real numbers, so the hub stays accurate while implementation runs.
- Make the two repairs in `### Spec fixes`, in the same pull request.

### Implementation issues

Nine issues. The `Agent` column names the primary implementer; `architect` is involved in **every** issue, because the shared [CI rules](docs/agents/specs/component-tests/specs.md#ci-rules) make each one update `docs/agents/contributing.md`, and any issue that adds a folder also updates `docs/agents/folder-structure.md` and the agents' scopes in `.claude/agents/`.

| # | Title | Agent | After | Part |
| --- | --- | --- | --- | --- |
| 1 | Compile the firmware and the reset sketch on CI | `firmware` | — | `firmware-build.md` |
| 2 | Set up the firmware unit tests and the Arduino host library | `firmware` | — | `firmware-unit-tests.md` |
| 3 | Test the helpers in functions.h | `firmware` | 2 | `firmware-unit-tests.md` |
| 4 | Test Names, SSIDs and Stations with a fake WiFi | `firmware` | 2, 3 | `firmware-unit-tests.md` |
| 5 | Set up the web interface lint and specs | `web` | — | `web-interface.md` |
| 6 | Test the scan, SSID, attack and settings page scripts | `web` | 5 | `web-interface.md` |
| 7 | Make the web converter repeatable and testable | `web` | — | `python-utilities.md` |
| 8 | Check and regenerate the committed web files | `web` | 7 | `python-utilities.md` |
| 9 | Test the vendor list updater | `firmware` | 7 | `python-utilities.md` |

Issues 1, 2, 5 and 7 have no blockers and can start in parallel.

#### What each issue carries

1. **Compile the firmware and the reset sketch on CI.** Replaces the `firmware_build` placeholder with a real `arduino-cli` job: `arduino-cli` pinned to 1.6.1 and verified against its SHA-256, the `deauther:esp8266` package pinned to 2.7.5, the `~/.arduino15/packages` cache keyed on both versions, the six representative boards and `Reset_Sketch/` compiled one after the other, flash and RAM printed with no limit enforced. Extends `.claude/scripts/check_firmware.sh` to compile the same targets and accept board names. Also fixes `utils/arduino-cli-compile.py` to exit non-zero when a board fails, since it makes the release binaries. Measures the real CircleCI time; if the single job exceeds 10 minutes, it opens a follow-up to split the job rather than growing.
2. **Set up the firmware unit tests and the Arduino host library.** Creates `tests/firmware/`, the GoogleTest and `deauther:esp8266` `FetchContent` setup with its SHA-256 checks and download cache, the prelude header replacing the package's `mock.h`, the `firmware_tests` CI job on `cimg/base:2026.11` with `gcovr` coverage, and `.claude/scripts/check_firmware_tests.sh`. Covers `SimpleList` (items both smaller and larger than 24 bytes) and `Clock`, including the `#67` `SimpleList` pending rows. Sanitizers ship off behind a CMake option. This is the issue that establishes the CMake and CTest conventions issues 3 and 4 extend.
3. **Test the helpers in functions.h.** UTF-8 handling, `eqls`, `keyword`, `escape`, MAC/IP/colour parsing and formatting, the multicast, broadcast and empty checks, vendor search, text alignment and the file helpers (needs LittleFS from the package, in memory). `setWifiChannel` and `setOutputPower` stay compile-only. Carries the `#67` out-of-bounds pending rows for `str()`, `keyword()` and `searchVendor()`.
4. **Test Names, SSIDs and Stations with a fake WiFi.** Adds the fake `WiFi` stand-in and covers the three lists: limits, ordering, selection, cloning, random mode, and save and load. Carries the `#40`, `#43`, `#46` and `#67` `Stations::remove(ssid)` pending rows.
5. **Set up the web interface lint and specs.** Replaces the `web_interface_checks` placeholder. Creates `tests/web_interface/` with `package.json`, the ESLint 9 flat config including the documented carve-out for the 15 problems in the five frozen scripts, the Jasmine config, the jsdom harness helper with its `XMLHttpRequest` stub and Jasmine clock, `c8` coverage with the `//# sourceURL=` lines, and `.claude/scripts/check_web_interface.sh`. Covers `site.js`, **and the `.lang` check** (valid JSON, a `lang` key, and `en.lang`'s 72-key set), with the five files broken or drifted today left pending against #72.
6. **Test the scan, SSID, attack and settings page scripts.** One spec per script on the harness issue 5 built, asserting mainly the recorded `run?cmd=` command list. Carries the two `#43` pending cases in `scan.js`'s `add()` station branch.
7. **Make the web converter repeatable and testable.** Creates the shared `tests/utils/` scaffolding (`conftest.py`, `pytest.ini`, `requirements.txt`), the `utils_tests` CI job with its pip cache, and `.claude/scripts/check_utils.sh`. Refactors `webConverter.py` into `load_minifiers`, `collect_sources`, `gzip_bytes`, `progmem_array`, `minified_text`, `convert` and `main`; makes the output repeatable (`mtime=0`, sorted sources, `data/web/` wiped before each run); makes a missing dependency raise `SystemExit` instead of exiting 0; **removes `anglerfish`** from the bundled minifier, which also drops the Python 3.8 pin. Tests the helpers, `convert()` in process, the repeatability of two consecutive runs, and the real `--repopath` CLI contract through one subprocess test.
8. **Check and regenerate the committed web files.** Adds `test_generated_files.py` — file-name sets, each `.gz`'s decompressed bytes, the `webfiles.h` PROGMEM arrays parsed back and gunzipped, and the non-array lines compared as a sorted set — and regenerates `data/web/` and `webfiles.h` in the same commit, since the check fails on today's stale files. Split out of issue 7 on purpose: it is the only change in the whole spec that alters what the device serves, and its diff (34 regenerated files plus a large `webfiles.h`) should not be mixed with a refactor that has to be read closely.
9. **Test the vendor list updater.** Refactors `update_manuf.py`'s three module-level globals into locals behind `generate_files`, `parse_options` and `main`, then tests it against a nine-line `manuf.sample` reached through a `file://` URL: `padhex`, the header guards and `ENABLE_MAC_LIST`, the vendor and mac rows, truncation to eight characters, skipped long prefixes, comments and blank lines, `-s` ordering, and the `ValueError` on a line without a tab. `-s` not shortening the list stays #78's business.

#### What changed from the hub's eight

- **The `.lang` check** was added by #57 and belongs to no issue in the hub's list. It goes into issue 5: it needs only the Jasmine runner issue 5 creates, not the jsdom harness, and it is what makes the `web_interface_checks` job meaningful from the first commit.
- **The hub's issue 7 became issues 7 and 8**, for the reason given above.
- **The `arduino-cli-compile.py` fix** stays inside issue 1, as the hub already had it.
- **The `anglerfish` removal and the Python 3.8 drop** were decided by #58 after the hub's list was written. They belong to issue 7.

### Dependencies between the implementation issues

Each sub-issue states its blockers in a `## Dependencies` section, and the split registers the matching GitHub "blocked by" relationships:

- 3 is blocked by 2; 4 is blocked by 2 and 3.
- 6 is blocked by 5.
- 8 is blocked by 7; 9 is blocked by 7.
- 1, 2, 5 and 7 have no blockers.

4's dependency on 3 is a serialization, not a technical one: both extend the same `CMakeLists.txt` and test target, so running them in parallel buys nothing and conflicts. Keep the chain.

Nothing in the nine depends on a bug fix. Cases that run into #40, #43, #46, #50 or #67 are written for the correct behaviour and skipped, per the hub's [known bugs](docs/agents/specs/component-tests/specs.md#known-bugs) policy.

### Fold-map coverage plan

The split's coverage units are the non-`drop` rows of the hub's `## Fold map` — four parts and three hub sections, seven units in all. The Fold map stays as it is: its rows describe where content goes when the spec is folded, and every part folds into `docs/agents/testing.md` as a whole, so refining it into per-section rows would serve bookkeeping rather than the fold. The per-issue breakdown lives in `### Implementation issues` instead.

A unit records exactly one issue, so each part is recorded against the issue that establishes it, and the issues that extend it are listed alongside:

| Fold-map row | Covered by | Also implemented by |
| --- | --- | --- |
| `firmware-build.md` | Compile the firmware and the reset sketch on CI | — |
| `firmware-unit-tests.md` | Set up the firmware unit tests and the Arduino host library | 3, 4 |
| `web-interface.md` | Set up the web interface lint and specs | 6 |
| `python-utilities.md` | Make the web converter repeatable and testable | 8, 9 |

The three hub sections are cross-cutting rules rather than deliverables, and are waived with these reasons:

| Fold-map row | Waiver reason |
| --- | --- |
| `hub: CI rules` | A shared requirement repeated as an acceptance criterion in every job-creating issue (1, 2, 5 and 7) rather than owned by one. |
| `hub: Known bugs` | A policy, not a deliverable. The pending rows it governs are carried by issues 2, 3, 4, 5 and 6. |
| `hub: Folder ownership` | The folders are created by issues 2, 5 and 7, each updating `docs/agents/folder-structure.md` and the agents' scopes. No single issue owns the section. |

The hub's `Goal`, `Scope`, `Alternatives considered`, `Order of work` and `Source of truth` are `drop` rows and are excluded from coverage.

The `Covered by` cell of the generated `## Coverage` table must hold the sub-issue's **exact** title and nothing else — no issue number, no parenthetical — or the split's `resolve` step cannot swap it for the issue number after the push.

### Sub-issue shape

Every sub-issue is of the `implementation` type, is linked to this issue as a GitHub sub-issue, and carries:

- The `**Spec hub:**` pointer to `docs/agents/specs/component-tests/specs.md`, verbatim, as the first line of the body.
- `## Context` — what exists today and which part of the spec the issue implements, written so the issue stands on its own without the parent open.
- `## What to do` — the deliverables, naming the spec sections they come from. The spec is the technical source of truth; the issue does not restate its details.
- `## Acceptance criteria` — including, for every issue, that the checks table in `docs/agents/contributing.md` is updated, and, for an issue that adds a folder, that `docs/agents/folder-structure.md` and the agents' scopes are updated too.
- `## Dependencies` — the blockers listed above, or "None".
- `## Out of scope` — at least the items the hub's `Scope` puts out of scope, and the neighbouring issues' work.
- The agent(s) named in the table above.

Labels at creation: `Feature`, `Spawned` and `Spec Implementation`.

### Shared contracts and conflict surfaces

Four issues add or replace a CircleCI job, and all nine touch the documentation. The split does not need to serialize them, but each sub-issue should expect a trivial conflict:

- `.circleci/config.yml`: issues 1, 2, 5 and 7 each define a job in a different place, but all four append to the same `workflows.test.jobs` list. Resolve by keeping every entry.
- `docs/agents/contributing.md`: the `### CI Checks` paragraph names `firmware_build` and `web_interface_checks` as placeholders. Issue 1 rewrites the first half of that sentence and issue 5 the second; the checks table below it gains a row from issues 1, 2, 5 and 7.
- `.claude/agents/*.md` and `docs/agents/folder-structure.md`: issues 2, 5 and 7 each add one `tests/` folder, and issue 9 adds `tests/utils/vendor_list_updater/` to the `firmware` agent's scope.
- `tests/` (the root itself) belongs to `architect`, as the hub's [folder ownership](docs/agents/specs/component-tests/specs.md#folder-ownership) sets out; whichever of issues 2, 5 and 7 lands first creates it.

### Spec fixes

Two inconsistencies the implementation issues would otherwise inherit. Both are fixed in this issue's pull request, alongside the `Status` change:

- `python-utilities.md` links to `firmware-build.md#open-points`, a section that does not exist. The question it refers to — what to do with `utils/arduino-cli-compile.py` — was in fact answered in `firmware-build.md`'s `## Decisions`: the first implementation issue makes it stop with a non-zero status. Repoint the link and reword the sentence to state the decision.
- The hub's `## Order of work` lists eight expected issues and describes #56, #57 and #58 as still to run. Rewrite it with the nine real issues and their numbers.

### Scope boundaries

In scope:

- Creating the nine implementation sub-issues, with their pointers, dependencies and labels.
- Recording the fold-map coverage and the three waivers.
- The hub's `Status`, the Status column in `docs/agents/specs.md`, the hub's `## Order of work`, and the two spec fixes.

Out of scope:

- Any test, CI configuration, local check script or generated file. This issue writes no code.
- The technical content of the spec parts: how a test is written is settled, and changing it needs a new spec enhancement issue, which would move the hub's `Status` back to `Drafting` and re-block the split.
- Folding the spec into `docs/agents/`, which is #60.
- Fixing #40, #43, #46, #50, #67 or #72. The tests record them as pending and the fixes enable them.
- Splitting an implementation issue further. That is an ordinary split, run later on that issue.

### Hand-off to the maintainer

Once issues 1 and 5 have both landed, no placeholder job is left in `.circleci/config.yml`, and `main` can be protected in the GitHub settings so a pull request needs the CircleCI jobs to pass before it can be merged. No issue can do this. Issues 1 and 5 each carry a line asking their pull request to say so when it leaves no placeholder behind.

### Compatibility and hardware impact

This issue changes no code, but it carries two notes forward:

- Issue 8 regenerates the web files, so the device serves web interface 2.6.1. The PROGMEM payload grows from 83,295 to 83,333 bytes (+38 bytes, about 0.05%), with no RAM change, and `data/web/lang/pt-br.lang.gz` is deleted — it was never in `webfiles.h`, so no device ever served it.
- Issue 1 compiles six boards, covering every LED and display type a supported board uses. Every board sits at 86% of the program space and 39% of the RAM today, and no limit is enforced.

No supported board or setting is removed, and the firmware's behaviour does not change.

## Benefits

- The implementation work becomes nine issues the pipeline can pick up, instead of a stale eight-row table inside a spec.
- The work #56, #57 and #58 added stops being orphaned: every refinement has an owner.
- The one change that alters what the device serves is isolated in its own issue, so its diff can be reviewed on its own.
- The coverage record makes it provable that no part of the spec was dropped on the way to implementation.

## Acceptance criteria

- Nine implementation sub-issues exist, linked to this issue as GitHub sub-issues, each carrying the `**Spec hub:**` pointer and labelled `Feature`, `Spawned` and `Spec Implementation`.
- Each sub-issue names its agent(s), its spec part, its blockers and its acceptance criteria, and reads on its own without the parent open.
- The GitHub "blocked by" relationships match the chains above: 3 after 2; 4 after 2 and 3; 6 after 5; 8 after 7; 9 after 7.
- The `## Coverage` table accounts for all seven fold-map units: four covered, three waived with the reasons above, and no gap. Every `Covered by` cell holds a bare issue number after the push.
- The hub's `Status` is `Implementing`, and so is the Status column of the Component tests row in `docs/agents/specs.md`.
- The hub's `## Order of work` lists the nine real issues.
- `python-utilities.md` no longer links to a missing anchor.
- No file under `tests/`, `.circleci/`, `.claude/scripts/`, `esp8266_deauther/` or `web_interface/` is changed.

## How this issue is verified

There is no code to test. The split is checked by reading:

- `gh issue list --label "Spec Implementation"` shows the nine issues, and each body's first line is the pointer.
- The dependency graph matches the chains above.
- The coverage table's row labels match the non-`drop` rows under the hub's `## Fold map`, with every one of them mapped.
- The pull request's diff touches only the hub, `docs/agents/specs.md` and `python-utilities.md`.

## Dependencies

None left. #56, #57 and #58 are closed and the hub's `Status` is `Ready`, which is the split's readiness gate.
