# Firmware Plan: Fix the display cursor jumping up after removing an SSID by holding A

Main plan: [plan.md](plan.md)

## Context

In `esp8266_deauther/DisplayUI.cpp`, `DisplayUI::setup()` builds `ssidListMenu` with `createMenu(&ssidListMenu, &showMenu, ...)`. When `changeMenu()` opens this menu it first adds a `[BACK]` node (index 0), then the menu's `build` lambda runs and adds, in order: `CLONE APs` (index 1), the `*RANDOM MODE` toggle (index 2), one node per saved SSID (`ssids.getName(i)`, indices `3 .. 3 + ssids.count() - 1`), and finally `REMOVE ALL` (index `3 + ssids.count()`).

Each SSID node's hold handler is:

```cpp
addMenuNode(&ssidListMenu, [i]() {
    return ssids.getName(i).substring(0, ssids.getLen(i));
}, [this, i]() {
    selectedID = i;
    changeMenu(&ssidMenu);
}, [this, i]() {
    ssids.remove(i);
    changeMenu(&ssidListMenu);
    ssidListMenu.selected = i;
});
```

`i` is the SSID's index within the `ssids` collection (0-based, no offset), but `ssidListMenu.selected` is a menu-entry index, where SSID entries start at 3. Setting `selected = i` therefore always lands 3 entries too high in the menu: holding A on the first SSID (`i = 0`) selects entry 0, `[BACK]`, instead of entry 3, the SSID that slid into that slot (or `REMOVE ALL` when no SSID remains there). This is the only place in `DisplayUI.cpp` that assigns `<menu>.selected` directly from a list index (confirmed by searching for `.selected =` in the file); the AP/station/name list menus instead open a separate detail menu (`apMenu`/`stationMenu`/`nameMenu`) on hold, so they aren't affected.

`ssids.remove(i)` runs before `changeMenu(&ssidListMenu)` rebuilds the menu, so by the time `ssidListMenu.selected` is assigned, the SSID list already has one fewer entry and the rebuilt menu already reflects the removal (the entry that was after the removed SSID — or `REMOVE ALL`, if the removed SSID was last — now sits at menu index `i + 3`).

The test `DisplayMenuTest.CursorStaysInPlaceAfterHoldingAnSsidToRemoveIt` in `tests/firmware/display_menu_test.cpp` (line 573) already encodes the expected behavior for removing the first of two SSIDs, but is currently skipped with `GTEST_SKIP() << "Known bug #163";`.

## Implementation Steps

### Step 1 — Select the SSID's menu-entry position, not its list index

In `esp8266_deauther/DisplayUI.cpp`, in the SSID list's per-entry hold handler (around line 267), change:

```cpp
ssidListMenu.selected = i;
```

to offset by the three fixed entries that precede the SSIDs in the rebuilt menu (`[BACK]`, `CLONE APs`, `*RANDOM MODE`):

```cpp
ssidListMenu.selected = i + 3;
```

This keeps the removal (`ssids.remove(i)`), the menu rebuild (`changeMenu(&ssidListMenu)`), and persistence untouched, and only fixes which rebuilt entry ends up selected. It naturally covers every edge case from the issue without extra clamping, because the rebuilt menu already has one fewer SSID entry when `selected` is assigned:
- Removing a first/middle SSID: the following SSID (or `REMOVE ALL`) is now at index `i + 3`, which becomes selected.
- Removing the last SSID: `REMOVE ALL` shifts down into index `i + 3` (where `i` is `ssids.count()` after removal), which becomes selected.
- Removing the only SSID: `REMOVE ALL` is at index `0 + 3 = 3` in the now-empty list (`[BACK]`, `CLONE APs`, `*RANDOM MODE`, `REMOVE ALL`), which becomes selected.

`ssidListMenu.selected` is a `uint8_t` (declared on the `Menu` struct in `DisplayUI.h`); `i + 3` stays well within range for any realistic SSID count, consistent with the existing unguarded `selected = i` assignment it replaces.

### Step 2 — Enable the regression test and cover the remaining edge cases

In `tests/firmware/display_menu_test.cpp`:

1. Remove the `GTEST_SKIP() << "Known bug #163";` line from `TEST_F(DisplayMenuTest, CursorStaysInPlaceAfterHoldingAnSsidToRemoveIt)` so the existing case (two SSIDs, hold on the first, expect `"epsilon"` under the cursor) runs and passes.
2. Extend that test (or add sibling `TEST_F(DisplayMenuTest, ...)` cases next to it) to cover the edge cases named in the issue that aren't exercised yet:
   - Holding on the *last* of several SSIDs leaves the cursor on `"REMOVE ALL"`.
   - Holding on the *only* SSID leaves the cursor on `"REMOVE ALL"` (distinct from the existing `HoldingAnSsidRemovesIt` test above it, which only checks the resulting entry list, not the cursor position).
   - Optionally, a middle SSID among three, to confirm the entry that slides up is selected.

Follow the existing style in this test file: build the menu with `ssids.add(...)`, `openList("SSIDs ")`, `holdOn("<name>")`, then assert with `cursor()` (or `entries()` where a full entry list is clearer).

## Files to Change

- `esp8266_deauther/DisplayUI.cpp` — fix the SSID hold-to-remove handler to select the SSID's rebuilt menu-entry index (`i + 3`) instead of its raw list index (`i`)
- `tests/firmware/display_menu_test.cpp` — unskip `CursorStaysInPlaceAfterHoldingAnSsidToRemoveIt` and add cases for removing the last and the only SSID

## CI Checks

- `tests/firmware/`: `.claude/scripts/check_firmware_tests.sh` (CI job: `firmware_tests` in `.circleci/config.yml`)
- `esp8266_deauther`: `arduino-cli compile --fqbn deauther:esp8266:generic esp8266_deauther` (CI job: `firmware_build` in `.circleci/config.yml`), to confirm the firmware still compiles; the change is a one-line arithmetic fix with no new includes or API usage, so no compile impact is expected

## Notes

- Scope is intentionally narrow, matching the issue's chosen approach: only the cursor-selection line in the SSID hold-to-remove handler changes. `REMOVE ALL`, tap-to-open/detail behavior (`ssidMenu`), and the AP/station/name list menus are untouched.
- The magic offset `3` mirrors the menu's actual build order (`[BACK]`, `CLONE APs`, `*RANDOM MODE`, then SSIDs); if that build order in `setup()` ever changes, this offset must be updated alongside it. No named constant exists for it today, and introducing one is out of scope per the issue (avoid changing generic menu behavior or layout).
- No changes to saved SSID data, settings, other list menus, or other boards; display-navigation only.
