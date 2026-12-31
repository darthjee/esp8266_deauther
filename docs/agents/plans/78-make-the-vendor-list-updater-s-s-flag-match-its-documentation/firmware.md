## Overview

`-s`/`--small` becomes an optional positive integer (`-s`, `-s 500`, `--small=500`; 1000 when no value is given) that keeps only the most-used vendors and their MAC prefixes. Without the flag the output is the same as today.

## Context

In `utils/vendor_list_updater/update_manuf.py` the flag only sorts `tempVendors` by use count; the truncating line is commented out. The loop that builds `macs` already keeps only prefixes whose vendor is in `vendors`, so truncating `tempVendors` shortens both tables consistently, with indexes into the retained list.

Measurements taken during planning (`arduino-cli` 1.6.1, `deauther:esp8266` 2.7.5, `-DNODEMCU`, sketch copied to a temporary directory). The "today" lists were generated from the current upstream file with a temporary, uncommitted parser patch (see Notes).

| `oui.h` | Vendors | Prefixes | Sketch size (`eesz=4M1M`) | `eesz=512K` (max 499,696 bytes) |
| --- | --- | --- | --- | --- |
| Committed | 15,029 | 24,754 | 824,784 | does not link |
| Today, full | 18,346 | 40,574 | 930,448 | does not link |
| Today, `-s` (1000) | 1,000 | 22,393 | 700,736 | does not link |
| `ENABLE_MAC_LIST` off | 0 | 0 | 580,768 | does not link |

The build without any list is already about 81 KB over the largest 512 KB layout (`512K`, no file system). No value of `-s` can make this board fit, so:

- The 1000 default stays, as the documented historical target. It is not presented as a 512 KB fit.
- `esp8266_deauther/oui.h` is not regenerated or changed. The issue's criterion asks for a regenerated `oui.h` backed by a 512 KB measurement; the measurement shows there is no fitting list to commit. Committing a 1000-vendor list would only remove vendor names from the boards, on which the full committed list already fits. The PR must say this explicitly.

## Implementation Steps

### Step 1 - Truncate the list and update the tests (one commit)

In `update_manuf.py`:

- Add a named constant, `DEFAULT_SMALL_LIMIT = 1000`.
- Add a small `positive_int` helper for `argparse` that rejects zero, negative and non-integer values.
- Declare `-s`/`--small` with `nargs='?'`, `const=DEFAULT_SMALL_LIMIT`, `default=None`, `type=positive_int` and `metavar='N'`. Fix the help text, which says "10 000 macs".
- Make `generate_lists()` take the limit (`None` means the full list). When it is set, keep the existing sort and reverse (so tie order does not change) and replace the commented-out line with `tempVendors = tempVendors[:limit]`. A limit above the vendor count then returns every vendor without special handling.
- Leave parsing, name truncation, index encoding and `generate_files()` untouched.

In `test_update_manuf.py`:

- Replace the "without shortening" test, and update the calls that pass `small=False`/`True`.
- Option parsing: omitted gives `None`; `-s` gives 1000; `-s 500` and `--small=500` give 500; `-s 0`, `-s -1`, `-s abc` and `-s 1.5` raise `SystemExit`.
- Invalid values through `main()` leave the output file unwritten.
- A limit below the fixture's vendor count keeps the most-used vendors, drops the other vendors' prefixes, and every MAC row index points to the right retained vendor.
- A limit above the vendor count returns the full list.
- The default of 1000 and the value 500 need more vendors than the fixture has: generate a manuf file with more than 1000 vendors in `tmp_path` (some with two or more OUIs) and check the vendor count, descending order and MAC rows.
- Full mode stays unshortened and in first-seen order (already covered).

### Step 2 - Update the updater README (one commit)

In `utils/vendor_list_updater/README.md`, explain that `-s` alone keeps the 1000 vendors with the most OUIs, that `-s N`/`--small=N` sets another positive count, that only those vendors' prefixes are written, and that omitting `-s` writes the full list. Remove the "fits in 512kb" claim; say that `-s` reduces flash use but does not by itself make the firmware fit a 512 KB board.

## Files to Change

- `utils/vendor_list_updater/update_manuf.py` - optional limit and truncation.
- `tests/utils/vendor_list_updater/test_update_manuf.py` - cover the new behaviour.
- `utils/vendor_list_updater/README.md` - describe `-s`.
- `docs/agents/functionalities/development-tools/vendor-list-updater.md` - **handled by the architect.** Describe both modes in "How to use it" and "How it works", remove the three #78 mentions (How it works, Related files, Limitations), and record the two upstream limitations from Notes.

Not changed: `esp8266_deauther/oui.h`, the firmware and the firmware tests.

## CI Checks

- `utils_tests` (CircleCI): `.claude/scripts/check_utils.sh`

No firmware files change, so the firmware jobs need no local run.

## Notes

- The script's default URL (`code.wireshark.org`) no longer resolves, so it only works with `-u`. The current file is at `https://www.wireshark.org/download/automated/data/manuf`.
- That file cannot be converted by the current script: its `/36` entries (five colon-separated parts) pass the "not 6 octets" check and raise `ValueError` in `generate_files()`, before the output is opened. Its columns are also space-padded, which the parser does not strip. This happens with and without `-s`.
- Fixing the URL and the parser is out of scope (the issue excludes the URL and lookup changes) and deserves a follow-up issue. Until then, `oui.h` cannot be regenerated from upstream with the committed script.
- A future regeneration also has to check the `searchVendor` expectations in `tests/firmware/functions_test.cpp`, which depend on the contents of `oui.h`.
- `oui.h` was last changed in commit `24d9043` (2018-03-24, "Version 2.0"). The history does not record how it was generated; its 15,029 vendors show it was not cut to 1000.
- The PR should say that the firmware is unchanged and nothing was tried on hardware.
