// Fake of the vendored Adafruit_DotStar, force-included so that its guard
// makes led.cpp skip the real header.
#pragma once

#define _ADAFRUIT_DOT_STAR_H_

#include "strip.h"

#define DOTSTAR_BGR 0x06

class Adafruit_DotStar : public fake::StripDriver {
  public:
    Adafruit_DotStar(uint16_t n, uint8_t data, uint8_t clock, uint8_t order) : fake::StripDriver(n, data, clock, order) {}
};
