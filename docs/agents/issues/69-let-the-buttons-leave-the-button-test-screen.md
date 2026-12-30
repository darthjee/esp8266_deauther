# Let the buttons leave the button test screen

## Context

The button test screen (`DISPLAY_MODE::BUTTON_TEST`) shows the state of the UP, DOWN, A and B buttons. It can only be entered with `screen mode buttontest`. None of the button handlers in `DisplayUI::setupButtons()` (`esp8266_deauther/DisplayUI.cpp`) handle this mode, so no button leaves it. The only way out is `screen mode menu` over serial.

Found by reading the code while documenting the display (#31), not tested on a device.

## What needs to be done

- Firmware: make pressing A or B on the button test screen return to the menu, as the packet monitor and loading screens do.
- Docs: update the display documentation (`docs/agents/functionalities/display.md`) to match.

## Acceptance criteria

- [ ] A button press leaves the button test screen and returns to the menu.
- [ ] The display documentation (`docs/agents/functionalities/display.md`) is updated to match.
