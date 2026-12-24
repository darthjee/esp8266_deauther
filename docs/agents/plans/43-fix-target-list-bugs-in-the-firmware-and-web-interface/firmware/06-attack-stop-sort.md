# Restore sort order when an attack stops

`Attack::start()` (`Attack.cpp`) sorts the access points and stations by channel (`accesspoints.sortAfterChannel()`, `stations.sortAfterChannel()`) before an attack runs. `Attack::stop()` never sorts them back, so after an attack the lists stay in channel order instead of their usual order (signal strength for access points, packet count for stations). Since an entry's ID is its list position, anything that read an ID before the attack — a loaded scan page, a saved command — now acts on a different entry.

The default order is already restored elsewhere in the same file with a simple two-line call: `Attack::start(bool, ...)`'s no-mode-error branch calls `accesspoints.sort(); stations.sort();` before `stop()`. Reuse exactly that pair inside `stop()` itself, so every path that stops an attack restores the order, not just the no-mode-error one.

Fix: add `accesspoints.sort(); stations.sort();` inside `Attack::stop()` (when `running` was `true`, alongside its other state resets).

## Files to Change

- `esp8266_deauther/Attack.cpp` — in `Attack::stop()`, add calls to `accesspoints.sort()` and `stations.sort()` so the lists return to their default order (signal strength / packet count) once the attack stops.
