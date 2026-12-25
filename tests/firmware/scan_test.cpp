// Scan, against the real target lists and the real wifi namespace. Scan
// results come from the fake WiFi, sniffed frames are built in memory, and time
// is driven through `currentTime`.
#include "radio_fixture.h"
#include "src/ArduinoJson-v5.13.5/ArduinoJson.h"
#include "wifi.h"

extern void setWifiChannel(uint8_t ch, bool force);

namespace {

const char* const SCAN_FILE = "/scan.json";

const uint8_t DATA_FRAME = 0x08;

// A frame as the sniffer gets it: 12 bytes of radio data, then the frame
// control, duration, receiver and sender.
std::vector<uint8_t> frame(uint8_t type, const Mac& to, const Mac& from, size_t length = 64) {
  std::vector<uint8_t> bytes(64, 0);

  bytes[12] = type;
  std::copy(to.begin(), to.end(), bytes.begin() + 16);
  std::copy(from.begin(), from.end(), bytes.begin() + 22);
  bytes.resize(length);
  return bytes;
}

void sniff(Scan& sniffer, std::vector<uint8_t> bytes) {
  sniffer.sniffer(bytes.data(), bytes.size());
}

void startSniffer(Scan& s, uint32_t time = 0, bool channelHop = false, uint8_t channel = 1) {
  s.start(SCAN_MODE_SNIFFER, time, SCAN_MODE_OFF, 0, channelHop, channel);
}

// Sniffs `count` packets and lets a second pass, which saves the sample.
void addSample(Scan& s, uint16_t count) {
  for (uint16_t i = 0; i < count; i++) sniff(s, frame(DATA_FRAME, BROADCAST_MAC, BROADCAST_MAC));
  currentTime += 1001;
  s.update();
}

String readFileContent(const char* path) {
  File file = LittleFS.open(path, "r");

  if (!file) return String();

  String content = file.readString();

  file.close();
  return content;
}

void changeWebEnabled(bool enabled) {
  web_settings_t web = settings::getWebSettings();

  web.enabled = enabled;
  settings::setWebSettings(web);
}

bool contains(const std::string& text, const char* part) {
  return text.find(part) != std::string::npos;
}

class ScanTest : public RadioTest {
  protected:
    void SetUp() override {
      RadioTest::SetUp();
      wifi::begin();
      fake::reset();
    }

    Scan s;
};

}  // namespace

// ===== modes ===== //

TEST_F(ScanTest, IsOffAtFirst) {
  EXPECT_FALSE(s.isScanning());
  EXPECT_FALSE(s.isSniffing());
  EXPECT_EQ(s.getMode(), "-");
}

TEST_F(ScanTest, AccesspointScanClearsTheOldResultsAndStartsScanning) {
  const uint8_t ap = addAccesspoint("old", 1, 1);
  addStation(10, ap, 1);

  s.start(SCAN_MODE_APS);

  EXPECT_TRUE(s.isScanning());
  EXPECT_FALSE(s.isSniffing());
  EXPECT_EQ(s.getMode(), "APs");
  EXPECT_EQ(accesspoints.count(), 0);
  EXPECT_EQ(stations.count(), 0);
  EXPECT_EQ(WiFi.scans, std::vector<bool>({ true }));  // hidden ones included
}

TEST_F(ScanTest, AccesspointScanWaitsForTheResults) {
  s.start(SCAN_MODE_APS);

  s.update();

  EXPECT_TRUE(s.isScanning());
  EXPECT_EQ(accesspoints.count(), 0);
}

TEST_F(ScanTest, AccesspointScanListsTheResultsByRssiAndStops) {
  s.start(SCAN_MODE_APS, 0, SCAN_MODE_OFF, 0, true, 1);
  addNetwork("quiet", 1, 1, -80);
  addNetwork("loud", 2, 6, -30);
  WiFi.scanResult = 2;

  s.update();

  EXPECT_FALSE(s.isScanning());
  ASSERT_EQ(accesspoints.count(), 2);
  EXPECT_EQ(accesspoints.getSSID(0), "loud");
  EXPECT_EQ(accesspoints.getSSID(1), "quiet");
}

TEST_F(ScanTest, AccesspointScanWithoutChannelHoppingKeepsOnlyItsChannel) {
  s.start(SCAN_MODE_APS, 0, SCAN_MODE_OFF, 0, false, 6);
  addNetwork("elsewhere", 1, 1);
  addNetwork("here", 2, 6);
  WiFi.scanResult = 2;

  s.update();

  ASSERT_EQ(accesspoints.count(), 1);
  EXPECT_EQ(accesspoints.getSSID(0), "here");
}

TEST_F(ScanTest, StationScanSniffsWithTheApStopped) {
  addAccesspoint("one", 1, 6);

  s.start(SCAN_MODE_STATIONS, 5000, SCAN_MODE_OFF, 0, false, 6);

  EXPECT_TRUE(s.isSniffing());
  EXPECT_EQ(s.getMode(), "STs");
  EXPECT_EQ(accesspoints.count(), 1);
  ASSERT_FALSE(fake::radio.promiscuous.empty());
  EXPECT_TRUE(fake::radio.promiscuous.back());
  EXPECT_EQ(wifi_channel, 6);
  EXPECT_TRUE(WiFi.scans.empty());
}

TEST_F(ScanTest, StationScanWithoutAccesspointsScansAll) {
  s.start(SCAN_MODE_STATIONS);

  EXPECT_EQ(s.getMode(), "AP+ST");
  EXPECT_FALSE(s.isSniffing());
  EXPECT_EQ(WiFi.scans.size(), 1u);
}

TEST_F(ScanTest, AllScanContinuesWithTheStations) {
  s.start(SCAN_MODE_ALL);
  addNetwork("one", 1, 6);
  WiFi.scanResult = 1;

  s.update();

  EXPECT_EQ(s.getMode(), "STs");
  EXPECT_EQ(accesspoints.count(), 1);
  EXPECT_TRUE(fake::radio.promiscuous.back());
}

TEST_F(ScanTest, StationScanEndsAfterItsTime) {
  addAccesspoint("one", 1, 6);
  s.start(SCAN_MODE_STATIONS, 5000, SCAN_MODE_OFF, 0, false, 6);

  currentTime += 5000;
  s.update();
  EXPECT_TRUE(s.isScanning());

  currentTime += 1;
  s.update();
  EXPECT_FALSE(s.isScanning());
  EXPECT_FALSE(fake::radio.promiscuous.back());
}

TEST_F(ScanTest, ASniffTimeUnderOneSecondIsRaisedToOne) {
  startSniffer(s, 10);

  currentTime += 1000;
  s.update();
  EXPECT_TRUE(s.isScanning());

  currentTime += 1;
  s.update();
  EXPECT_FALSE(s.isScanning());
}

TEST_F(ScanTest, ASniffTimeOfZeroNeverEnds) {
  startSniffer(s, 0);

  currentTime += 10000000;
  s.update();

  EXPECT_TRUE(s.isScanning());
  EXPECT_FALSE(s.hasTimeLimit());
}

TEST_F(ScanTest, SnifferScanSniffs) {
  startSniffer(s, 5000);

  EXPECT_TRUE(s.isSniffing());
  EXPECT_TRUE(s.hasTimeLimit());
  EXPECT_EQ(s.getMode(), "Sniffer");
  EXPECT_TRUE(fake::radio.promiscuous.back());
}

TEST_F(ScanTest, StopEndsTheScanAndSaves) {
  startSniffer(s);
  LittleFS.remove(SCAN_FILE);

  s.stop();

  EXPECT_FALSE(s.isScanning());
  EXPECT_EQ(s.getMode(), "-");
  EXPECT_FALSE(fake::radio.promiscuous.back());
  EXPECT_TRUE(LittleFS.exists(SCAN_FILE));
}

TEST_F(ScanTest, StartingAnotherModeStopsTheRunningOne) {
  startSniffer(s);

  s.start(SCAN_MODE_APS);

  EXPECT_EQ(s.getMode(), "APs");
  EXPECT_FALSE(fake::radio.promiscuous.back());
}

TEST_F(ScanTest, AnUnknownModeLeavesTheScanOff) {
  GTEST_SKIP() << "Known bug #149";

  s.start(99);

  EXPECT_FALSE(s.isScanning());
}

// ===== access point ===== //

TEST_F(ScanTest, EndingAScanResumesTheApWhenTheWebInterfaceIsEnabled) {
  s.start(SCAN_MODE_OFF);

  EXPECT_EQ(WiFi.softAPs.size(), 1u);
  EXPECT_EQ(wifi::getMode(), "AP");

  startSniffer(s);

  EXPECT_EQ(wifi::getMode(), "ST");
  EXPECT_EQ(WiFi.disconnects, std::vector<bool>({ true }));
}

TEST_F(ScanTest, EndingAScanKeepsTheApOffWhenTheWebInterfaceIsDisabled) {
  changeWebEnabled(false);

  s.start(SCAN_MODE_OFF);

  EXPECT_TRUE(WiFi.softAPs.empty());
  EXPECT_EQ(wifi::getMode(), "OFF");
}

// ===== continuous ===== //

TEST_F(ScanTest, AContinuousScanRestartsAfterItsPause) {
  s.start(SCAN_MODE_SNIFFER, 2000, SCAN_MODE_SNIFFER, 3000, false, 1);
  currentTime += 2001;
  s.update();
  ASSERT_FALSE(s.isScanning());

  currentTime += 3000;
  s.update();
  EXPECT_FALSE(s.isScanning());

  currentTime += 1;
  s.update();
  EXPECT_EQ(s.getMode(), "Sniffer");

  currentTime += 2001;
  s.update();
  EXPECT_FALSE(s.isScanning());
}

TEST_F(ScanTest, StopEndsAContinuousScan) {
  s.start(SCAN_MODE_SNIFFER, 2000, SCAN_MODE_SNIFFER, 3000, false, 1);

  s.stop();
  currentTime += 100000;
  s.update();

  EXPECT_FALSE(s.isScanning());
}

// ===== sniffer frames ===== //

TEST_F(ScanTest, IgnoresFramesWhenNotSniffing) {
  sniff(s, frame(DATA_FRAME, macOf(1), macOf(2)));

  EXPECT_EQ(s.packets, 0);
}

TEST_F(ScanTest, CountsButIgnoresAShortFrame) {
  addAccesspoint("one", 1, 1);
  startSniffer(s);

  sniff(s, frame(DATA_FRAME, macOf(10), macOf(1), 27));

  EXPECT_EQ(s.packets, 1);
  EXPECT_EQ(stations.count(), 0);
}

TEST_F(ScanTest, CountsDeauthAndDisassociationFrames) {
  addAccesspoint("one", 1, 1);
  startSniffer(s);

  sniff(s, frame(0xc0, macOf(10), macOf(1)));
  sniff(s, frame(0xa0, macOf(10), macOf(1)));
  EXPECT_EQ(s.deauths, 0);  // published each second

  currentTime += 1001;
  s.update();

  EXPECT_EQ(s.deauths, 2);
  EXPECT_EQ(stations.count(), 0);
}

TEST_F(ScanTest, IgnoresBeaconsAndProbes) {
  addAccesspoint("one", 1, 1);
  startSniffer(s);

  sniff(s, frame(0x80, macOf(10), macOf(1)));
  sniff(s, frame(0x40, macOf(10), macOf(1)));
  sniff(s, frame(0x50, macOf(10), macOf(1)));

  EXPECT_EQ(s.packets, 3);
  EXPECT_EQ(stations.count(), 0);
}

TEST_F(ScanTest, IgnoresBroadcastMulticastAndZeroAddresses) {
  const Mac ap        = macOf(1);
  const Mac zero      = { 0, 0, 0, 0, 0, 0 };
  const Mac multicast = { 0x01, 0x00, 0x5e, 0x00, 0x00, 0x01 };

  addAccesspoint("one", 1, 1);
  startSniffer(s);

  for (const Mac& other : { BROADCAST_MAC, zero, multicast }) {
    sniff(s, frame(DATA_FRAME, other, ap));
    sniff(s, frame(DATA_FRAME, ap, other));
  }

  EXPECT_EQ(stations.count(), 0);
}

TEST_F(ScanTest, FindsStationsInBothDirections) {
  addAccesspoint("zero", 1, 1);
  addAccesspoint("one", 2, 1);
  startSniffer(s, 0, false, 9);

  sniff(s, frame(DATA_FRAME, macOf(10), macOf(1)));  // from the first
  sniff(s, frame(DATA_FRAME, macOf(2), macOf(11)));  // to the second
  sniff(s, frame(DATA_FRAME, macOf(10), macOf(1)));

  ASSERT_EQ(stations.count(), 2);
  EXPECT_EQ(stations.getMacStr(0), macText(10));
  EXPECT_EQ(stations.getAP(0), 0);
  EXPECT_EQ(*stations.getPkts(0), 2u);
  EXPECT_EQ(stations.getCh(0), 9);
  EXPECT_EQ(stations.getMacStr(1), macText(11));
  EXPECT_EQ(stations.getAP(1), 1);
}

TEST_F(ScanTest, IgnoresFramesBetweenUnknownAddresses) {
  addAccesspoint("one", 1, 1);
  startSniffer(s);

  sniff(s, frame(DATA_FRAME, macOf(10), macOf(11)));

  EXPECT_EQ(stations.count(), 0);
}

// ===== statistics ===== //

TEST_F(ScanTest, HasNoStatisticsBeforeTheFirstSample) {
  EXPECT_EQ(s.getPacketRate(), 0u);
  EXPECT_EQ(s.getMaxPacket(), 0u);
  EXPECT_EQ(s.getPackets(0), 0u);
  EXPECT_EQ(s.getPackets(63), 0u);
}

TEST_F(ScanTest, KeepsOneSampleOfPacketsPerSecond) {
  startSniffer(s);

  addSample(s, 3);
  addSample(s, 8);
  addSample(s, 2);

  EXPECT_EQ(s.packets, 0);
  EXPECT_EQ(s.getPacketRate(), 2u);
  EXPECT_EQ(s.getMaxPacket(), 8u);
  EXPECT_DOUBLE_EQ(s.getScaleFactor(64), 8.0);
  // the samples are aligned to the end of the 64 slots
  EXPECT_EQ(s.getPackets(60), 0u);
  EXPECT_EQ(s.getPackets(61), 3u);
  EXPECT_EQ(s.getPackets(62), 8u);
  EXPECT_EQ(s.getPackets(63), 2u);
}

TEST_F(ScanTest, KeepsTheLast64Samples) {
  startSniffer(s);
  addSample(s, 100);

  for (int i = 1; i <= 64; i++) addSample(s, i);

  EXPECT_EQ(s.getPackets(0), 1u);
  EXPECT_EQ(s.getPackets(63), 64u);
  EXPECT_EQ(s.getMaxPacket(), 64u);
}

TEST_F(ScanTest, ReportsThePercentageOfTheSniffTime) {
  startSniffer(s, 10000);
  currentTime += 2500;

  EXPECT_EQ(s.getPercentage(), 25);
}

TEST_F(ScanTest, HasNoPercentageWithoutATimeLimitOrWhenNotSniffing) {
  EXPECT_EQ(s.getPercentage(), 0);

  startSniffer(s, 0);
  currentTime += 2500;

  EXPECT_EQ(s.getPercentage(), 0);
}

TEST_F(ScanTest, PrintsTheProgressEveryThreeSeconds) {
  startSniffer(s, 10000);

  testing::internal::CaptureStdout();
  currentTime += 3000;
  s.update();
  EXPECT_FALSE(contains(testing::internal::GetCapturedStdout(), "Scanning WiFi"));

  testing::internal::CaptureStdout();
  currentTime += 1;
  s.update();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "Scanning WiFi [30%]")) << output;
}

TEST_F(ScanTest, PrintsTheProgressWithoutAPercentageWhenThereIsNoTimeLimit) {
  startSniffer(s, 0);

  testing::internal::CaptureStdout();
  currentTime += 3001;
  s.update();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "Scanning WiFi: ")) << output;
}

// ===== channels ===== //

TEST_F(ScanTest, SnifferHopsToTheNextChannelAfterTheChannelTime) {
  startSniffer(s, 0, true, 13);

  s.update();
  EXPECT_EQ(wifi_channel, 14);

  currentTime += settings::getSnifferSettings().channel_time;
  s.update();
  EXPECT_EQ(wifi_channel, 14);

  currentTime += 1;
  s.update();
  EXPECT_EQ(wifi_channel, 1);
  EXPECT_EQ(fake::radio.channel, 1);
}

TEST_F(ScanTest, DoesNotHopWithoutChannelHopping) {
  startSniffer(s, 0, false, 5);

  currentTime += 1000;
  s.update();

  EXPECT_EQ(wifi_channel, 5);
}

TEST_F(ScanTest, StationScanHopsOnlyBetweenTheAccesspointChannels) {
  addAccesspoint("one", 1, 3);
  addAccesspoint("two", 2, 11);
  s.start(SCAN_MODE_STATIONS, 0, SCAN_MODE_OFF, 0, true, 1);

  for (uint8_t expected : { 3, 11, 3 }) {
    currentTime += 201;
    s.update();
    EXPECT_EQ(wifi_channel, expected);
  }
}

TEST_F(ScanTest, NextChannelStaysWithoutAccesspoints) {
  setWifiChannel(5, true);

  s.nextChannel();

  EXPECT_EQ(wifi_channel, 5);
}

TEST_F(ScanTest, SetChannelWrapsAndKeepsSniffing) {
  s.setChannel(15);
  EXPECT_EQ(wifi_channel, 1);

  s.setChannel(0);
  EXPECT_EQ(wifi_channel, 14);
  EXPECT_EQ(fake::radio.promiscuous, std::vector<bool>({ false, true, false, true }));
}

// ===== save ===== //

TEST_F(ScanTest, SavesEmptyLists) {
  s.save(true);

  EXPECT_EQ(readFileContent(SCAN_FILE), "{\"aps\":[],\"stations\":[]}");
}

TEST_F(ScanTest, SavesAccesspointsAndStations) {
  const uint8_t ap = addAccesspoint("one", 1, 6, -40);
  accesspoints.select(0);
  addStation(10, ap, 6);

  s.save(true);

  const String content = readFileContent(SCAN_FILE);
  DynamicJsonBuffer buffer;
  JsonObject& root = buffer.parseObject(content);

  ASSERT_TRUE(root.success()) << content.c_str();
  JsonArray& savedAP = root["aps"][0];
  EXPECT_STREQ(savedAP[0], "one");
  EXPECT_STREQ(savedAP[1], "");
  EXPECT_EQ(savedAP[2].as<int>(), 6);
  EXPECT_EQ(savedAP[3].as<int>(), -40);
  EXPECT_STREQ(savedAP[4], "WPA2");
  EXPECT_STREQ(savedAP[5], macText(1).c_str());
  EXPECT_TRUE(savedAP[7].as<bool>());

  JsonArray& station = root["stations"][0];
  EXPECT_STREQ(station[0], macText(10).c_str());
  EXPECT_EQ(station[1].as<int>(), 6);
  EXPECT_STREQ(station[2], "");
  EXPECT_EQ(station[4].as<int>(), 1);
  EXPECT_EQ(station[5].as<int>(), 0);
  EXPECT_STREQ(station[6], "<1sec");
  EXPECT_FALSE(station[7].as<bool>());
}

TEST_F(ScanTest, SaveEscapesQuotesAndBackslashesOfAccesspoints) {
  addAccesspoint("a\"b\\c", 1, 1);
  names.add(macText(1), "my \"ap\"", String(), 1, false, false);

  s.save(true);

  const String content = readFileContent(SCAN_FILE);

  EXPECT_GE(content.indexOf("[\"a\\\"b\\\\c\",\"my \\\"ap\\\"\","), 0) << content.c_str();
}

TEST_F(ScanTest, SaveEscapesTheNameOfAStation) {
  GTEST_SKIP() << "Known bug #150";

  const uint8_t ap = addAccesspoint("one", 1, 1);
  addStation(10, ap, 1);
  names.add(macText(10), "my \"phone\"", String(), 1, false, false);

  s.save(true);

  const String content = readFileContent(SCAN_FILE);

  EXPECT_GE(content.indexOf("\"my \\\"phone\\\"\""), 0) << content.c_str();
}

TEST_F(ScanTest, SavesListsThatAreWrittenInChunks) {
  for (int i = 0; i < 40; i++) {
    const uint8_t ap = addAccesspoint("a network with a long name", i + 1, 1);
    addStation(100 + i, ap, 1);
  }

  s.save(true);

  const String content = readFileContent(SCAN_FILE);
  DynamicJsonBuffer buffer;
  JsonObject& root = buffer.parseObject(content);

  ASSERT_GT(content.length(), 4096u);
  ASSERT_TRUE(root.success()) << content.c_str();
  EXPECT_EQ(root["aps"].as<JsonArray>().size(), 40u);
  EXPECT_EQ(root["stations"].as<JsonArray>().size(), 40u);
}

TEST_F(ScanTest, SavesOnlyChangesUnlessForced) {
  addAccesspoint("one", 1, 1);

  s.save(false);
  EXPECT_TRUE(LittleFS.exists(SCAN_FILE));
  EXPECT_FALSE(accesspoints.changed);
  EXPECT_FALSE(stations.changed);

  LittleFS.remove(SCAN_FILE);
  s.save(false);
  EXPECT_FALSE(LittleFS.exists(SCAN_FILE));

  s.save(true);
  EXPECT_TRUE(LittleFS.exists(SCAN_FILE));
}

TEST_F(ScanTest, SavesToAnotherPathOnce) {
  s.save(true, "/copy.json");

  EXPECT_TRUE(LittleFS.exists("/copy.json"));
  EXPECT_FALSE(LittleFS.exists(SCAN_FILE));

  s.save(true);

  EXPECT_TRUE(LittleFS.exists(SCAN_FILE));
}

TEST_F(ScanTest, SetupSavesTheScanFile) {
  s.setup();

  EXPECT_TRUE(LittleFS.exists(SCAN_FILE));
}

TEST_F(ScanTest, AFailedWriteIsReportedAndTheChangesAreKept) {
  addAccesspoint("one", 1, 1);
  LittleFS.end();

  testing::internal::CaptureStdout();
  s.save(true);
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, SCAN_FILE)) << output;
  EXPECT_TRUE(accesspoints.changed);
}

// ===== targets ===== //

TEST_F(ScanTest, CountsSelectsAndDeselectsEveryList) {
  const uint8_t ap = addAccesspoint("one", 1, 1);
  addStation(10, ap, 1);
  addStation(11, ap, 1);
  names.add(macText(20), "a device", String(), 1, false, false);

  EXPECT_EQ(s.countAll(), 4u);
  EXPECT_EQ(s.countSelected(), 0u);

  s.selectAll();
  EXPECT_EQ(s.countSelected(), 4u);

  s.deselectAll();
  EXPECT_EQ(s.countSelected(), 0u);
}

TEST_F(ScanTest, PrintsAllTheLists) {
  const uint8_t ap = addAccesspoint("a network", 1, 1);
  addStation(10, ap, 1);
  names.add(macText(20), "a device", String(), 1, false, false);
  ssids.add("an ssid", true, 1, false);

  testing::internal::CaptureStdout();
  s.printAll();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "a network")) << output;
  EXPECT_TRUE(contains(output, macText(10).c_str())) << output;
  EXPECT_TRUE(contains(output, "a device")) << output;
  EXPECT_TRUE(contains(output, "an ssid")) << output;
}

TEST_F(ScanTest, PrintsOnlyTheSelectedTargets) {
  addAccesspoint("chosen", 1, 1);
  addAccesspoint("ignored", 2, 1);
  accesspoints.select(0);

  testing::internal::CaptureStdout();
  s.printSelected();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_TRUE(contains(output, "chosen")) << output;
  EXPECT_FALSE(contains(output, "ignored")) << output;
}
