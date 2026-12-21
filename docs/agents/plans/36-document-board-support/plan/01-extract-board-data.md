# Extract the board data

The page's table covers 38 board macros across 18 branches. A table of that size written by hand from a 729-line header drifts: a macro gets copied into the wrong row, or a branch with seven macros loses one. Extract the data mechanically first, then write prose around it.

Write a throwaway script — it is not committed — that reads `esp8266_deauther/A_config.h` and prints, for each `#if`/`#elif` branch of the `// ========== CONFIGS ========== //` section, the macros that select it and every `#define` in its body. Cross-check its output against two other lists in the same run:

- the commented `// #define <BOARD>` selection list at the top of the file, so every listed macro appears in exactly one branch and no branch names a macro that is not listed;
- the `boards` array in `utils/arduino-cli-compile.py`, so the two inventories agree.

The expected result, as the file stands today:

| Check | Expected |
| --- | --- |
| Macros in the selection list | 37, all commented out |
| Plus the uncommented one | `DEFAULT_ESP8266` |
| Branches in the configs section | 18 |
| Listed macros matched by no branch | none |
| Macros in a branch but not in the list | `DEFAULT_ESP8266` only |
| Boards in `arduino-cli-compile.py` | the same 37, without `DEFAULT_ESP8266` |

Any disagreement means the file changed since this plan was written: document what the file says, and do not make the table match the plan.

Keep the extracted per-branch values at hand for step 02 — they are the table's content. Branch 18 is the catch-all (`DEFAULT_ESP8266`, `NODEMCU`, `WEMOS_D1_MINI`, `DSTIKE_USB_DEAUTHER`, `DSTIKE_NODEMCU_07`, `DSTIKE_DEAUTHER_V1`, `DSTIKE_DEAUTHER_V2`, `DSTIKE_DEAUTHER_V3`) and its body is entirely commented out, so those eight boards get their hardware from the fallback section alone: no display, no LED.

## Files to Change

None. The script is throwaway and is not committed.
