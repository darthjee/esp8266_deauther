# Plan: Document the serial command line

Issue: [32-document-the-serial-command-line.md](../issues/32-document-the-serial-command-line.md)

## Overview

Create the functionality documentation for the serial command line, following the template used by existing functionality docs (scanning, attacks, clock, etc.). The doc covers the CLI framework — how commands reach the firmware and how they are dispatched — not the individual commands themselves (those stay in `serialcommands.md`).

## Context

The serial command line is the firmware's primary text interface: commands arrive over UART serial or through the web interface's `GET /run?cmd=<command>` endpoint, are parsed by `CLI::runCommand()`, and either execute immediately or enter a FIFO queue. On boot, `/autostart.txt` is loaded and queued. Two settings control the interface: `serialInterface` (enabled, default `true`) and `serialEcho` (echo commands, default `true`). The existing functionality docs under `docs/agents/functionalities/` follow a consistent template with sections **What it does**, **How to use it**, **How it works**, **Related files and settings**, and **Limitations**.

## Implementation Steps

### Step 1 — Create `docs/agents/functionalities/command-line.md`

Write the functionality doc using the established template:

- **What it does**: the CLI reads serial input and dispatches commands; it also processes commands from the web `/run` endpoint and from script files.
- **How to use it**: connecting over serial (baud rate, any terminal), the web `/run?cmd=` endpoint (brief — deeper coverage in the web interface doc), and note that the display has no direct CLI interaction.
- **How it works**: describe the main flow through `CLI::update()` (reads serial → `exec()` → `runLine()` → `runCommand()`), the command queue (FIFO, runs only when no scan or attack is active), `;;` as the command separator with `\;;` escape, the 512-character input cap, quoted string support, comment lines (`#`), the `delay` command and its effect on queuing, the autostart script (`/autostart.txt`, default content `scan -t 5s\nsysinfo\n`, created if missing via `checkFile`), and `execFile()` for running script files.
- **Related files and settings**: `CLI.h`, `CLI.cpp`, `wifi.cpp` (for the `/run` endpoint), link to `serialcommands.md` for the command reference and `settings.md` for the full settings reference. List the two CLI settings (`serialInterface`, `serialEcho`) with their keys and defaults.
- **Limitations**: the command queue is blocked while a scan or attack is running; input is capped at 512 characters per command; the `/run` endpoint has no authentication (the AP itself is the access boundary).

Link to `serialcommands.md` and `settings.md` rather than repeating their content. Cross-reference other functionality docs where relevant (scanning, attacks).

### Step 2 — Link from `docs/agents/functionalities.md`

In the "Interfaces and device" table, turn the "Serial command line" row into a link:

```markdown
| [Serial command line](functionalities/command-line.md) | Runs commands and scripts over serial. |
```

## Files to Change

- `docs/agents/functionalities/command-line.md` — new file: the serial command line functionality doc
- `docs/agents/functionalities.md` — add a link to the new doc in the "Serial command line" table row

## Notes

- The `CLI::disable()` method has a bug (sets `enabled = true` instead of `false`) — filed as issue #73; the doc should describe the intended behavior (disabling the serial interface) and not the bug.
- No CI checks apply to documentation-only changes.
- The dependency on the functionalities hub issue is already satisfied — `functionalities.md` exists and follows the template.
