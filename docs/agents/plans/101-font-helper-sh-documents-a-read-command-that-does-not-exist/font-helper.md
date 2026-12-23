# font-helper Plan: font_helper.sh documents a read command that does not exist

Main plan: [plan.md](plan.md)

## Shared contracts

Produce the calls, exit codes and usage text listed in the [main plan](plan.md#shared-contracts). The `architect` documents them as written there.

## Implementation Steps

### Step 1 — Fix the dispatch
In `font_helper.sh`:
- Replace the `help` function's body with the usage text of the shared contract.
- Default to `help` with `COMMAND=${1:-help}`, and only `shift` when there is an argument.
- Add a `*)` branch that prints `Unknown command: <command>` and the usage to stderr, then exits 1.
- In `script`, when no path is given, print an error and the usage to stderr and exit 1 before calling `docker-compose`.
- Call `docker-compose run font_helper ruby font_helper.rb script "$1"`, with no `bash -c` and no `$*`, so that the path stays one argument. It must remain the last command of the branch, so that its exit code is the script's.

In `font_helper.rb`, add an `else` branch to `case ARGV.first` that prints `Usage: ruby font_helper.rb script <path>` to stderr and exits 1.

### Step 2 — Add specs
Run both entry points as subprocesses (`Open3.capture3`) and assert stdout, stderr and exit status:
- `font_helper.sh`: no argument, `help`, an unknown command (`read foo`), `script` without a path, `script` with a path containing spaces, and a failing run keeping its exit code.
- `font_helper.rb`: no argument and an unknown command.

For the `.sh` specs, put a stub executable named `docker-compose` in a temporary directory at the front of `PATH`. It records its arguments, one per line, and exits with a chosen code. No spec may call the real Docker, and the specs that expect no container must assert that the stub was not called. Run the `.rb` specs with `RbConfig.ruby`, not through its `/usr/local/bin/ruby` shebang.

## Files to Change
- `utils/font_helper/font_helper.sh` — usage text, unknown command, missing path, argument passing
- `utils/font_helper/font_helper.rb` — `else` branch
- `utils/font_helper/spec/font_helper_sh_spec.rb` — new
- `utils/font_helper/spec/font_helper_rb_spec.rb` — new

## CI Checks
- `utils/font_helper`: `.claude/scripts/check_font-helper.sh` from the repo root (CI jobs: `font_helper_tests`, `font_helper_checks`)

## Notes
- RuboCop also checks `spec`, so the new files must pass `rubocop-rspec` (string `describe`, example length, expectations per example).
- SimpleCov does not measure the subprocesses; that is expected.
