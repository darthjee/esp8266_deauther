# Font Helper Plan: Report every font helper source file to Codacy and add the missing specs

Main plan: [plan.md](plan.md)

## Overview
All changes are in `utils/font_helper/`. The tool's behavior does not change.

## Context
No spec loads `source/font_helper/command/flip_horizontally.rb` or `config/rubycritc.rb`, `font_helper.rb` only runs in a subprocess, and the files under `spec/` count as covered code.

## Implementation Steps

### Step 1 — Configure the report
In `spec/spec_helper.rb`, keep the formatter setup and give `SimpleCov.start` a block with `track_files '**/*.rb'`, `add_filter %r{^/spec/}` and `add_filter '/fonts/random/generate.rb'`. SimpleCov must still start before the library is required.

This was tried on a throwaway copy: 36 files listed, all with absolute `SF:` paths, and about 94% of lines covered before any new spec.

### Step 2 — Add the missing specs
- `spec/font_helper/command/flip_horizontally_spec.rb`: modeled on `flip_vertically_spec.rb`, with expected characters in `spec/support/fixtures/horizontal_flipped_images/`. Work out the expected images by hand (mirrored columns), not by copying the command's output.
- `spec/font_helper/command_spec.rb`: cover `Command.options` with a scalar argument (`command.rb:46`).
- `spec/font_helper_rb_spec.rb`: add in-process examples that `load` `font_helper.rb` with a stubbed `ARGV`, for the `script <path>` and usage branches (the usage branch calls `exit 1`, so expect `SystemExit`). Keep the subprocess examples and add one successful `script <path>` subprocess run. Use a script that writes to a temporary directory.
- `spec/config/rubycritc_spec.rb`: `require 'rake'`, `load` the config and assert `Rake::Task.task_defined?('rubycritic')`. Also cover the `rescue LoadError` branch by making the `require` raise.

## Files to Change
- `utils/font_helper/spec/spec_helper.rb` — track every Ruby file and filter specs and the generator
- `utils/font_helper/spec/font_helper/command/flip_horizontally_spec.rb` — new
- `utils/font_helper/spec/support/fixtures/horizontal_flipped_images/*.pbm` — new
- `utils/font_helper/spec/font_helper/command_spec.rb` — scalar argument case
- `utils/font_helper/spec/font_helper_rb_spec.rb` — in-process and successful subprocess runs
- `utils/font_helper/spec/config/rubycritc_spec.rb` — new

## CI Checks
- `utils/font_helper`: `docker-compose run --rm font_helper_tests bundle exec rspec` (CI job: `font_helper_tests`)
- `utils/font_helper`: `docker-compose run --rm font_helper_tests bundle exec rubocop source spec` (CI job: `font_helper_checks`)

## Notes
- After the change, check `coverage/lcov.info`, and by hand that a new unloaded `.rb` file shows up at 0%.
- If a new spec exposes a bug, leave it pending with a new issue's number instead of recording the wrong behavior.
