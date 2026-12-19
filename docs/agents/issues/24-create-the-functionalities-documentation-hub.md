# Issue: Create the functionalities documentation hub

## Description

`docs/agents/` documents the structure and architecture of the repository, but not what it does. Create the entry point for that documentation, so that each functionality can then be documented in its own file.

## Solution

Create `docs/agents/functionalities.md` with these parts, in this order, so that readers find the functionalities before the writing rules.

### 1. Introduction

One short paragraph: what the hub is for, and that `architecture.md` covers how the code is organized.

### 2. Functionalities

All 14 functionalities, listed from the start in three tables with the columns **Functionality** and **Summary**:

| Group | Functionalities, with the file each one will have |
|-------|---------------------------------------------------|
| WiFi testing | Scanning (`scanning.md`), Target lists (`target-lists.md`), SSID list (`ssid-list.md`), Attacks (`attacks.md`), Packet monitor (`packet-monitor.md`) |
| Interfaces and device | Clock (`clock.md`), Display and buttons (`display.md`), Serial command line (`command-line.md`), Web interface (`web-interface.md`), Settings and persistence (`settings.md`), Status LED (`status-led.md`), Board support (`board-support.md`) |
| Tools | Font helper (`font-helper.md`), Development tools (`development-tools.md`) |

- Each summary is one line, checked against the current code.
- Names are plain text until their file exists, so there are never broken links. Each functionality sub-issue turns its own name into a link. A note above the tables says that a name without a link is not documented yet.
- The WiFi testing group states that these functionalities are only for networks and devices the user owns or is authorized to test.

### 3. Layout

- Each functionality has its own file, `docs/agents/functionalities/<name>.md`, with `<name>` in kebab case.
- A functionality with several options is itself a hub: `docs/agents/functionalities/<name>.md` gives the overview and links to one file per option in `docs/agents/functionalities/<name>/`.

### 4. Templates

Functionality file. Sections that do not apply are left out:

- **What it does**: purpose and visible behavior.
- **How to use it**: from the display, the serial command line and the web interface.
- **How it works**: the main classes and the flow between them, without repeating the code.
- **Related files and settings**: source files and the settings that affect it.
- **Limitations**: known constraints, including board or display requirements.

Hub file: an overview, whatever the options share, and a table linking to each option. Option files use the functionality template and cover only what is specific to that option.

### Changes to existing files

- `AGENTS.md` and `.claude/agents/architect.md`: add `functionalities.md` to their documentation tables.
- `docs/agents/contributing.md`: add to the definition of done that a PR that changes a functionality also updates its file in `docs/agents/functionalities/`, if it has one, and that a new functionality is added to the hub.

## Scope

- Only documentation files change.
- The functionality files themselves are written in the other sub-issues of the epic. Do not create empty placeholder files for them.
- `docs/agents/flow.md` is out of scope.

## Acceptance criteria

- `docs/agents/functionalities.md` exists, with the four parts above and all 14 functionalities.
- `AGENTS.md` links to it, and the table in `.claude/agents/architect.md` lists it.
- `docs/agents/contributing.md` has the rule for keeping the functionality files current.
- All relative links resolve.

## Dependencies

None. Every other functionality sub-issue depends on this one, so it should be done first.
