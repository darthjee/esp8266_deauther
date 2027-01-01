// Analog RGB, built twice, with LED_ANODE false and true. No board uses it.
#include <gtest/gtest.h>

#include "A_config.h"
#include "led.h"
#include "pins.h"

namespace {

std::vector<pins::Call> writes(int red, int green, int blue) {
  return {
    { pins::Function::ANALOG_WRITE, LED_PIN_R, LED_ANODE ? 255 - red : red },
    { pins::Function::ANALOG_WRITE, LED_PIN_G, LED_ANODE ? 255 - green : green },
    { pins::Function::ANALOG_WRITE, LED_PIN_B, LED_ANODE ? 255 - blue : blue }
  };
}

}  // namespace

TEST(LedRgbTest, SetupMakesThePinsOutputs) {
  pins::reset();

  led::setup();

  const std::vector<pins::Call> expected = {
    { pins::Function::ANALOG_WRITE_RANGE, -1, 0xff },
    { pins::Function::PIN_MODE, LED_PIN_R, OUTPUT },
    { pins::Function::PIN_MODE, LED_PIN_G, OUTPUT },
    { pins::Function::PIN_MODE, LED_PIN_B, OUTPUT }
  };

  EXPECT_EQ(pins::calls(), expected);
}

TEST(LedRgbTest, SetColorScalesEachChannelByTheBrightness) {
  static_assert(LED_MODE_BRIGHTNESS == 10, "the expected values assume 10%");
  pins::reset();

  led::setColor(255, 100, 9);

  EXPECT_EQ(pins::calls(), writes(25, 10, 0));
}

TEST(LedRgbTest, SetColorKeepsZeroChannelsOff) {
  pins::reset();

  led::setColor(0, 0, 0);

  EXPECT_EQ(pins::calls(), writes(0, 0, 0));
}
