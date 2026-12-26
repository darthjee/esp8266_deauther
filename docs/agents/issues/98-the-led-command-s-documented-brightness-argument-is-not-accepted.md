# Issue: The led command's documented brightness argument is not accepted

## Description

The command index in `serialcommands.md` lists the LED command in two forms that take a trailing brightness argument:

```text
- `led <r> <g> <b> [<brightness>]`
- `led <#rrggbb> [<brightness>]`
```

`CLI.cpp` accepts neither. Both branches match on an exact token count — `list->size() == 4` for the RGB form and `list->size() == 2` for the hex form — so passing a brightness makes the token count 5 or 3, no branch matches, and the command falls through to the generic parse error. `led::setColor()` takes only `(r, g, b)`; brightness is a compile-time constant, `LED_MODE_BRIGHTNESS` in `A_config.h`, with no runtime setter at all.

The `## LED` section further down the same file already documents only `led <r> <g> <b>` and `led <#rrggbb>`, so the file disagrees with itself: the index promises an argument the reference section never mentions.

## Problem

The index is the part of `serialcommands.md` people read when looking up syntax, and the failure is a bare parse error that does not say which argument was wrong. Anyone scripting the LED hits it on the first attempt.

## Expected Behavior

The documentation matches the code: every mention of the `[<brightness>]` argument is removed, leaving `led <r> <g> <b>` and `led <#rrggbb>`. The known-issue entry about this contradiction is removed from the status LED documentation. There is no behavior change.

Adding a runtime brightness argument is the alternative, but it is a feature, not a fix — it would need a settings field and a per-LED-type path, since brightness is applied differently for RGB, NeoPixel/DotStar and MY92xx and not at all for digital LEDs. That is out of scope here; this issue only corrects the documentation.

## Solution

### Files

- `serialcommands.md` — the two `led` entries in the command index.
- `esp8266_deauther/CLI.cpp` — the comments above the two `led` branches (comments only).
- `docs/agents/functionalities/status-led.md` — the known-issue entry that links to this issue.

### Considerations

- **Edge cases:** none. A command with an extra brightness argument keeps failing with the generic parse error; improving that message is not part of this issue.
- **Backward compatibility:** unaffected, since only documentation and comments change.
- **Testing:** `git grep -nF '<brightness>' -- . ':!docs/agents/plans' ':!docs/agents/issues'` returns nothing. No new tests are needed; the existing CI checks cover the comment-only change in `CLI.cpp`.
- **Performance and security:** not relevant.
- **Hardware impact:** none. No board or display is affected, and flash and RAM usage do not change.

### Notes

Found while scoping the status LED documentation for #35. The documentation page describes current behavior and links here.

Related to #74 (correct the serial command line documentation), which covers the command reference more broadly; this one is a single self-contained contradiction inside the same file.

### Acceptance criteria

- Neither `led` entry in the command index of `serialcommands.md` shows a brightness argument.
- The index and the `## LED` section of that file state the same two forms.
- The comments above the `led` branches in `CLI.cpp` show no brightness argument.
- `docs/agents/functionalities/status-led.md` no longer lists this contradiction as a known issue.
