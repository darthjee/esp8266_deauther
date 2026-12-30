# Fix memory and list bugs in the firmware

## Context

Memory and list bugs in the firmware, found while refining the unit test spec in #56. They were reproduced on a computer, by running the firmware's own code in a test program, or found by reading the code where noted. They have not been reproduced on a device.

## What needs to be done

### Reached by the firmware today

- **`str()` and `keyword()` write one byte past their buffer.** Both (`functions.h`) size the buffer with `strlen_P()`, without room for the final zero that `strcpy_P()` writes. `str()` is used almost everywhere. Reproduced for `str()`; `keyword()` has the same code.
- **Adding to a list after removing its only item writes to freed memory.** `SimpleList::remove()` does not reset `listEnd` when it removes the last remaining item at position 0, so the next `add()` writes to the deleted node. This can happen with saved names, SSIDs and stations.
- **An unknown vendor is read from outside the table.** `searchVendor()` (`functions.h`) reads `data_macs` with the position -1 before checking that the vendor was found. The value is not used, so the result is still correct.

### In code the firmware does not call today

- **`SimpleList::search()` crashes when nothing matches,** and on an empty list. `searchNext()` has the same loop (found by reading).
- **`SimpleList::add(0, item)` loses the list.** The new first node is not linked to the rest.
- **`SimpleList::insert()` can leave a wrong cached position.** After reading an item, inserting another one before it makes the next read return the wrong item.
- **`Stations::remove(ssid)` skips entries.** It removes items while moving forward through the list, so the station after each removed one is not checked.
- **`SimpleList::swap()` can leave a wrong cached position.** With items of 24 bytes or more, `getLast()` right after `sort()` can return the wrong item. Reading the list from the start is correct. The sorted lists hold smaller items on the board, but not on a 64-bit computer, where the unit tests run. Found while refining #86, and reproduced on a computer.
- **`SimpleList::moveToEnd()` loses the item of a single-item list.** The next `clear()`, also called by the destructor, then crashes. Found while refining #86, and reproduced on a computer.

### Expected behavior

- No function reads or writes outside its buffers, or uses freed memory.
- A list works normally after its only item is removed.
- `search()` and `searchNext()` return -1 when nothing matches.
- Adding or inserting an item at any position keeps the whole list, and later reads return the right items.
- Reads after sorting return the right items, and `moveToEnd()` keeps a single-item list unchanged.
- `Stations::remove(ssid)` removes every station of that access point.

## Acceptance criteria

- [ ] The problems above are fixed, and the firmware compiles.
- [ ] If the firmware unit tests already exist, the tests left pending for this issue are enabled.
