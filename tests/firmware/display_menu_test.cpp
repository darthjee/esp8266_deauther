// DisplayUI's menus, on the fake display.
#include "display_fixture.h"

namespace {

using Texts = std::vector<std::string>;

class DisplayMenuTest : public DisplayTest {};

TEST_F(DisplayMenuTest, SetupInitializesTheScreenAndShowsTheMainMenu) {
  EXPECT_EQ(1, fake::display.inits);
  EXPECT_EQ(1, fake::display.flips);
  EXPECT_EQ(255, fake::display.contrast);
  EXPECT_EQ(DISPLAY_MODE::MENU, ui->getMode());
  EXPECT_EQ((Texts{ "|SCAN", " SELECT", " ATTACK", " PACKET MONITOR", " CLOCK" }), frame());
}

}  // namespace
