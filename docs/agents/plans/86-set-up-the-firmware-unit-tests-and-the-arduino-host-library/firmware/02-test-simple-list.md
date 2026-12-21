# Test SimpleList

Cover `SimpleList` with both item sizes. Use a GoogleTest typed test over two item types, one under 24 bytes and one of 24 bytes or more (for example a struct with a value and padding), because `swap()` copies the small ones and relinks the nodes of the large ones. Assert the two sizes with `static_assert`.

Relies on: [What is tested](../../../specs/component-tests/firmware-unit-tests.md#what-is-tested), [Pending tests](../../../specs/component-tests/firmware-unit-tests.md#pending-tests) and the hub's [Known bugs](../../../specs/component-tests/specs.md#known-bugs).

Cases, on empty, single-item and longer lists where they apply:

- `add` at the end and at an index, `get`, `getFirst`, `getLast`, and out-of-range indexes;
- `replace`;
- `remove` at the start, middle and end, `removeFirst`, `removeLast`;
- `sort`: several orders, duplicates and an already sorted list, read from the start;
- `insert` in a sorted list: before, between and after the items;
- `search`, `binSearch`, `has` and `count` with a match, and what they return without a compare function (`-1`);
- `clear`, `shift`, `pop`, and `moveToEnd` on lists with two or more items.

Take care not to run into the known bugs in the normal cases: `search()` only for values that exist, no `add()` after removing the only item, and no `getLast()` as the first read after sorting large items. `has()` falls back to `search()` on an unsorted list, so test a missing value only on a sorted one.

Pending cases, each written for the correct behavior with `GTEST_SKIP() << "Known bug #67";` as its first line:

- `search()` without a match returns `-1`, also on an empty list;
- `add(0, item)` keeps the rest of the list;
- `insert()` before an item that was just read leaves later reads right;
- `add()` after removing the only item;
- `getLast()` right after sorting large items returns the last item;
- `moveToEnd()` on a single-item list keeps the item, and `clear()` works after it.

Before adding each skip line, run the case once without it to see it fail. `add()` after removing the only item may only fail with `FIRMWARE_TESTS_SANITIZE=ON`.

## Files to Change

- `tests/firmware/simple_list_test.cpp` — new
- `tests/firmware/CMakeLists.txt` — add the test file
