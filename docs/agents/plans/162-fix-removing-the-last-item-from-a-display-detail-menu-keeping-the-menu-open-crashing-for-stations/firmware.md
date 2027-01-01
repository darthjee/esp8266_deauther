# firmware Plan: Fix removing the last item from a display detail menu keeping the menu open, crashing for stations

Main plan: [plan.md](plan.md)

## Context

`DisplayUI::setup()` wires the `REMOVE` action of `apMenu`, `stationMenu` and `nameMenu` to the identical three-statement shape (`DisplayUI.cpp`): remove the item from its backing collection by `selectedID`, remove the matching node from the parent list menu (`apListMenu`/`stationListMenu`/`nameListMenu`), then call `goBack()`. `goBack()` calls `changeMenu(currentMenu->parentMenu)`, i.e. `changeMenu(&apListMenu)` etc. `changeMenu()` (`DisplayUI.cpp:876-899`) intentionally `return`s without doing anything when the target is one of these three list menus and its backing collection's `count()` is now `0` — it never changes `currentMenu`, so the display stays on the detail menu whose `selectedID` no longer exists.

For access points and names, the detail menu's other node getters (`Accesspoints::getSSID`, `Names::getMacStr`) guard with `check()` and return an empty `String()` for an out-of-range id, so the stuck menu merely shows blank/stale rows. For stations, `DisplayUI.cpp`'s Pkts node calls `*stations.getPkts(selectedID)` unguarded; `Stations::getPkts()` (`Stations.cpp:201-205`) returns `NULL` once `selectedID` is out of range, so the very next `drawMenu()` pass dereferences `NULL` and crashes.

`showMenu` (`DisplayUI.h:168`, built `DisplayUI.cpp:136-149`) is the existing fallback destination: navigating to it is `changeMenu(&showMenu)`, already used elsewhere (e.g. the AP CLONE action). None of the three collections expose an `isEmpty()`; `changeMenu()` itself already relies on `count() == 0`, so the fix can reuse each collection's `count()` right after `.remove(selectedID)`.

## Implementation Steps

### Step 1 — Navigate to SHOW MENU when the removed item was the last one

Add a small private `DisplayUI` helper that the three `REMOVE` lambdas call instead of `goBack()` directly, e.g.:

```cpp
void DisplayUI::goBackOrShowMenu(int remainingCount) {
    if (remainingCount > 0) {
        goBack();
    } else {
        changeMenu(&showMenu);
    }
}
```

Update each `REMOVE` lambda to pass the collection's post-removal count:

- `apMenu`'s `REMOVE` (`DisplayUI.cpp:309-313`): after `accesspoints.remove(selectedID); apListMenu.list->remove(apListMenu.selected);`, call `goBackOrShowMenu(accesspoints.count());` instead of the bare `goBack();`.
- `stationMenu`'s `REMOVE` (`DisplayUI.cpp:356-360`): after `stations.remove(selectedID); stationListMenu.list->remove(stationListMenu.selected);`, call `goBackOrShowMenu(stations.count());` instead of the bare `goBack();`.
- `nameMenu`'s `REMOVE` (`DisplayUI.cpp:388-392`): after `names.remove(selectedID); nameListMenu.list->remove(nameListMenu.selected);`, call `goBackOrShowMenu(names.count());` instead of the bare `goBack();`.

Do not touch `changeMenu()`'s empty-list refusal, the SSID menu's separate `REMOVE` action (`DisplayUI.cpp:405-409`), or `REMOVE ALL` (which already calls `goBack()` from the list menu itself, whose parent is `showMenu`, so it is unaffected by this change).

Because `changeMenu(&showMenu)` rebuilds `currentMenu` to `showMenu` immediately (synchronously, within the same `REMOVE` handler call), the very next `drawMenu()` frame reads `showMenu`'s own nodes, never the removed detail item — this is what prevents the station `getPkts(selectedID)` `NULL` dereference.

### Step 2 — Enable the three pending regression tests

In `tests/firmware/display_menu_test.cpp`, delete the `GTEST_SKIP() << "Known bug #162";` line (and its now-stale preceding comment on the station test, `// Run as written, the next frame dereferences a null pointer.`) from:

- `RemovingTheLastAccessPointLeavesItsMenu` (currently around line 272-282)
- `RemovingTheLastStationLeavesItsMenu` (currently around line 385-396)
- `RemovingTheLastNameLeavesItsMenu` (currently around line 473-483)

No other change to these tests is expected — their existing assertions (`ASSERT_EQ(0, <collection>.count())` and the cursor landing on `showMenu`'s "APs" row) already encode the expected fixed behavior.

## Files to Change

- `esp8266_deauther/DisplayUI.h` — declare the new private `goBackOrShowMenu(int remainingCount)` helper.
- `esp8266_deauther/DisplayUI.cpp` — implement the helper; update the `apMenu`, `stationMenu` and `nameMenu` `REMOVE` lambdas to call it instead of the bare `goBack()`.
- `tests/firmware/display_menu_test.cpp` — remove the `GTEST_SKIP()` lines (and the stale comment) from the three pending tests so they run and assert the fixed behavior.

## CI Checks

- `esp8266_deauther`: `.claude/scripts/check_firmware.sh` (CI job: `firmware_build`)
- `tests/firmware`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests`)

## Notes

- Keep `RemovingAnAccessPointGoesBackToTheList`, `RemovingAStationGoesBackToTheList` and `RemovingANameGoesBackToTheList` passing unchanged — they guard the "items remain" branch (`goBack()` still taken when `remainingCount > 0`).
- The station crash is specifically caused by `DisplayUI.cpp`'s Pkts node lambda calling `*stations.getPkts(selectedID)` without a null check; this plan avoids the crash by never re-rendering the stale detail menu rather than by guarding that dereference, per the issue's scope (fix navigation, not `changeMenu()`'s empty-list semantics).
- No persisted data format, web interface, command behavior, or public API changes are involved.
