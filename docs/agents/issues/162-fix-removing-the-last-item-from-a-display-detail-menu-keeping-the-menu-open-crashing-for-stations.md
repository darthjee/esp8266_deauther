## Description

Removing the only access point, station or saved device name from its detail menu leaves the display on that item's menu. The next frame still reads the removed item; for a station this dereferences the `NULL` returned by `stations.getPkts()` and crashes.

The `REMOVE` actions in `apMenu`, `stationMenu` and `nameMenu` (`DisplayUI::setup()`) remove the item from the backing collection and its list menu, then call `goBack()`. `changeMenu()` intentionally refuses to open an empty access point, station or name list. When the removed item was the last one, that refusal leaves the detail menu current instead of navigating away.

## Steps to reproduce

1. Have exactly one station listed.
2. On the display, open SELECT, then Stations.
3. Hold A on the station to open its menu.
4. Click REMOVE.

The station case crashes on the next frame. With exactly one access point or saved name, the detail menu remains on screen. This was reproduced with the firmware unit tests, not on hardware.

## Expected behavior

After removing a detail-menu item:

- If the collection still has items, return to its list as today.
- If the removed item was the last one, leave the detail menu and return to SHOW MENU. Do not render or read data from the removed item.

This uses the existing behavior that empty AP, station and name lists cannot be opened, rather than changing the navigation behavior for empty lists.

## Scope

In scope:

- Fix the remove actions for access points, stations and saved device names in `DisplayUI`.
- Enable and pass the three pending `DisplayMenuTest` cases for removing the last access point, station and name.
- Preserve navigation to the list when removing an item while other items remain.

Out of scope:

- Changing `changeMenu()` to allow opening empty lists.
- Changing the behavior of REMOVE ALL, other menu actions, or SSID removal.
- General refactoring of the display menu system or changes to list storage.

## Solution direction

After removal, choose the destination based on whether the relevant collection is empty: navigate to SHOW MENU when it is empty, otherwise use the existing return-to-list behavior. Apply the same policy to APs, stations and names so they behave consistently. Keep the existing list-node removal in sync with the backing collection, and ensure navigation happens before another frame can render the removed detail item.

An alternative is to allow the empty parent list to open. That would broaden navigation semantics and require deciding how all empty lists behave; it is unnecessary here because SHOW MENU already displays the collection counts and is the existing fallback when the list is empty. Always returning to SHOW MENU would also avoid the crash, but would unnecessarily change the established behavior when other items remain.

## Edge cases and compatibility

- Removing the last item from each of the three collections must leave the detail menu safely; the next display update must not access the removed item.
- Removing one item when multiple remain must still return to that collection's list, with its remaining entries intact.
- Removing an item in one collection must not affect the other collections.
- No persisted data format, web interface, command behavior, or public API changes are intended. The change is limited to display navigation after removal.

## Impact

This is a display UI safety and navigation fix. No additional persistent storage, radio activity, or dependencies are needed. Runtime and memory impact should be negligible; no board-specific hardware behavior is intended to change. The bug is observable on the host test build and must also be checked by compiling the firmware; it has not yet been reproduced on physical hardware.

## Testing

- Enable and pass `DisplayMenuTest.RemovingTheLastAccessPointLeavesItsMenu`, `RemovingTheLastStationLeavesItsMenu` and `RemovingTheLastNameLeavesItsMenu` in `tests/firmware/display_menu_test.cpp`.
- Keep the existing tests for removing a non-last AP, station or name passing.
- Run `.claude/scripts/check_firmware_tests.sh` and `.claude/scripts/check_firmware.sh`.

## Acceptance criteria

- Removing the last AP, station or saved name returns to SHOW MENU and subsequent display updates do not read the removed item or crash.
- Removing an item when others remain returns to the corresponding list as before.
- The three pending tests are enabled and pass, and the firmware compiles.

