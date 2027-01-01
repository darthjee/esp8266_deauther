// Fake of the vendored Adafruit_NeoPixel, force-included so that its guard
// makes led.cpp skip the real header.
#pragma once

#define ADAFRUIT_NEOPIXEL_H

#include "strip.h"

#define NEO_RGB 0x06
#define NEO_GRB 0x52
#define NEO_KHZ800 0x0000

class Adafruit_NeoPixel : public fake::StripDriver {
  public:
    Adafruit_NeoPixel(uint16_t n, uint16_t pin, uint16_t type) : fake::StripDriver(n, pin, -1, type) {}
};
