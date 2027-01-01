// Built twice, with LED_ANODE false and true. The board has a red and a blue
// channel and no green one.
#include <gtest/gtest.h>

#include "A_config.h"
#include "led.h"
#include "pins.h"
#include "scan_attack.h"
#include "settings.h"

namespace {

const int LIT   = LED_ANODE ? HIGH : LOW;
const int UNLIT = LED_ANODE ? LOW : HIGH;

std::vector<pins::Call> writes(int red, int blue) {
  return {
    { pins::Function::DIGITAL_WRITE, LED_PIN_R, red },
    { pins::Function::DIGITAL_WRITE, LED_PIN_B, blue }
  };
}

// The level of a pin that was made an output: LOW until it is written.
int level(int pin) {
  int value = LOW;

  for (const pins::Call& call : pins::calls()) {
    if (call.function == pins::Function::DIGITAL_WRITE && call.pin == pin) value = call.value;
  }

  return value;
}

}  // namespace

TEST(LedDigitalTest, SetupMakesTheExistingPinsOutputs) {
  pins::reset();

  led::setup();

  const std::vector<pins::Call> expected = {
    { pins::Function::ANALOG_WRITE_RANGE, -1, 0xff },
    { pins::Function::PIN_MODE, LED_PIN_R, OUTPUT },
    { pins::Function::PIN_MODE, LED_PIN_B, OUTPUT },
    { pins::Function::DIGITAL_WRITE, LED_PIN_R, UNLIT },
    { pins::Function::DIGITAL_WRITE, LED_PIN_B, UNLIT }
  };

  EXPECT_EQ(pins::calls(), expected);
}

TEST(LedDigitalTest, SetColorLightsEveryNonZeroChannel) {
  pins::reset();

  led::setColor(1, 255, 255);

  EXPECT_EQ(pins::calls(), writes(LIT, LIT));
}

TEST(LedDigitalTest, SetColorTurnsOffEveryZeroChannel) {
  pins::reset();

  led::setColor(0, 0, 0);

  EXPECT_EQ(pins::calls(), writes(UNLIT, UNLIT));
}

TEST(LedDigitalTest, SetColorDrivesEachChannelOnItsOwn) {
  pins::reset();

  led::setColor(255, 0, 0);

  EXPECT_EQ(pins::calls(), writes(LIT, UNLIT));

  pins::reset();
  led::setColor(0, 0, 255);

  EXPECT_EQ(pins::calls(), writes(UNLIT, LIT));
}

TEST(LedDigitalTest, ADisabledLedIsOffAfterBoot) {
  led::setMode(OFF, true);  // the mode led.cpp boots with
  pins::reset();
  settings::setLEDSettings({ false });

  led::setup();
  led::update();

  EXPECT_EQ(level(LED_PIN_R), UNLIT);
  EXPECT_EQ(level(LED_PIN_B), UNLIT);

  pins::reset();
  led::update();

  EXPECT_TRUE(pins::calls().empty());
}

TEST(LedDigitalTest, AnEnabledLedShowsTheRuntimeModeAfterBoot) {
  fake::scanning      = true;
  fake::attackRunning = false;
  scan.deauths        = 0;
  settings::setSnifferSettings({ 200, 3 });
  settings::setLEDSettings({ true });

  led::setup();
  pins::reset();
  led::update();

  EXPECT_EQ(pins::calls(), writes(UNLIT, LIT));
}
