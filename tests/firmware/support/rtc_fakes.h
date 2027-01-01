// The time of the fake DS3231 (rtc_fakes.cpp).
#pragma once

#include <vector>

#include <Arduino.h>

namespace fake {
  struct Rtc {
    uint8_t hour   = 0;
    uint8_t minute = 0;
    uint8_t second = 0;

    std::vector<bool> clockModes;  // every setClockMode() call
    int writes = 0;                // setHour(), setMinute() and setSecond() calls
  };

  extern Rtc rtc;
}  // namespace fake
