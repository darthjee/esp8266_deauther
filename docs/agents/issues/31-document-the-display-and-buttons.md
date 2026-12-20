## Description

Document the display interface: how to navigate it and which screens it has.

## Files

- `docs/agents/functionalities/display.md`
- `docs/agents/functionalities.md`: turn this functionality's name into a link

## What to cover

- The menu tree and what each button does in each screen
- The screens, including the intro and the button test
- The display timeout, and turning the display on and off
- The debug message helper added by this fork (`DEBUG_DISPLAY`)

Main sources: `DisplayUI.{h,cpp}`, `A_config.h`.

Use the template sections, leaving out any that do not apply: **What it does**, **How to use it** (display, serial command line, web interface), **How it works**, **Related files and settings**, **Limitations**.

The clock and packet monitor screens have their own docs (`clock.md` and `packet-monitor.md`, already merged): link to them instead of describing them.

## Scope

- Only documentation files change. Bugs found while documenting go in separate issues.
- Link to `serialcommands.md` and `settings.md` for the command and settings references instead of repeating them. If they disagree with the code, document what the code does and report the mismatch in a separate issue.

## Decisions

Settled by reading `DisplayUI.{h,cpp}`, `A_config.h` and `CLI.cpp`.

### Structure and scope

- One file, `docs/agents/functionalities/display.md`, not a hub: the display has no per-option files like the clock does. The menu tree goes in one text tree, with the dynamic lists (access points, stations, names, SSIDs) described once instead of per entry.
- Out of scope: pin wiring and display controller setup. These belong to "Board support", which has no file yet, so mention it without a link until it exists.
- Link, do not describe: [clock](../functionalities/clock.md) (the CLOCK menu entries and the clock screens' buttons), [packet monitor](../functionalities/packet-monitor.md), [scanning](../functionalities/scanning.md) (the SCAN menu), [attacks](../functionalities/attacks.md) (the ATTACK menu), [target lists](../functionalities/target-lists.md) and [SSID list](../functionalities/ssid-list.md) (the SHOW menu). The clock and packet monitor docs already exist, so the "once they exist" condition is met.

### What to document, as the code does today

- **Navigation.** In a menu, UP and DOWN move the cursor and wrap at both ends, A runs the selected entry (a long press, 800 ms, runs its hold action when it has one), B goes back. Every menu below the main one gets a `[BACK]` entry first, with the cursor starting on the entry after it. Long entries scroll horizontally. A list menu (access points, stations, names) does not open while its list is empty.
- **Buttons per screen.** Packet monitor and scan loading: UP and DOWN change the channel in the monitor only, A and B stop and return to the menu. Clock screens: link to the clock docs. Intro and button test: no button does anything.
- **Boards with three buttons.** `BUTTON_B` defaults to 255, which the button library treats as "not wired" and never sets up. Only two board definitions in `A_config.h` set it. On the others, B-only actions are unavailable and the `[BACK]` entry is the way back.
- **Intro.** The intro is the first screen when the display is enabled. After 2.5 s, once no scan is running, it switches to the random clock display.
- **Button test.** Shows the state of UP, DOWN, A and B. It is only reachable with `screen mode buttontest` and no button leaves it: `screen mode menu` returns to the menu.
- **Display on and off.** `screen on` and `screen off` (see `serialcommands.md`). The setting `displayInterface` enables the display at boot, and `displayTimeout` (default 600 s) turns it off after that long without a button press. A press while it is off only wakes it up, it does not act on the screen. The timeout cannot trigger in the first `displayTimeout` seconds after boot.
- **`DEBUG_DISPLAY`.** A compile-time define in `DisplayUI.h`, added by this fork in #20. When defined (it is, by default) `DisplayUI::showDebugMessage(String)` draws a message on the first display row. Nothing calls it today, so document it as an available helper to use from code while debugging, not a visible feature.
- **LED entry.** The `LED` entry in the main menu exists only on boards that define `HIGHLIGHT_LED`, and toggles the highlight LED.

### Known mismatches (report as separate issues, not fixed here)

- `settings.md` says `displayTimeout` 0 disables the timeout. In `DisplayUI::update()` a value of 0 makes the display turn off right away and wake only through `screen on`. Tracked in #68.
- No button leaves the button test screen. Tracked in #69.
- B does not leave the clock display screens: already tracked in #62.

In `display.md`, describe the current behavior and add a "Known mismatches" list under **Limitations** linking these three issues, as `packet-monitor.md` does.

### Verification

Every behavior statement is checked against the code, not on a device. Say so in a short note, as the packet monitor doc does.

## Acceptance criteria

- The files listed above exist and follow the template.
- `docs/agents/functionalities.md` links to `docs/agents/functionalities/display.md`.
- Every statement about behavior has been checked against the current code.
- All relative links resolve.

## Dependencies

Depends on the sub-issue "Create the functionalities documentation hub", which creates `functionalities.md` and the template. It does not depend on the other functionality sub-issues.
