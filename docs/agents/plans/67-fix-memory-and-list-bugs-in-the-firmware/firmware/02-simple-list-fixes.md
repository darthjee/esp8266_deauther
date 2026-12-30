# SimpleList fixes

In `SimpleList.h`:

- `remove()`: when the removed node was the first and no node is left, set `listEnd = NULL`.
- `add(index, obj)`: at index 0, set `newNode->next = listBegin` before replacing `listBegin`. Set `isCached = false`. `index == size()` stays a no-op, as an existing test expects.
- `insert()`: set `isCached = false` after linking the new node.
- `swap()`: set `isCached = false` at the end of the relinking branch.
- `search()`: loop `i` from 0 while `i < listSize`, returning `i` on a match and -1 after the loop.
- `searchNext()`: same loop, starting at `isCached ? lastIndexGot : 0`. This keeps the current behavior of including the last read item.
- `moveToEnd()`: return early when `listSize < 2`, leaving `sorted` unchanged.

Tests:

- `simple_list_test.cpp`: remove the six `GTEST_SKIP` lines, and update the comments that avoid the bugs (in `AddAtAnIndexInsertsWithoutDisturbingOtherItems`, before the `insert` cases, before `HasReturnsFalseForAMissingValueOnASortedList`, and the "Pending" header).
- Add cases for what the pending tests do not cover: `searchNext()` without a match, on an empty list and after a `remove()`; `add(0, item)` right after a read; `has()` with a missing value on an unsorted list.
- `display_menu_test.cpp`: enable `CloningAnAccessPointSavesItsSsidAndGoesToTheShowMenu`.
- `support/radio_fixture.h`: keep replacing the lists (it also resets flags such as `changed`), but rewrite the comment, which cites this bug.

In `docs/agents/testing.md`, remove the three `SimpleList` rows and the display menu clone row from "Pending tests", and update the `radio_fixture.h` bullet, which cites this issue.

## Files to Change

- `esp8266_deauther/SimpleList.h`
- `tests/firmware/simple_list_test.cpp`
- `tests/firmware/display_menu_test.cpp`
- `tests/firmware/support/radio_fixture.h`
- `docs/agents/testing.md`
