# Stop a failed name edit from deleting the entry

`Names::replace()` calls `remove(num)` before validating the new MAC address, so an invalid MAC deletes the existing entry while still printing that it was replaced. `Names::add()` has the matching half of the bug: it prints "added" even when an invalid MAC meant nothing was actually added.

Both already call `internal_add(String macStr, ...)`, which calls `strToMac()` — `strToMac()` (`functions.h`) already prints `F_ERROR_MAC` ("ERROR: MAC address invalid") and returns `false` on an invalid MAC, so no new error message is needed. The bug is that `internal_add(String, ...)` is `void` and silently returns on that failure, so its caller has no way to know whether the MAC parsed.

Fix:

1. Change `Names::internal_add(String macStr, String name, String bssidStr, uint8_t ch, bool selected)` to return `bool` — `false` immediately if `strToMac(macStr, mac)` fails (its current early return), `true` otherwise.
2. In `Names::add(String macStr, ...)`: only print `N_ADDED` and set `changed = true` when `internal_add(...)` returns `true`; otherwise print nothing further (the `F_ERROR_MAC` from `strToMac()` already told the user why).
3. In `Names::replace(int num, String macStr, ...)`: call `internal_add(...)` (with the new MAC) **before** `remove(num)`, and only call `remove(num)` — then print `N_REPLACED` and set `changed = true` — when it returned `true`. On failure, leave the existing entry untouched and print nothing further.

Note `internal_add(uint8_t* mac, ...)` (the pointer overload, used elsewhere with an already-parsed MAC) is unaffected — it has no MAC string to validate and stays `void`.

## Files to Change

- `esp8266_deauther/Names.h` — change the `String`-overload `internal_add` declaration's return type from `void` to `bool`.
- `esp8266_deauther/Names.cpp` — update `internal_add(String, ...)` to return the `strToMac()` result; update `add(String, ...)` and `replace()` to check that return value before printing success and before `replace()`'s `remove()` call.
