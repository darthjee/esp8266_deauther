#include <gtest/gtest.h>

#include "A_config.h"
#include "led.h"

namespace {

std::vector<fake::Color> allPixels(uint8_t r, uint8_t g, uint8_t b) {
  return std::vector<fake::Color>(LED_NUM, fake::Color{ r, g, b });
}

}  // namespace

TEST(LedDotStarTest, TheStripIsBuiltFromTheBoardDefines) {
  EXPECT_EQ(fake::strip().pixelCount, LED_NUM);
  EXPECT_EQ(fake::strip().dataPin, LED_DOTSTAR_DATA);
  EXPECT_EQ(fake::strip().clockPin, LED_DOTSTAR_CLK);
  EXPECT_EQ(fake::strip().type, DOTSTAR_BGR);
}

TEST(LedDotStarTest, SetupStartsTheStripAtTheModeBrightness) {
  const unsigned begins = fake::strip().begins;
  const unsigned shows  = fake::strip().shows;

  led::setup();

  EXPECT_EQ(fake::strip().begins, begins + 1);
  EXPECT_EQ(fake::strip().brightness, LED_MODE_BRIGHTNESS);
  EXPECT_EQ(fake::strip().shows, shows + 1);
}

TEST(LedDotStarTest, SetColorPaintsEveryPixelAndShowsOnce) {
  const unsigned shows = fake::strip().shows;

  led::setColor(1, 2, 3);

  EXPECT_EQ(fake::strip().pixels, allPixels(1, 2, 3));
  EXPECT_EQ(fake::strip().shows, shows + 1);
}
