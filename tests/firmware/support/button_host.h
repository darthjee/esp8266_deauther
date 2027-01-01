// Force-included into the button library's Button.cpp only, in the display
// executables, so the tests control the time the buttons see.
#pragma once

#ifdef __cplusplus
#include <Arduino.h>

namespace fake {
  extern uint32_t buttonClock;  // display_fakes.cpp
}

#define millis() fake::buttonClock
#endif
