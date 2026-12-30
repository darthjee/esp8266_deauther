# Plan: Check that the firmware font arrays still match the font helper scripts

Issue: [103-check-that-the-firmware-font-arrays-still-match-the-font-helper-scripts.md](../../issues/103-check-that-the-firmware-font-arrays-still-match-the-font-helper-scripts.md)

## Overview
Add `.claude/scripts/check_fonts.sh`, which regenerates each installed font in a temporary copy of `utils/font_helper/fonts/` and diffs it against the array in `OLEDDisplayFonts.h`, then run it in CircleCI and document it.

## Context
The arrays are copied by hand from each `output.txt`. The check is cross-cutting (CI, check scripts, docs) and needs no change inside `utils/font_helper/` or the firmware.

## Implementation Steps

### Step 1 - Check script and CI job
Write `.claude/scripts/check_fonts.sh` (bash 3.2 compatible):

- A `folder:ArrayName` mapping, with `crypt` marked as not installed (`-`). A folder under `fonts/` with no mapping fails the check.
- Copy `fonts/` to a `mktemp -d` folder removed on exit, delete the copied `output.txt` files, and run each script there, so the committed files are never written.
- By default run through `docker-compose run --rm` with the temporary folder mounted over `/home/app/app/fonts`. With `FONT_HELPER_RUNNER=host` (CI, already inside a Ruby image) run `bundle exec ruby font_helper.rb` in a temporary copy of the font helper.
- Extract each array body and `diff -u` it against the regenerated output, reporting every mismatch before exiting 1.

Add a `font_arrays` job to `.circleci/config.yml`, on `darthjee/circleci_ruby_331:1.2.0`, in the `test` workflow.

### Step 2 - Documentation
Update `docs/agents/functionalities/font-helper.md` (drop the drift limitation and the manual procedure), `docs/agents/contributing.md` (CI Checks table and summary) and `docs/agents/testing.md`.

## Files to Change
- `.claude/scripts/check_fonts.sh` - new check script
- `.circleci/config.yml` - new job
- `docs/agents/functionalities/font-helper.md`, `docs/agents/contributing.md`, `docs/agents/testing.md` - describe the check

## CI Checks
- `utils/font_helper/`, `OLEDDisplayFonts.h`: `.claude/scripts/check_fonts.sh` (CI job: `font_arrays`)
- `.circleci/`: `circleci config validate`
