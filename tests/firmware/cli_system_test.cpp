// The commands on files and the system: help, info, chicken, clear, sysinfo,
// led, delay, draw, reboot, rice, format, delete, copy, rename, write, replace,
// run and print. All file names and contents are made up.
#include "cli_fixture.h"

#include <vector>

namespace {

class CliSystemTest : public CliTest {
  protected:
    // Records one second of the packet monitor for each of the counts.
    void recordPackets(const std::vector<int>& counts) {
      uint8_t frame[28] = { 0 };

      output([&] {
        scan.start(SCAN_MODE_SNIFFER, 0, SCAN_MODE_OFF, 0, false, 1);

        for (int count : counts) {
          for (int i = 0; i < count; i++) scan.sniffer(frame, sizeof(frame));
          currentTime += 1001;
          scan.update();
        }
      });
    }

    // Runs a draw command and returns the graph, without the command's echo.
    std::string draw(const String& line) {
      const std::string printed = run(line);
      const size_t start        = printed.find("----|");

      return start == std::string::npos ? printed : printed.substr(start);
    }

    // The whole graph. `top` and `middle` are the labels of the axis, and
    // `bars` the filled rows of the last columns, the ones before being empty.
    static std::string graph(int height, int width, int top, int middle, const std::vector<int>& bars) {
      const std::string border = "----|" + std::string(64 * width, '=') + "|\r\n";
      std::string expected     = border;

      for (int row = height; row >= 0; row--) {
        if (row == height) expected += label(top);
        else if (row == height / 2) expected += label(middle);
        else if (row == 0) expected += label(0);
        else expected += "    ";
        expected += '|';

        for (size_t column = 0; column < 64; column++) {
          const size_t first = 64 - bars.size();
          const bool filled  = column >= first && bars[column - first] > row;

          expected += std::string(width, filled ? '#' : ' ');
        }
        expected += "|\r\n";
      }

      expected += border + "    |";

      for (int column = 0; column < 64; column++) {
        std::string cell = column == 0 ? "63" : column == 32 ? "32" : column == 63 ? "0" : "";

        if (cell.size() < static_cast<size_t>(width)) cell.resize(width, ' ');
        expected += cell;
      }
      return expected + "|\r\n";
    }

  private:
    // A number of the vertical axis, aligned to the right.
    static std::string label(int value) {
      const std::string number = std::to_string(value);

      return std::string(4 - number.size(), ' ') + number;
    }
};
class CliFileTest : public CliTest {
  protected:
    void SetUp() override {
      CliTest::SetUp();
      writeText("/a.txt", "one\ntwo\nthree\n");
    }
};

// ===== texts ===== //

TEST_F(CliSystemTest, PrintsTheHelp) {
  const std::string printed = run("help");

  EXPECT_TRUE(Contains(printed, "[===== List of commands =====]"));
  EXPECT_TRUE(Contains(printed, "scan [<all/aps/stations>]"));
  EXPECT_TRUE(Contains(printed, "screen mode <menu/packetmonitor/buttontest/loading>"));
  EXPECT_TRUE(Contains(printed, "for more information please visit"));
}

TEST_F(CliSystemTest, PrintsTheInformation) {
  const std::string printed = run("info");

  EXPECT_TRUE(Contains(printed, std::string("ESP8266 Deauther ") + DEAUTHER_VERSION));
  EXPECT_TRUE(Contains(printed, "MIT License"));
}

TEST_F(CliSystemTest, PrintsAChicken) {
  EXPECT_GT(run("chickens").size(), 200u);
}

TEST_F(CliSystemTest, ClearsTheScreen) {
  const std::string printed = run("clear");

  EXPECT_TRUE(Contains(printed, std::string(100, '#')));
  EXPECT_EQ(countOf(printed, "\r\n"), 61u);  // and the echo's
}

TEST_F(CliSystemTest, PrintsTheSystemInformation) {
  writeText("/a.txt", "hello");

  const std::string printed = run("sysinfo");

  EXPECT_TRUE(Contains(printed, "RAM usage: 40960 bytes used [50%], 40960 bytes free [50%], 81920 bytes in total"));
  EXPECT_TRUE(Contains(printed, "Current WiFi channel: 1"));
  EXPECT_TRUE(Contains(printed, "AP MAC address: 00:aa:bb:cc:dd:a1"));
  EXPECT_TRUE(Contains(printed, "Station MAC address: 00:aa:bb:cc:dd:51"));
  EXPECT_TRUE(Contains(printed, "SPIFFS: "));
  EXPECT_TRUE(Contains(printed, "a.txt 5 bytes"));
  EXPECT_TRUE(Contains(printed, "[WiFi] Path: '/web'"));
}

// ===== led ===== //

// The LED of a NodeMCU is off, so only the accepted forms can be observed.
TEST_F(CliSystemTest, AcceptsAColor) {
  for (const char* line : { "led 1 2 3", "led #ff8000" }) {
    EXPECT_EQ(countOf(run(line), "ERROR"), 0u) << line;
  }
}

TEST_F(CliSystemTest, ReportsAnInvalidColor) {
  EXPECT_TRUE(Contains(run("led #ff80"), "ERROR: Color code invalid"));
  EXPECT_TRUE(Contains(run("led red"), "not found :("));
  EXPECT_TRUE(Contains(run("led 1 2"), "not found :("));
  EXPECT_TRUE(Contains(run("led"), "not found :("));
}

// ===== delay ===== //

// The delay busy-waits on real time, from the sketch's currentTime.
TEST_F(CliSystemTest, DelaysForTheGivenTime) {
  currentTime = millis();

  const uint32_t start = currentTime;

  run("delay 30");

  EXPECT_GE(currentTime - start, 30u);
}

TEST_F(CliSystemTest, KeepsTheFirmwareRunningWhileDelayed) {
  run("set autosave true");
  run("set autosavetime 0");
  run("add ssid fake");
  currentTime = millis();

  run("delay 20");

  EXPECT_TRUE(LittleFS.exists("/ssids.json"));
  EXPECT_GT(autosaveTime, 0u);
}

TEST_F(CliSystemTest, DelayNeedsATime) {
  EXPECT_TRUE(Contains(run("delay"), "not found :("));
}

// ===== draw ===== //

TEST_F(CliSystemTest, DrawsAnEmptyGraph) {
  EXPECT_EQ(draw("draw"), graph(25, 2, 25, 12, {}));
}

TEST_F(CliSystemTest, DrawsThePacketsWithTheGivenSize) {
  recordPackets({ 10 });

  EXPECT_EQ(draw("draw 4 1"), graph(4, 1, 10, 5, { 4 }));
}

TEST_F(CliSystemTest, ScalesTheBarsToAMaximumAboveTheHeight) {
  recordPackets({ 25, 50 });

  EXPECT_EQ(draw("draw"), graph(25, 2, 50, 25, { 13, 25 }));
}

TEST_F(CliSystemTest, LabelsAMaximumBelowTheHeight) {
  recordPackets({ 5, 10 });

  EXPECT_EQ(draw("draw"), graph(25, 2, 10, 5, { 13, 25 }));
}

TEST_F(CliSystemTest, DrawsTheBarsWithTheGivenWidth) {
  recordPackets({ 5, 10 });

  for (int width : { 1, 2, 5, 6, 10 }) {
    EXPECT_EQ(draw(String("draw 4 ") + String(width)), graph(4, width, 10, 5, { 2, 4 })) << width;
  }
}

TEST_F(CliSystemTest, LimitsTheWidthToTen) {
  recordPackets({ 5, 10 });

  for (const char* line : { "draw 4 11", "draw 4 1000" }) {
    EXPECT_EQ(draw(line), graph(4, 10, 10, 5, { 2, 4 })) << line;
  }
}

TEST_F(CliSystemTest, DrawsAtLeastOneCharacterPerBar) {
  recordPackets({ 5, 10 });

  for (const char* line : { "draw 4 0", "draw 4 -1", "draw 4 abc" }) {
    EXPECT_EQ(draw(line), graph(4, 1, 10, 5, { 2, 4 })) << line;
  }
}

TEST_F(CliSystemTest, ScalesAGraphHigherThan255Rows) {
  recordPackets({ 20, 40 });

  EXPECT_EQ(draw("draw 300 1"), graph(300, 1, 40, 20, { 150, 300 }));
}

// ===== reboot and rice ===== //

TEST_F(CliSystemTest, Reboots) {
  output([&] { EXPECT_THROW(console->runLine("reboot"), fake::Reboot); });
}

TEST_F(CliSystemTest, FakesAMemoryCheckAndReboots) {
  const std::string printed = output([&] { EXPECT_THROW(console->runLine("rice"), fake::Reboot); });

  EXPECT_TRUE(Contains(printed, "Starting rice debugger"));
  EXPECT_TRUE(Contains(printed, "Checking memory block 0x"));
  EXPECT_TRUE(Contains(printed, "ERROR : Memory check failure at block 0x"));
  ASSERT_GE(fake::delays.size(), 800u);
  EXPECT_EQ(fake::delays.front(), 100u);
}

TEST_F(CliSystemTest, SlowsDownTheMemoryCheck) {
  output([&] { EXPECT_THROW(console->runLine("rice 3"), fake::Reboot); });

  ASSERT_FALSE(fake::delays.empty());
  EXPECT_EQ(fake::delays.front(), 900u);
}

// ===== files ===== //

TEST_F(CliFileTest, FormatsTheFilesystem) {
  EXPECT_TRUE(Contains(run("format"), "Formatting SPIFFS...OK"));
  EXPECT_FALSE(LittleFS.exists("/a.txt"));
}

TEST_F(CliFileTest, DeletesAFile) {
  EXPECT_TRUE(Contains(run("delete /a.txt"), "Removed /a.txt"));
  EXPECT_FALSE(LittleFS.exists("/a.txt"));
  EXPECT_TRUE(Contains(run("delete /a.txt"), "ERROR: removing /a.txt"));
}

TEST_F(CliFileTest, DeletesOneLine) {
  EXPECT_TRUE(Contains(run("delete /a.txt 1"), "Removed lines 1 - 1 /a.txt"));
  EXPECT_EQ(readText("/a.txt"), String("one\nthree\n"));
}

TEST_F(CliFileTest, DeletesARangeOfLines) {
  EXPECT_TRUE(Contains(run("delete /a.txt 0 1"), "Removed lines 0 - 1 /a.txt"));
  EXPECT_EQ(readText("/a.txt"), String("three\n"));
}

TEST_F(CliFileTest, DeleteReportsAMissingFile) {
  EXPECT_TRUE(Contains(run("delete /b.txt 1"), "ERROR: removing /b.txt"));
  EXPECT_TRUE(Contains(run("delete"), "not found :("));
}

TEST_F(CliFileTest, CopiesAFile) {
  EXPECT_TRUE(Contains(run("copy /a.txt /b.txt"), "Copied file"));
  EXPECT_EQ(readText("/b.txt"), readText("/a.txt"));
  EXPECT_TRUE(Contains(run("copy /missing /c.txt"), "ERROR: Copying file"));
  EXPECT_TRUE(Contains(run("copy /a.txt"), "not found :("));
}

TEST_F(CliFileTest, RenamesAFile) {
  EXPECT_TRUE(Contains(run("rename /a.txt /b.txt"), "Renamed file"));
  EXPECT_FALSE(LittleFS.exists("/a.txt"));
  EXPECT_EQ(readText("/b.txt"), String("one\ntwo\nthree\n"));
  EXPECT_TRUE(Contains(run("rename /missing /c.txt"), "ERROR: Renaming file"));
  EXPECT_TRUE(Contains(run("rename /b.txt"), "not found :("));
}

TEST_F(CliFileTest, AppendsToAFile) {
  EXPECT_TRUE(Contains(run("write /a.txt four five"), "Written \"four five\" to /a.txt"));
  EXPECT_EQ(readText("/a.txt"), String("one\ntwo\nthree\nfour five\n"));
  EXPECT_TRUE(Contains(run("write /a.txt"), "not found :("));
}

TEST_F(CliFileTest, ReplacesALine) {
  EXPECT_TRUE(Contains(run("replace /a.txt 1 new line"), "Replaced line 1 with /a.txt"));
  EXPECT_EQ(readText("/a.txt"), String("one\nnew line\r\nthree\n"));
}

TEST_F(CliFileTest, ReplaceReportsAMissingFile) {
  EXPECT_TRUE(Contains(run("replace /b.txt 1 new"), "ERROR: replacing line in /b.txt"));
  EXPECT_TRUE(Contains(run("replace /a.txt 1"), "not found :("));
}

TEST_F(CliFileTest, RunsAFile) {
  writeText("/s.txt", "chicken\n");
  run("run /s.txt");

  EXPECT_TRUE(Contains(update(), "# chicken"));
  EXPECT_TRUE(Contains(run("run"), "not found :("));
}

TEST_F(CliFileTest, PrintsAFile) {
  EXPECT_TRUE(Contains(run("print /a.txt"), "one\ntwo\nthree\n\r\n"));
  EXPECT_TRUE(Contains(run("print /a.txt lines"), " 0|one\n"));
  EXPECT_TRUE(Contains(run("print /b.txt"), "ERROR: reading file /b.txt"));
  EXPECT_TRUE(Contains(run("print"), "not found :("));
}

}  // namespace
