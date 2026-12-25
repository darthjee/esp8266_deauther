// The command line, from the serial input to what it does: its output, the
// lists, settings and files, and the recorded radio calls. All SSIDs and MAC
// addresses are made up.
#include "cli_fixture.h"

namespace {

class CliInputTest : public CliTest {};

TEST_F(CliInputTest, RunsALineFromTheSerialInput) {
  type("chicken\n");

  EXPECT_TRUE(Contains(update(), "# chicken"));
}

}  // namespace
