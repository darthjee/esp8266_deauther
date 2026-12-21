#include <gtest/gtest.h>

#include <cstring>

// Clock.h has no include guard, so it is included only here.
#include "Clock.h"

namespace {

// The first 4 bytes of each font array are its metadata (width, height,
// first char and number of chars), which is enough to tell the fonts apart
// without depending on their full content.
bool fontMatches(const uint8_t* font, const uint8_t* expected) {
  return std::memcmp(font, expected, 4) == 0;
}

// Each digit character of the random mode text is the ASCII decimal digit
// (0 to 7) of a column, whose set bits are the filled squares.
int filledSquares(char digitChar) {
  int value = digitChar - '0';
  int count = 0;

  while (value > 0) {
    count += value & 1;
    value >>= 1;
  }

  return count;
}

}  // namespace

TEST(ClockTest, RegularModePadsASingleDigitHourAndMinuteWithAZero) {
  Clock clock;

  EXPECT_EQ(clock.clockString(7, 5, 0), "07:05");
}

TEST(ClockTest, RegularModeDoesNotPadATwoDigitHourAndMinute) {
  Clock clock;

  EXPECT_EQ(clock.clockString(12, 34, 0), "12:34");
}

TEST(ClockTest, CachesTheTextForUpToTwoSeconds) {
  Clock clock;

  EXPECT_EQ(clock.clockString(7, 5, 59), "07:05");
  // 07:06:01 is 2 seconds later: the cached text is still used.
  EXPECT_EQ(clock.clockString(7, 6, 1), "07:05");
}

TEST(ClockTest, RefreshesTheTextThreeSecondsLater) {
  Clock clock;

  EXPECT_EQ(clock.clockString(7, 5, 59), "07:05");
  // 07:06:02 is 3 seconds later: the text is refreshed.
  EXPECT_EQ(clock.clockString(7, 6, 2), "07:06");
}

TEST(ClockTest, RefreshesTheTextAfterAJumpBackwards) {
  Clock clock;

  EXPECT_EQ(clock.clockString(7, 6, 0), "07:06");
  EXPECT_EQ(clock.clockString(7, 5, 0), "07:05");
}

TEST(ClockTest, SetModeRefreshesTheText) {
  Clock clock;

  EXPECT_EQ(clock.clockString(7, 5, 59), "07:05");

  // A marker that setMode() must overwrite by forcing a refresh, even
  // though the next call is for the very same, still-cacheable, time.
  clock.lastTimeString = "MARKER";
  clock.setMode(CLOCK_MODE::REGULAR);

  EXPECT_EQ(clock.clockString(7, 5, 59), "07:05");
}

TEST(ClockTest, SetModeSelectsTheFontOfEachMode) {
  Clock clock;

  clock.setMode(CLOCK_MODE::REGULAR);
  EXPECT_TRUE(fontMatches(clock.font, ArialMT_Plain_24));

  clock.setMode(CLOCK_MODE::SET);
  EXPECT_TRUE(fontMatches(clock.font, ArialMT_Plain_24));

  clock.setMode(CLOCK_MODE::CRYPTIC);
  EXPECT_TRUE(fontMatches(clock.font, Cryptic_Plain_36));

  clock.setMode(CLOCK_MODE::PREDATOR);
  EXPECT_TRUE(fontMatches(clock.font, Predator_Plain_24));

  clock.setMode(CLOCK_MODE::RANDOM);
  EXPECT_TRUE(fontMatches(clock.font, Random_Plain_24));
}

TEST(ClockTest, RandomModeFilledSquaresMatchEveryDigitOfTheWholeDay) {
  Clock clock;

  clock.setMode(CLOCK_MODE::RANDOM);

  for (int hour = 0; hour < 24; hour++) {
    for (int minute = 0; minute < 60; minute++) {
      // 00:00:00 is a known bug (#63), tested on its own below.
      if (hour == 0 && minute == 0) continue;

      // Forces a refresh, so every minute gets its own arrangement.
      clock.lastTime = -1;

      String text = clock.clockString(hour, minute, 0);

      ASSERT_EQ(text.length(), 12u) << "hour=" << hour << " minute=" << minute;

      int hourTens    = filledSquares(text[0]);
      int hourUnits    = filledSquares(text[2]) + filledSquares(text[3]) + filledSquares(text[4]);
      int minuteTens   = filledSquares(text[6]) + filledSquares(text[7]);
      int minuteUnits  = filledSquares(text[9]) + filledSquares(text[10]) + filledSquares(text[11]);

      EXPECT_EQ(hourTens, hour / 10) << "hour=" << hour << " minute=" << minute;
      EXPECT_EQ(hourUnits, hour % 10) << "hour=" << hour << " minute=" << minute;
      EXPECT_EQ(minuteTens, minute / 10) << "hour=" << hour << " minute=" << minute;
      EXPECT_EQ(minuteUnits, minute % 10) << "hour=" << hour << " minute=" << minute;
    }
  }
}

// Pending: known bug #63. At 00:00:00, randomClockString() is always
// recomputed (lastTime never becomes positive), but every digit is 0, so
// the text happens to be the same either way ("0 000/00 000"). Checking
// that lastTimeString itself is not recomputed catches the bug; comparing
// two texts would not.
TEST(ClockTest, RandomModeAtMidnightUsesTheCachedText) {
  GTEST_SKIP() << "Known bug #63";

  Clock clock;

  clock.setMode(CLOCK_MODE::RANDOM);
  clock.clockString(0, 0, 0);

  clock.lastTimeString = "MARKER";

  EXPECT_EQ(clock.clockString(0, 0, 0), "MARKER");
}
