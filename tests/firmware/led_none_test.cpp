// A board without an LED: A_config.h falls back to a digital LED with no pins.
#include <gtest/gtest.h>

#include "led.h"
#include "pins.h"
#include "settings.h"

TEST(LedNoneTest, SetupConfiguresNoPin) {
  pins::reset();

  led::setup();

  const std::vector<pins::Call> expected = {
    { pins::Function::ANALOG_WRITE_RANGE, -1, 0xff }
  };

  EXPECT_EQ(pins::calls(), expected);
}

TEST(LedNoneTest, ColoursAndModesWriteNoPin) {
  pins::reset();

  led::setColor(255, 255, 255);
  led::setMode(ATTACK, true);
  settings::setLEDSettings({ false });
  led::update();

  EXPECT_TRUE(pins::calls().empty());
}
