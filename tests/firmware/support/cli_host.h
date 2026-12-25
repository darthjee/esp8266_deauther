// Force-included into CLI.cpp only, in `cli_tests`.
#pragma once

#ifdef __cplusplus
#include <vector>

#include <Arduino.h>

namespace fake {
  extern std::vector<unsigned long> delays;

  // 32 bits wide, as on the board. The host's millis() is 64 bits wide, which
  // CLI.cpp's `millis() - delayStartTime` cannot be subtracted from.
  inline uint32_t millis32() {
    return static_cast<uint32_t>(::millis());
  }
}

// delay() returns at once and is recorded, so that the loop of `rice` does not
// take over a minute.
#define delay(ms) fake::delays.push_back(ms)
#define millis() fake::millis32()
#endif
