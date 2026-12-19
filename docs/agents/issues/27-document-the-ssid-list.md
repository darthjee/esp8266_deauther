## Description

Document the list of network names used by the beacon and probe tests.

## Files

- `docs/agents/functionalities/ssid-list.md`
- `docs/agents/functionalities.md`: turn this functionality's name into a link

## What to cover

- Adding, editing and removing SSIDs, with or without WPA2, and clones
- Cloning the selected access points
- Random mode and its interval
- Where the list is stored (`ssids.json`)

Main sources: `SSIDs.{h,cpp}`, `DisplayUI.cpp`, `CLI.cpp`, `web_interface/ssids.html`.

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface), **How it works**, **Related files and settings**, **Limitations**.

## Scope

- Only documentation files change. Bugs found while documenting go in separate issues.
- Link to `serialcommands.md` and `settings.md` for the command and settings references instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.

## Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/ssid-list.md`.
- Every statement about behavior has been checked against the current code.
- All relative links resolve.

## Dependencies

Depends on the sub-issue "Create the functionalities documentation hub", which creates `functionalities.md` and the template. It does not depend on the other functionality sub-issues.


## Decisions from enhancement

- **Scope:** a single file, `ssid-list.md`, with no sub-files. Unlike the target lists, the SSID list is one list without separate options. Beacon and probe attacks are described only as consumers of the list; the Attacks functionality is out of scope.
- **Structure:** follow the template sections. Under **How to use it**, group by interface (display, serial command line, web interface) and cover add, edit, remove, clone and random mode in each. Plain text "Attacks" until that page exists; link `serialcommands.md` and `settings.md`.
- **Behaviors to document and verify against the code:**
  - The list holds at most 60 entries (`SSID_LIST_SIZE`). Adding to a full list is refused unless forced, in which case the oldest entry is removed.
  - Names are cut to 32 bytes. Names added with several clones, and edited names, are padded to 32 characters with spaces, no-break spaces and zero-width spaces, so clones are distinct. The original length is kept in the third field.
  - `clones` is capped at 60. Cloning the selected access points splits the free room (or all 60 with force) evenly among them; an access point's encryption becomes WPA2 on or off.
  - Random mode replaces all 60 entries with random 32-character names and random WPA2 flags every interval (in seconds). Turning it off empties the list.
  - Storage: `/ssids.json`, shaped `{"random":<bool>,"ssids":[["name",<wpa2>,<length>],...]}`, saved on change and loadable from or savable to another file.
- **Edge cases and backward compatibility:** document the file format and the behaviors above; no migration notes (the format has no versions).
- **Testing:** each statement checked against the code by reading it, and a link check over the new and changed files.
- **Security:** open the page with the authorized-use warning used by the sibling pages.
- **Hardware:** no board-specific behavior; nothing to add.
