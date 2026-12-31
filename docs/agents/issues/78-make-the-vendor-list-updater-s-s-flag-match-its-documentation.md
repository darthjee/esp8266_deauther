# Make the vendor list updater's -s flag match its documentation

## Context

`utils/vendor_list_updater/README.md` documents the `-s`/`--small` flag of `update_manuf.py` as:

> The -s option is for creating a limited list of the top 1000 vendors. That is enough for most devices and it makes the list fit in 512kb.

The code does not do that. `generate_lists` sorts `tempVendors` by how many OUIs use each vendor and reverses it, but the line that actually truncated the list is commented out:

```python
    if small:
        tempVendors.sort(key=lambda x: x[1])
        tempVendors.reverse()
        #tempVendors = tempVendors[:1000]
```

So `-s` only reorders the vendor table; every vendor and every MAC prefix still reaches `oui.h`. The reordering on its own has no useful effect, because `data_macs` carries an explicit index into `data_vendors` either way.

Confirmed while enhancing #58: run against the same input, `-s` and no `-s` produce vendor lists of identical length, differing only in order.

## Impact

- The README promises a size reduction the script never delivers, so anyone regenerating `oui.h` with `-s` to fit a 512 KB board gets the full list instead. The committed `esp8266_deauther/oui.h` is about 1.5 MB of source.
- `oui.h` guards the list with `#define ENABLE_MAC_LIST`, which can be commented out to drop it entirely, so there is a working all-or-nothing escape hatch but no middle ground.

## What needs to be done

Decide between the two readings and make the code and the README agree:

- **Restore the cut.** Uncomment the truncation, make the count a flag argument rather than a magic number, and state the real figure in the README. Note the inline comment says 1000 while the commented-out code says `[:1000]` and an older comment in the repo mentions 10 000 — whichever is chosen has to be measured against a 512 KB build rather than assumed.
- **Correct the README.** Describe `-s` as ordering vendors by how many OUIs use them, and drop the top-1000 and 512 KB claims. If the ordering has no purpose either, remove the flag.

Either way, keep `#58`'s test for the current behaviour in step with the decision: `tests/utils/vendor_list_updater/test_update_manuf.py` asserts both that `-s` reorders by frequency and that it does not shorten the list.

## Acceptance criteria

- `utils/vendor_list_updater/README.md` describes what `-s` actually does.
- If the truncation is restored, the limit is measured against a 512 KB board and the resulting `oui.h` is regenerated and committed.
- The vendor list updater tests cover the chosen behaviour and pass.

## Dependencies

None to start. If the vendor list updater tests from #54's implementation issue 8 land first, this issue updates them instead of adding new ones.

## Scope boundaries

In scope: the `update_manuf.py` CLI and `generate_lists()` behavior, the updater README and generated `oui.h` workflow, pytest coverage for the chosen behavior, and the generated firmware documentation.

Out of scope: changing manufacturer lookup correctness, renaming vendor strings, changing MAC-prefix encoding, removing `ENABLE_MAC_LIST`, changing the Wireshark source URL, or changing unrelated Python utilities. The full list remains available when `-s` is omitted.

## Chosen solution

Restore truncation and preserve the existing `-s` form for compatibility:

- Make `-s`/`--small` an optional positive integer value, using `1000` when no value is supplied: `-s`, `-s 1000`, and `--small=500` are valid forms.
- Sort vendors by descending OUI/use count before truncating.
- Truncate both the vendor table and the generated MAC-prefix table consistently: every retained vendor remains in `data_vendors`, and `data_macs` contains only prefixes whose vendor is retained.
- Define the default limit as a named constant, not a buried magic number.
- Keep the full-list path exactly when `-s`/`--small` is omitted.

A 1000-vendor default is the documented historical target. It must not be claimed to fit a 512 KB board until a real generated list and firmware build are measured. If the measured limit differs, change the default and README together; otherwise keep 1000.

Alternative rejected: document `-s` as sorting only. Sorting has no lookup benefit because `data_macs` stores explicit vendor indexes, so it makes the flag misleading and provides no memory reduction.
Alternative rejected: remove `-s`. That would fix its absence but discard an existing, useful compatibility option and the README's limited-list feature.
Alternative rejected: choose an arbitrary hard-coded limit for all vendors. The result would remain architecture-specific and easy to drift.

## Edge cases

- `-s` with no argument: use the named default of 1000.
- `-s 0`, negative values, or non-integer values: reject through `argparse` before downloading or writing a file.
- A limit larger than the vendor count: produce the complete list, not an error or partial sentinel.
- An empty or malformed source file: preserve the existing pre-write behavior and avoid partially corrupting `oui.h`.
- A vendor name shorter or longer than eight characters: keep the existing 8-byte/truncated-name format.
- Vendor count exceeding 255 after truncation: retain the existing little-endian vendor-index encoding.
- Duplicate vendor names: continue counting and generating one entry per normalized short name, with each prefix mapped to that entry.

## Backward compatibility

- Existing `python3 update_manuf.py -o <output> -s` calls keep working and should select 1000 vendors.
- Calls without `-s` retain the full list.
- `-u`/`--url` remains usable with both full and small modes.
- The generated header structure and `ENABLE_MAC_LIST` guard remain unchanged.

## Testing strategy

Update `tests/utils/vendor_list_updater/test_update_manuf.py` to cover:

- `-s` with no argument selects the 1000 most-used vendors in descending order.
- `--small=500` or `-s 500` selects 500 and proves MAC rows are regenerated against the truncated vendor list.
- `-s 0` and negative/non-integer values fail at argument parsing.
- `-s` larger than the fixture vendor count returns the full list.
- Full mode remains unshortened.
- Every MAC row has an index that still points to a retained vendor.

Run the utility pytest suite and verify the generated fixture/header behavior. If upstream data is accessible, run the updater and compile the relevant 512 KB board target before committing `oui.h`; if not, do not claim the board fit is measured.

## Hardware impact

The small mode reduces PROGMEM and source-size usage by omitting lower-frequency vendors and their prefixes. The exact flash/RAM effect depends on the real vendor count and board binary. No board pins or display behavior change.

## Performance and security considerations

Truncation is computed once while regenerating a local development file, not at firmware runtime. Sorting and truncation are bounded by the downloaded vendor count. Continue using ASCII-truncated vendor names and no dynamic allocation in the firmware. The updater should not write a partial output if source parsing fails.

## Documentation cleanup

Update `utils/vendor_list_updater/README.md` to explain:

- `-s` can be used alone for the default 1000-vendor limit or with a positive count.
- Omitting `-s` produces the full list.
- Vendors are ordered by OUI frequency and only the top selected vendors and their prefixes are emitted.
- No 512 KB claim unless a measured build proves it.

Update `docs/agents/functionalities/development-tools/vendor-list-updater.md` to replace the known mismatch and describe both full and small modes. Update tests that currently assert “small but no shortening” and remove #78 from known mismatch documentation when fixed.
