// A board with a ring of NeoPixels. The mode selection of update() and
// setMode() is only tested here, where the colours can be observed.
#include <gtest/gtest.h>

#include "A_config.h"
#include "led.h"
#include "scan_attack.h"
#include "settings.h"

namespace {

fake::Color color(uint8_t r, uint8_t g, uint8_t b) {
  return { r, g, b };
}

std::vector<fake::Color> allPixels(const fake::Color& value) {
  return std::vector<fake::Color>(LED_NUM, value);
}

class LedModeTest : public ::testing::Test {
  protected:
    void SetUp() override {
      fake::scanning      = false;
      fake::attackRunning = false;
      scan.deauths        = 0;

      settings::setLEDSettings({ true });
      settings::setSnifferSettings({ 200, 3 });

      led::setMode(OFF, true);
      fake::strip().shows = 0;
    }

    void expectColor(const fake::Color& value) {
      EXPECT_EQ(fake::strip().pixels, allPixels(value));
    }
};

}  // namespace

// ===== setup, setColor ===== //

TEST(LedNeopixelTest, TheStripIsBuiltFromTheBoardDefines) {
  EXPECT_EQ(fake::strip().pixelCount, LED_NUM);
  EXPECT_EQ(fake::strip().dataPin, LED_NEOPIXEL_PIN);
  EXPECT_EQ(fake::strip().type, NEO_GRB + NEO_KHZ800);
}

TEST(LedNeopixelTest, SetupStartsTheStripAtTheModeBrightness) {
  const unsigned begins = fake::strip().begins;
  const unsigned shows  = fake::strip().shows;

  led::setup();

  EXPECT_EQ(fake::strip().begins, begins + 1);
  EXPECT_EQ(fake::strip().brightness, LED_MODE_BRIGHTNESS);
  EXPECT_EQ(fake::strip().shows, shows + 1);
}

TEST(LedNeopixelTest, SetColorPaintsEveryPixelAndShowsOnce) {
  const unsigned shows = fake::strip().shows;

  led::setColor(1, 2, 3);

  EXPECT_EQ(fake::strip().pixels, allPixels(color(1, 2, 3)));
  EXPECT_EQ(fake::strip().shows, shows + 1);
}

// ===== update ===== //

TEST_F(LedModeTest, UpdateTurnsADisabledLedOffWhateverElseRuns) {
  led::setMode(IDLE);
  settings::setLEDSettings({ false });
  fake::scanning      = true;
  fake::attackRunning = true;

  led::update();

  expectColor(color(LED_MODE_OFF));
}

TEST_F(LedModeTest, UpdateShowsScanningBelowTheMinimumOfDeauthsOverAnAttack) {
  fake::scanning      = true;
  fake::attackRunning = true;
  scan.deauths        = 2;

  led::update();

  expectColor(color(LED_MODE_SCAN));
}

TEST_F(LedModeTest, UpdateShowsTheAttackOnceTheDeauthsReachTheMinimum) {
  fake::scanning      = true;
  fake::attackRunning = true;
  scan.deauths        = 3;

  led::update();

  expectColor(color(LED_MODE_ATTACK));
}

TEST_F(LedModeTest, UpdateShowsIdleWhileScanningWithEnoughDeauthsAndNoAttack) {
  fake::scanning = true;
  scan.deauths   = 3;

  led::update();

  expectColor(color(LED_MODE_IDLE));
}

TEST_F(LedModeTest, UpdateShowsARunningAttack) {
  fake::attackRunning = true;

  led::update();

  expectColor(color(LED_MODE_ATTACK));
}

TEST_F(LedModeTest, UpdateShowsIdleWhenNothingRuns) {
  led::update();

  expectColor(color(LED_MODE_IDLE));
}

TEST_F(LedModeTest, UpdateRepaintsOnlyWhenTheModeChanges) {
  led::update();
  led::update();

  EXPECT_EQ(fake::strip().shows, 1u);
}

// ===== setMode ===== //

TEST_F(LedModeTest, SetModePaintsTheColourOfTheNewMode) {
  led::setMode(SCAN);
  expectColor(color(LED_MODE_SCAN));

  led::setMode(ATTACK);
  expectColor(color(LED_MODE_ATTACK));

  led::setMode(IDLE);
  expectColor(color(LED_MODE_IDLE));

  led::setMode(OFF);
  expectColor(color(LED_MODE_OFF));

  EXPECT_EQ(fake::strip().shows, 4u);
}

TEST_F(LedModeTest, SetModeWithTheCurrentModeDoesNothing) {
  led::setMode(IDLE);
  led::setColor(1, 2, 3);
  fake::strip().shows = 0;

  led::setMode(IDLE);

  EXPECT_EQ(fake::strip().shows, 0u);
  expectColor(color(1, 2, 3));
}

TEST_F(LedModeTest, SetModeForcedRepaintsTheCurrentMode) {
  led::setMode(IDLE);
  led::setColor(1, 2, 3);
  fake::strip().shows = 0;

  led::setMode(IDLE, true);

  EXPECT_EQ(fake::strip().shows, 1u);
  expectColor(color(LED_MODE_IDLE));
}
