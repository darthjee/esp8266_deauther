// What the fake NeoPixel and DotStar strips record. The fakes are
// force-included before the prelude, so only standard headers are used here.
#pragma once

#include <stddef.h>
#include <stdint.h>

#include <array>
#include <vector>

namespace fake {
    typedef std::array<uint8_t, 3> Color;

    struct Strip {
        int                pixelCount = 0;
        int                dataPin    = -1;
        int                clockPin   = -1;
        int                type       = -1; // colour order
        int                brightness = -1;
        unsigned           begins     = 0;
        unsigned           shows      = 0;
        std::vector<Color> pixels;
    };

    // The only strip, which led.cpp keeps to itself.
    inline Strip& strip() {
        static Strip instance;
        return instance;
    }

    class StripDriver {
      public:
        StripDriver(int pixelCount, int dataPin, int clockPin, int type) {
            strip().pixelCount = pixelCount;
            strip().dataPin    = dataPin;
            strip().clockPin   = clockPin;
            strip().type       = type;
            strip().pixels.assign(pixelCount, Color{ 0, 0, 0 });
        }

        void begin() {
            ++strip().begins;
        }

        void show() {
            ++strip().shows;
        }

        void setBrightness(uint8_t brightness) {
            strip().brightness = brightness;
        }

        void setPixelColor(uint16_t n, uint8_t r, uint8_t g, uint8_t b) {
            strip().pixels.at(n) = Color{ r, g, b };
        }

        uint16_t numPixels() const {
            return strip().pixelCount;
        }
    };
}
