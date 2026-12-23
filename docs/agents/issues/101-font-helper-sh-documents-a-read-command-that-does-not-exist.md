# Issue: font_helper.sh documents a read command that does not exist

## Description

`utils/font_helper/font_helper.sh` advertises a command that does not exist and hides the two that do.

Found while documenting the font helper for #37.

## Problem

`font_helper.sh` accepts `dev`, `script` and `help`, and defaults to `help` when called with no argument. Its `help` function prints:

```text
Helper to generate font arrays

Usage: ./font_helper.sh read [filename]
```

There is no `read` command: the `case` has no `read` branch, and `font_helper.rb` only acts on `script` (`case ARGV.first when 'script'`), silently exiting 0 for anything else. So:

- `./font_helper.sh read fonts/crypt_36/script.yml` matches no branch and does nothing, with no message and exit code 0.
- The help text never mentions `script`, the command that actually runs a font script, or `dev`, which opens a shell in the container.

## Expected Behavior

- `help` lists the commands that exist: `dev`, `script <path>` and `help`.
- An unknown command prints the help (or an error) and exits non-zero instead of doing nothing silently.

## Solution

### Scope
- In scope: the help text and command dispatch in `font_helper.sh`, the unknown-command branch in `font_helper.rb`, specs for both, and `docs/agents/functionalities/font-helper.md` (remove the old help text and the matching entry under Limitations).
- Out of scope: running the tool without Docker, the font script commands, validating the contents of a `script.yml`, and migrating to `docker compose` v2.

### Alternative solutions
- Do not implement a `read` command: nothing needs it, so the help text is corrected instead.

### Behavior
- `help`, or no argument, prints the usage to stdout and exits 0. It lists `dev`, `script <path>` and `help`, each with a one-line description.
- An unknown command in `font_helper.sh` prints an error naming the command, followed by the usage, to stderr and exits 1.
- `font_helper.rb` gets an `else` branch: it prints the usage (`ruby font_helper.rb script <path>`) to stderr and exits 1.

### Edge cases
- `script` without a path prints an error and the usage to stderr and exits 1, without starting a container.
- The path given to `script` is passed to Ruby as its own argument (no `bash -c` string built from `$*`), so paths with spaces or shell metacharacters are not split or interpreted.
- A failing script run keeps propagating its non-zero exit code.

### Backward compatibility
- `dev`, `script <path>` and `help` keep working as before. The only change is that invalid calls now fail instead of exiting 0 silently.

### Testing strategy
- RSpec specs under `utils/font_helper/spec/`, run by the existing `font_helper_tests` CI job. They run `font_helper.sh` and `font_helper.rb` as subprocesses and check output and exit code, with a stub `docker-compose` on `PATH` so that no Docker is needed.

### Hardware impact
- None: this is a development tool, and neither the firmware nor the generated fonts change.

### Files

- `utils/font_helper/font_helper.sh`
- `utils/font_helper/font_helper.rb`: the `case ARGV.first` with no `else`
- `utils/font_helper/spec/`: new specs
- `docs/agents/functionalities/font-helper.md`

### Acceptance criteria

- `./font_helper.sh help` and `./font_helper.sh` with no argument list `dev`, `script` and `help`, with `script`'s argument.
- `./font_helper.sh read foo` no longer exits 0 without output.
- `docs/agents/functionalities/font-helper.md` agrees with the new help text.
