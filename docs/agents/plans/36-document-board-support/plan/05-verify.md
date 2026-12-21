# Verify the page

The acceptance criteria are checkable; check them rather than assume them.

1. **Table completeness.** Re-run step 01's extraction against the finished page: all 18 branches have a row, all 38 board macros appear, and each appears exactly once. This is the criterion most likely to fail after editing.
2. **Numbers.** Every count the prose states (38 macros, 37 in the selection list, 37 in the compile script, 18 branches) matches the extraction.
3. **Claims against code.** Spot-check each derivation the page describes — `USE_LED`/`USE_DISPLAY`, the 255 pin convention, the `RESET_BUTTON` derivation, `LED_NEOPIXEL` from the channel-order macros — against the fallback section of `A_config.h`, not against this plan.
4. **Links.** Every relative link in the new page and in the four edited files resolves to a file that exists. The page's own links reach `../functionalities.md`, the sibling pages, `docs/agents/specs/component-tests/firmware-build.md` and the root `settings.md`; check each.
5. **No stale placeholder.** `grep -rn "not documented yet" docs/agents/functionalities*` returns no hit that refers to board support. The remaining hits — the font helper and the development tools — belong to #37 and #38 and stay.
6. **Template shape.** The page uses only the template's section names, in the template's order, with the inapplicable ones left out.

Then, per `docs/agents/contributing.md`, state the affected folders and their checks: only `docs/agents/` is touched, and its checks table row does not exist because no automated check covers documentation. Nothing to run.

## Files to Change

None. Verification only; fix whatever it turns up in the file that owns it.
