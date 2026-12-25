# Test menus and buttons

Navigate with the buttons and assert on the drawn rows and on the state of the lists, `scan` and `attack`.

- Every menu's entries, in both the empty and filled states: main, scan, show, attack, clock, the four list menus and the four detail menus.
- What each entry does: scans, packet monitor, select, deselect, remove, clone, random mode, WPA2 toggle, attack flags, start and stop, clock modes, highlight LED.
- Cursor wrapping in both directions, `[BACK]`, pages of more than five entries, list menus not opening when empty.
- Click and hold of the four buttons in each display mode, including the hold intervals (250 ms for up and down, 800 ms for A), and buttons while the display is timed off.
- Pending: #62 (B on the clock display screens), #69 (no button leaves the button test screen).

## Files to Change
- `tests/firmware/display_menu_test.cpp` — menu content and actions
- `tests/firmware/display_button_test.cpp` — button handling per mode
- `tests/firmware/CMakeLists.txt` — add both to the display executables
