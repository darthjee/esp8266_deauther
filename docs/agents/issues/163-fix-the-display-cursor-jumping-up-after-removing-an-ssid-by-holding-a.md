## Description

Holding A on an SSID in the display's SSID list removes it, and the cursor jumps three entries up instead of staying where the removed SSID was.

The hold action in `DisplayUI::setup()` sets `ssidListMenu.selected = i`, the index of the SSID in the list. The menu has three entries before the SSIDs (`[BACK]`, `CLONE APs` and `RANDOM MODE`), so the entry index is `i + 3`.

## Steps to reproduce

1. Save two SSIDs.
2. On the display, open SELECT, then SSIDs.
3. Hold A on the first SSID.

The cursor is on `[BACK]`. Reproduced on a computer with the firmware unit tests, not on a device.

## Expected behavior

After removing an SSID, the cursor stays at the removed SSID's menu position: the following entry moves into that position and is selected. If the removed SSID was last, the next menu entry (currently `REMOVE ALL`) is selected. The cursor must remain on a valid menu entry.

## Scope and chosen approach

Fix only the cursor selection in the SSID hold-to-remove flow in `esp8266_deauther/DisplayUI.cpp`. Preserve the existing removal, menu rebuild, and persistence behavior.

Use the SSID's menu-entry position, not its index within the SSID collection, when restoring `ssidListMenu.selected`. In the current menu, the SSID entries start at index 3. This is preferred over changing generic menu behavior or altering the menu layout: the defect is the local mismatch between a list index and a menu-entry index.

Out of scope: changing tap-to-open/detail behavior, `REMOVE ALL`, other list menus, or general cursor policy.

## Edge cases

- Removing the first, a middle, or the last SSID selects the entry now occupying that menu position.
- Removing the only SSID leaves a valid selection (currently `REMOVE ALL`).
- Rebuilding the menu must retain the existing `[BACK]`, `CLONE APs`, and `RANDOM MODE` entries and their behavior.

## Compatibility and impact

This is a display-navigation bug fix only. It does not change saved SSID data, settings, commands, or behavior on other boards; it should not affect flash/RAM use or performance in a meaningful way. No security impact is expected. The issue has only been reproduced in host tests, so hardware-specific impact is not known or expected.

## Testing strategy

- Enable and pass `CursorStaysInPlaceAfterHoldingAnSsidToRemoveIt` in `tests/firmware/display_menu_test.cpp`.
- Verify first/middle/last removal (including a single SSID) leaves the cursor on a valid entry at the removed entry's position.
- Run the firmware unit-test check and compile the firmware.
- A physical-device test is optional; the behavior is covered through the host display UI tests.

## Files

- `esp8266_deauther/DisplayUI.cpp`
- `tests/firmware/display_menu_test.cpp`

## Notes

Found while testing the display UI (#137). The test `DisplayMenuTest.CursorStaysInPlaceAfterHoldingAnSsidToRemoveIt` in `tests/firmware/` is written for the expected behavior and skipped with this issue number.

## Acceptance criteria

- The expected cursor behavior above holds, including removal of the last/only SSID.
- The skipped test is enabled and passes; add cases for any edge behavior not already covered.
- The firmware compiles.

## Autonomous decisions

- **Scope boundaries:** fix only the cursor selection in the SSID hold-to-remove flow in `esp8266_deauther/DisplayUI.cpp`, preserving removal, menu rebuild, and persistence behavior (already stated in the issue's "Scope and chosen approach").
- **Alternative solutions:** use the SSID's menu-entry offset (`i + 3`) rather than changing generic menu behavior or the menu layout, since the defect is the local index/menu-entry mismatch, not a problem with menus in general (already stated in the issue).
- **Edge cases:** confirmed the `i + 3` fix naturally covers first/middle/last and only-SSID removal without extra clamping — removing the list's last SSID shifts `REMOVE ALL` down into slot `i + 3`, and removing the only SSID leaves `REMOVE ALL` at slot `0 + 3`, both already the behavior the issue's "Edge cases" section expects.
- **Backward compatibility:** no change to saved SSID data, settings, commands, or other boards' behavior; this is a display-navigation bug fix only (already stated in the issue's "Compatibility and impact").
- **Testing strategy:** enable the existing skipped `CursorStaysInPlaceAfterHoldingAnSsidToRemoveIt` test, add coverage for any edge case not already exercised, and verify via the firmware host tests and compile check (already stated in the issue's "Testing strategy").
- **Performance & security considerations:** not applicable beyond what's already stated — no meaningful flash/RAM/performance impact and no security impact, since the fix only changes which menu index is selected after a removal.
- **Hardware impact:** applies uniformly to every board with a display, since the cursor-index bug lives in shared menu logic in `DisplayUI.cpp`, not in board- or display-specific code; no flash/RAM impact is expected given the fix only changes an assigned index (assumption: hardware-specific behavior has only been verified through host tests, as the issue's "Compatibility and impact" section already notes).
