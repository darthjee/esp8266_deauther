# Fix serialcommands.md

Correct the COMMENT and RUN sections (both are wrong about the code's actual behavior) and every reference to the `run` command's signature.

- COMMENT: change "Commands that begin with `#` will be printed out as they are and not be tried to execute." to describe `//` instead, and drop the sentence about the space/position requirement for `#` (those requirements belong to `CLI_INPUT_PREFIX`, the echo prefix, not to comments — do not conflate the two). State plainly that a line starting with `//` is a comment and is printed, not run; keep `#` only in the context of what's echoed back when `serialEcho` is on, matching `docs/agents/functionalities/command-line.md`'s wording ("A line whose first word is `//` is a comment").
- RUN: drop `[-c <continue-time>]` from the signature, both in the Overview list at the top of the file and in the `## RUN` section's own signature line, and remove the sentence describing the continue-mode behavior (`**continue** [-c] (optional, min=1s, default time is 10s): How many seconds until it should run the script again.`). Keep the rest of the RUN description (`Executes script with given filepath.` and the "don't use within a script" warning) unchanged.

## Files to Change

- `serialcommands.md` — COMMENT section (`## COMMENT`), RUN section (`## RUN`), and the RUN line in the top `**Overview:**` list.
