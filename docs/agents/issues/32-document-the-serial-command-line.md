# Issue: Document the serial command line

## Description

Document how serial commands are received and run, covering the CLI framework — connecting over serial, the command queue, delays, script execution, the autostart script and the web `/run` bridge. The individual commands stay in `serialcommands.md`; this doc covers the machinery that reads and dispatches them.

### Files

- `docs/agents/functionalities/command-line.md`
- `docs/agents/functionalities.md`: turn the "Serial command line" row into a link

### What to cover

- Connecting over serial, and the settings that enable it (`serialInterface`, `serialEcho`)
- The command queue, delays, and running several commands or a script file
- The autostart script (`/autostart.txt`)
- How the web interface uses the same commands through `/run`

Main sources: `CLI.{h,cpp}`, `wifi.cpp`.

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface), **How it works**, **Related files and settings**, **Limitations**.

### Scope

- Only documentation files change. Bugs found while documenting go in separate issues.
- Link to `serialcommands.md` and `settings.md` for the command and settings references instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.

## Solution

### Edge cases to document

- The command queue only runs when no scan or attack is active (`CLI::update()` skips the queue while `scan.isScanning()` or `attack.isRunning()`).
- Each command input is capped at 512 characters (`runCommand` loop limit).
- `;;` separates multiple commands on one line; `\;;` escapes a literal `;;`.
- Quoted strings (`"..."`) are supported in arguments; a backslash escapes the next character.
- Comments start with `#` and are printed but not executed.

### Autostart details

- Default path: `/autostart.txt`.
- Default content (created if missing): `scan -t 5s` followed by `sysinfo`.
- File format: one command per line; each line is added to the queue.
- Runs on boot before serial input is processed.
- Can be overridden at compile time by passing a different path to `CLI::load(filepath)`.

### Web `/run` endpoint

- `GET /run?cmd=<command>` responds `200 OK` then calls `cli.exec(input)` — the same execution path as serial.
- Brief mention is enough here; deeper coverage belongs in the web interface functionality doc.
- Note that anyone connected to the AP can run commands through `/run` (no authentication; the AP itself is the access boundary).

### CLI settings

Two settings in the `cli` group, both defaulting to `true`:

| Setting | Key | Effect |
|---------|-----|--------|
| `serialInterface` | `cli.enabled` | Enables/disables the serial command line |
| `serialEcho` | `cli.serial_echo` | Echoes executed commands back to serial output |

Both are readable and writable via `get`/`set` serial commands.

### Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/command-line.md`.
- Every statement about behavior has been checked against the current code.
- All relative links resolve.

### Dependencies

Depends on the sub-issue "Create the functionalities documentation hub", which creates `functionalities.md` and the template. It does not depend on the other functionality sub-issues.
