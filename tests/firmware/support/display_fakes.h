// What the fake OLEDDisplay (display_fakes.cpp) was asked to do, and the clock
// of the buttons.
#pragma once

#include <string>
#include <vector>

#include <Arduino.h>

#include "src/esp8266-oled-ssd1306-4.1.0/OLEDDisplay.h"

namespace fake {
  struct Text {
    int x;
    int y;
    std::string text;
    const uint8_t* font;
    OLEDDISPLAY_TEXT_ALIGNMENT alignment;
  };

  struct Line {
    int x0, y0, x1, y1;
  };

  struct Display {
    std::vector<Text> texts;  // drawn since the last clear()
    std::vector<Line> lines;  // drawn since the last clear()

    const uint8_t* font                  = nullptr;
    OLEDDISPLAY_TEXT_ALIGNMENT alignment = TEXT_ALIGN_LEFT;
    int contrast                         = -1;

    // Calls since the last reset.
    int inits  = 0;
    int clears = 0;  // one per frame
    int ons    = 0;
    int offs   = 0;
    int flips  = 0;
  };

  extern Display display;

  // What the buttons' millis() returns (button_host.h).
  extern uint32_t buttonClock;
}  // namespace fake
