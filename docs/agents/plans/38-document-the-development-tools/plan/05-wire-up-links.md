# Wire up links and fix board-support.md

Two small edits, both mechanical:

## `docs/agents/functionalities.md`

In the "Tools" table, turn the unlinked row into a link, matching every other row's shape:

```diff
-| Development tools | Build the firmware and generate its embedded files. |
+| [Development tools](functionalities/development-tools.md) | Build the firmware and generate its embedded files. |
```

## `docs/agents/functionalities/board-support.md`

Two edits to the same file:

1. Replace the placeholder sentence (currently ending "...are part of the Development tools functionality (not documented yet).") with a real link, sibling-relative (same folder, no `../`):

   ```diff
   -Running the compile script, its output folder and the release binaries are part of the Development tools functionality (not documented yet).
   +Running the compile script, its output folder and the release binaries are part of the [Development tools](development-tools.md) functionality.
   ```

2. Fix the now-inaccurate "This is what `utils/arduino-cli-compile.py` and CI do." sentence (found while discussing #38; see `compile-script.md`'s own write-up for the same fact in full) — CI does **not** call that script; it compiles directly with `arduino-cli`:

   ```diff
   -Leave the file untouched and pass `-D<BOARD>` in `build.extra_flags` against the generic `deauther:esp8266:generic` target. This is what `utils/arduino-cli-compile.py` and CI do.
   +Leave the file untouched and pass `-D<BOARD>` in `build.extra_flags` against the generic `deauther:esp8266:generic` target. This is what `utils/arduino-cli-compile.py` does; CI compiles the same way but directly with `arduino-cli`, not through that script.
   ```

   Re-read the surrounding paragraph after editing to make sure the sentence still flows; adjust wording if the exact diff above doesn't fit the live text verbatim (re-check against the current file before editing — this plan was written from a point-in-time read).

Do these only after steps 01–04 exist, since the new link target (`development-tools.md`) must exist for the link to resolve (acceptance criterion: "all relative links resolve").

## Files to Change

- `docs/agents/functionalities.md` — link the "Development tools" row.
- `docs/agents/functionalities/board-support.md` — link the placeholder, fix the "and CI" claim.
