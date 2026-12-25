// The commands on files and the system: help, info, chicken, clear, sysinfo,
// led, delay, draw, reboot, rice, format, delete, copy, rename, write, replace,
// run and print. All file names and contents are made up.
#include "cli_fixture.h"

namespace {

class CliSystemTest : public CliTest {};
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
  const std::string printed = run("draw");

  EXPECT_EQ(countOf(printed, "----|" + std::string(128, '=') + "|"), 2u);
  EXPECT_EQ(countOf(printed, "|" + std::string(128, ' ') + "|"), 26u);
  EXPECT_TRUE(Contains(printed, "  25|"));
}

TEST_F(CliSystemTest, DrawsThePacketsWithTheGivenSize) {
  uint8_t frame[28] = { 0 };

  output([&] {
    scan.start(SCAN_MODE_SNIFFER, 0, SCAN_MODE_OFF, 0, false, 1);
    for (int i = 0; i < 10; i++) scan.sniffer(frame, sizeof(frame));
    currentTime += 1001;
    scan.update();
  });

  const std::string printed = run("draw 4 1");

  EXPECT_EQ(countOf(printed, "----|" + std::string(64, '=') + "|"), 2u);
  EXPECT_EQ(countOf(printed, std::string(63, ' ') + "#|"), 4u);
  EXPECT_TRUE(Contains(printed, "  10|"));
  EXPECT_TRUE(Contains(printed, "   5|"));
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
