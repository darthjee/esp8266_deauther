# Issue: Report every font helper source file to Codacy and add the missing specs

## Description
CircleCI reports coverage to Codacy (see `docs/agents/testing.md#coverage-reporting`), but a source file that no test compiles or loads is left out of the report instead of counting as uncovered, so the percentage (about 87%) is higher than reality.

### Scope

- Every first-party Ruby file of `utils/font_helper/` appears in the report, even when no spec loads it.
- Files under `spec/` are removed from the report.
- `fonts/random/generate.rb` is a one-off generator and is left out.
- Add the missing specs.

Out of scope: a coverage minimum, the reports of the other components, `Rakefile` (not a `.rb` file) and renaming `config/rubycritc.rb`.

## Problem
In the font helper, the local report (246 examples, 99.71%) has two problems:

- files that no spec loads in the RSpec process are missing: `source/font_helper/command/flip_horizontally.rb`, `config/rubycritc.rb` and `font_helper.rb` (the latter only runs in a subprocess);
- the files under `spec/` are counted as covered code.

## Expected Behavior
- `utils/font_helper/coverage/lcov.info` lists every first-party `.rb` file, no file under `spec/` and not `fonts/random/generate.rb`.
- Adding an unloaded `.rb` file makes it appear at 0% (checked by hand).
- RSpec and RuboCop (`source spec`) pass.

## Solution
### Report configuration (`spec/spec_helper.rb`)

- Use SimpleCov's `track_files '**/*.rb'`, so a new source file appears on its own, as uncovered until a spec loads it.
- Add filters for `spec/` and `fonts/random/generate.rb`. Installed gems (`vendor/bundle`) must stay out of the report.

Listing only `{font_helper.rb,config,source}` was rejected: a file added in a new folder would be silently missing again.

### Missing specs

- `FontHelper::Command::FlipHorizontally`: a spec like the one for `FlipVertically`.
- `FontHelper::Command.options` with a scalar argument, the only uncovered line under `source/` (`command.rb:46`).
- `font_helper.rb`: load it in the RSpec process with a stubbed `ARGV`, covering both the `script <path>` and usage branches, so its lines are measured. Keep the existing subprocess specs and add one for a successful `script <path>` run, since only a subprocess catches a missing `require` that `spec_helper` would hide. Merging SimpleCov results from subprocesses was rejected as more complex.
- `config/rubycritc.rb`: a small spec asserting that loading it defines the `rubycritic` Rake task.

One spec file per class is not required: a file already covered by another class's specs needs no new one.

### Documentation

Update `docs/agents/testing.md` to say which font helper files the coverage report lists.

### Edge cases

- If a new spec exposes a bug, follow the [pending tests](https://github.com/darthjee/esp8266_deauther/blob/v2/docs/agents/testing.md#pending-tests) convention: open an issue and leave the spec pending, rather than recording the wrong behavior as expected.
- Unloaded files must keep the absolute `SF:` paths written by `AbsoluteLcovFormatter`.

### Impact

- No change to the font helper's behavior, and no hardware, flash or RAM impact (PC tool only).
- The font helper's percentage may go down, mainly because specs no longer count. No minimum is enforced.
- `.circleci/config.yml` needs no change.

## Benefits
The coverage Codacy shows for the font helper reflects what its specs really exercise, and a new untested file is visible as soon as it is added.
