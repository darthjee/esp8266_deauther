// Attack, against the real target lists and the recorded frames. Time is
// driven through `currentTime`; no test depends on the values of random().
#include <algorithm>
#include <set>

#include "radio_fixture.h"

extern void setWifiChannel(uint8_t ch, bool force);

namespace {

const uint8_t DEAUTH_FRAME   = 0xc0;
const uint8_t DISASSOC_FRAME = 0xa0;
const uint8_t BEACON_FRAME   = 0x80;
const uint8_t PROBE_FRAME    = 0x40;

struct Modes {
  bool beacon    = false;
  bool deauth    = false;
  bool deauthAll = false;
  bool probe     = false;
};

Modes beaconMode() {
  Modes modes;

  modes.beacon = true;
  return modes;
}

Modes deauthMode() {
  Modes modes;

  modes.deauth = true;
  return modes;
}

Modes deauthAllMode() {
  Modes modes;

  modes.deauthAll = true;
  return modes;
}

Modes probeMode() {
  Modes modes;

  modes.probe = true;
  return modes;
}

Modes allModes() {
  Modes modes;

  modes.beacon = modes.deauth = modes.probe = true;
  return modes;
}

// Starts the attack and lets the first second pass, which sets the targets.
void begin(Attack& attack, const Modes& modes, uint32_t timeout = 0) {
  attack.start(modes.beacon, modes.deauth, modes.deauthAll, modes.probe, false, timeout);
  currentTime += 1001;
  attack.update();
}

void run(Attack& attack, int updates, uint32_t step) {
  for (int i = 0; i < updates; i++) {
    currentTime += step;
    attack.update();
  }
}

// Ends the running second, which publishes the packet counters.
void endSecond(Attack& attack) {
  currentTime += 1001;
  attack.update();
}

Mac macAt(const fake::Frame& frame, size_t offset) {
  return Mac(frame.bytes.begin() + offset, frame.bytes.begin() + offset + 6);
}

std::vector<fake::Frame> framesOfType(uint8_t type) {
  std::vector<fake::Frame> found;

  for (const fake::Frame& frame : fake::radio.frames) {
    if (frame.bytes[0] == type) found.push_back(frame);
  }
  return found;
}

// The access points that deauth frames were sent to everyone in the name of.
std::set<Mac> deauthedAccesspoints() {
  std::set<Mac> macs;

  for (const fake::Frame& frame : framesOfType(DEAUTH_FRAME)) {
    if (macAt(frame, 4) == BROADCAST_MAC) macs.insert(macAt(frame, 10));
  }
  return macs;
}

// Everyone that deauth frames were sent to.
std::set<Mac> receivers() {
  std::set<Mac> macs;

  for (const fake::Frame& frame : framesOfType(DEAUTH_FRAME)) macs.insert(macAt(frame, 4));
  return macs;
}

String beaconSSID(const fake::Frame& frame) {
  String ssid;

  for (int i = 0; i < frame.bytes[37]; i++) ssid += static_cast<char>(frame.bytes[38 + i]);
  return ssid;
}

String probeSSIDField(const fake::Frame& frame) {
  String ssid;

  for (int i = 0; i < 32; i++) ssid += static_cast<char>(frame.bytes[26 + i]);
  return ssid;
}

String padded(String ssid) {
  while (ssid.length() < 32) ssid += ' ';
  return ssid;
}

void changeAttackSettings(const std::function<void(attack_settings_t&)>& change) {
  attack_settings_t attackSettings = settings::getAttackSettings();

  change(attackSettings);
  settings::setAttackSettings(attackSettings);
}

class AttackTest : public RadioTest {};

}  // namespace

// ===== start / stop ===== //

TEST_F(AttackTest, IsNotRunningBeforeStart) {
  Attack attack;

  EXPECT_FALSE(attack.isRunning());

  run(attack, 3, 600);

  EXPECT_TRUE(fake::radio.frames.empty());
}

TEST_F(AttackTest, StartRunsAndStopResetsTheCounters) {
  Attack attack;

  ssids.add("fake net", true, 1, false);
  begin(attack, beaconMode());
  run(attack, 3, 100);
  endSecond(attack);
  ASSERT_TRUE(attack.isRunning());
  ASSERT_GT(attack.getBeaconPkts(), 0u);

  attack.stop();

  EXPECT_FALSE(attack.isRunning());
  EXPECT_EQ(attack.getBeaconPkts(), 0u);
  EXPECT_EQ(attack.getBeaconMaxPkts(), 0u);
  EXPECT_EQ(attack.getPacketRate(), 0u);
}

TEST_F(AttackTest, StartWithoutAModeDoesNotRun) {
  Attack attack;

  attack.start(false, false, false, false, false, 0);

  EXPECT_FALSE(attack.isRunning());
}

TEST_F(AttackTest, StartWithoutAModeStopsARunningAttack) {
  Attack attack;

  begin(attack, beaconMode());

  attack.start(false, false, false, false, false, 0);

  EXPECT_FALSE(attack.isRunning());
}

TEST_F(AttackTest, StartSortsByChannelAndStopByRssi) {
  Attack attack;

  addAccesspoint("loud", 1, 11, -20);
  addAccesspoint("quiet", 2, 1, -80);

  attack.start(false, true, false, false, false, 0);
  EXPECT_EQ(accesspoints.getSSID(0), "quiet");

  attack.stop();
  EXPECT_EQ(accesspoints.getSSID(0), "loud");
}

TEST_F(AttackTest, DoesNothingWhileAScanRuns) {
  Attack attack;

  ssids.add("fake net", true, 1, false);
  begin(attack, beaconMode());
  scan.start(SCAN_MODE_SNIFFER, 0, SCAN_MODE_OFF, 0, false, 1);

  run(attack, 5, 200);

  EXPECT_TRUE(fake::radio.frames.empty());
  EXPECT_TRUE(attack.isRunning());

  scan.stop();
  run(attack, 1, 200);

  EXPECT_FALSE(fake::radio.frames.empty());
}

TEST_F(AttackTest, StopsWhenTheTimeoutIsUp) {
  Attack attack;

  begin(attack, beaconMode(), 3000);
  endSecond(attack);
  EXPECT_TRUE(attack.isRunning());

  endSecond(attack);
  EXPECT_FALSE(attack.isRunning());
}

TEST_F(AttackTest, ATimeoutOfZeroNeverStops) {
  Attack attack;

  begin(attack, beaconMode(), 0);
  currentTime += 10000000;
  attack.update();

  EXPECT_TRUE(attack.isRunning());
}

// ===== packets per second ===== //

TEST_F(AttackTest, DeauthTargetsCountTheSelectedTargets) {
  Attack attack;

  const uint8_t ap = addAccesspoint("one", 1, 1);
  addAccesspoint("two", 2, 6);
  accesspoints.select(0);
  addStation(10, ap, 1);
  stations.select(0);
  names.add(macText(20), "a device", String(), 1, true, false);
  names.add(macText(21), "a phone", macText(1), 1, false, false);

  begin(attack, deauthMode());

  // 25 * (1 AP + 1 station * 2 + 1 selected name + 1 station name)
  EXPECT_EQ(attack.getDeauthMaxPkts(), 25u * 5);
  EXPECT_EQ(attack.getBeaconMaxPkts(), 0u);
  EXPECT_EQ(attack.getProbeMaxPkts(), 0u);
}

TEST_F(AttackTest, DeauthAllTargetsCountEveryoneButTheSelectedNames) {
  Attack attack;

  changeAttackSettings([](attack_settings_t& a) { a.deauths_per_target = 10; });
  const uint8_t ap = addAccesspoint("one", 1, 1);
  addAccesspoint("two", 2, 6);
  addStation(10, ap, 1);
  names.add(macText(20), "spared", String(), 1, true, false);

  begin(attack, deauthAllMode());

  EXPECT_EQ(attack.getDeauthMaxPkts(), 10u * (2 + 1 * 2 - 1));
}

TEST_F(AttackTest, BeaconTargetsDependOnTheInterval) {
  ssids.add("one", true, 1, false);
  ssids.add("two", true, 1, false);

  Attack fast;
  begin(fast, beaconMode());
  EXPECT_EQ(fast.getBeaconMaxPkts(), 20u);

  changeAttackSettings([](attack_settings_t& a) { a.beacon_interval = INTERVAL_1S; });
  Attack slow;
  begin(slow, beaconMode());
  EXPECT_EQ(slow.getBeaconMaxPkts(), 2u);
}

TEST_F(AttackTest, BeaconFramesCarryTheConfiguredInterval) {
  uint8_t mac[6] = { 0x00, 0xaa, 0xbb, 0xcc, 0xdd, 0x01 };

  Attack fast;
  fast.sendBeacon(mac, "net", 1, true);
  EXPECT_EQ(fake::radio.frames.back().bytes[32], 0x64);
  EXPECT_EQ(fake::radio.frames.back().bytes[33], 0x00);

  changeAttackSettings([](attack_settings_t& a) { a.beacon_interval = INTERVAL_1S; });
  Attack slow;
  slow.sendBeacon(mac, "net", 1, true);
  EXPECT_EQ(fake::radio.frames.back().bytes[32], 0xe8);
  EXPECT_EQ(fake::radio.frames.back().bytes[33], 0x03);
}

TEST_F(AttackTest, ProbeTargetsAreTheFramesPerSsid) {
  Attack attack;

  changeAttackSettings([](attack_settings_t& a) { a.probe_frames_per_ssid = 5; });
  ssids.add("one", true, 1, false);
  ssids.add("two", true, 1, false);

  begin(attack, probeMode());

  EXPECT_EQ(attack.getProbeMaxPkts(), 10u);
}

TEST_F(AttackTest, ReportsThePacketsOfTheLastSecond) {
  Attack attack;

  addAccesspoint("one", 1, 1);
  accesspoints.select(0);
  begin(attack, deauthMode());

  run(attack, 20, 45);
  EXPECT_EQ(attack.getDeauthPkts(), 0u);
  endSecond(attack);

  // 2 frames per broadcast deauth, until the 25 of the target are reached
  EXPECT_EQ(attack.getDeauthPkts(), 26u);
  EXPECT_EQ(attack.getPacketRate(), attack.getDeauthPkts());
}

TEST_F(AttackTest, ReportsBeaconAndProbePackets) {
  Attack attack;

  ssids.add("one", true, 1, false);
  begin(attack, allModes());

  run(attack, 4, 100);
  const size_t beacons = framesOfType(BEACON_FRAME).size();
  const size_t probes  = framesOfType(PROBE_FRAME).size();
  currentTime += 601;
  attack.update();

  ASSERT_GT(beacons, 0u);
  ASSERT_GT(probes, 0u);
  EXPECT_EQ(attack.getBeaconPkts() + attack.getProbePkts(), fake::radio.frames.size());
  EXPECT_EQ(attack.getPacketRate(), fake::radio.frames.size());
}

// ===== targeting ===== //

TEST_F(AttackTest, DeauthsOnlyTheSelectedAccesspoints) {
  Attack attack;

  addAccesspoint("one", 1, 1);
  addAccesspoint("two", 2, 6);
  addAccesspoint("three", 3, 11);
  accesspoints.select(1);
  begin(attack, deauthMode());

  run(attack, 12, 50);

  EXPECT_EQ(deauthedAccesspoints(), std::set<Mac>({ macOf(2) }));
  EXPECT_EQ(fake::radio.frames.back().channel, 6);
}

TEST_F(AttackTest, DeauthsOnlyTheSelectedStations) {
  Attack attack;

  const uint8_t ap = addAccesspoint("one", 1, 3);
  addStation(10, ap, 3);
  addStation(11, ap, 3);
  stations.select(1);
  begin(attack, deauthMode());

  run(attack, 12, 50);

  // both directions between the access point and the second station
  EXPECT_EQ(receivers(), std::set<Mac>({ macOf(11), macOf(1) }));
  for (const fake::Frame& frame : fake::radio.frames) EXPECT_EQ(frame.channel, 3);
}

TEST_F(AttackTest, DeauthsOnlyTheSelectedNames) {
  Attack attack;

  names.add(macText(20), "ap name", String(), 4, true, false);
  names.add(macText(21), "other", String(), 4, false, false);
  begin(attack, deauthMode());

  run(attack, 12, 50);

  EXPECT_EQ(deauthedAccesspoints(), std::set<Mac>({ macOf(20) }));
  EXPECT_EQ(receivers(), std::set<Mac>({ BROADCAST_MAC }));
}

TEST_F(AttackTest, DeauthAllTargetsEveryoneButTheSelectedNames) {
  Attack attack;

  const uint8_t one = addAccesspoint("one", 1, 1);
  addAccesspoint("two", 2, 1);
  addStation(10, one, 1);
  addStation(11, one, 1);
  names.add(macText(2), "spared ap", String(), 1, true, false);
  names.add(macText(11), "spared station", String(), 1, true, false);
  names.add(macText(20), "named", String(), 1, false, false);
  begin(attack, deauthAllMode());

  run(attack, 30, 30);

  EXPECT_EQ(deauthedAccesspoints(), std::set<Mac>({ macOf(1), macOf(20) }));
  EXPECT_EQ(receivers(), std::set<Mac>({ BROADCAST_MAC, macOf(10), macOf(1) }));
}

TEST_F(AttackTest, DeauthWithNothingSelectedSendsNothing) {
  Attack attack;

  addAccesspoint("one", 1, 1);
  begin(attack, deauthMode());

  run(attack, 10, 50);

  EXPECT_TRUE(fake::radio.frames.empty());
}

TEST_F(AttackTest, BeaconsCycleThroughTheSsids) {
  Attack attack;

  ssids.add("one", true, 1, false);
  ssids.add("two", false, 1, false);
  begin(attack, beaconMode());

  run(attack, 4, 60);

  ASSERT_EQ(fake::radio.frames.size(), 4u);
  EXPECT_EQ(beaconSSID(fake::radio.frames[0]), "one");
  EXPECT_EQ(beaconSSID(fake::radio.frames[1]), "two");
  EXPECT_EQ(beaconSSID(fake::radio.frames[2]), "one");
  EXPECT_EQ(beaconSSID(fake::radio.frames[3]), "two");
  EXPECT_EQ(fake::radio.frames[0].bytes[15], 0);
  EXPECT_EQ(fake::radio.frames[1].bytes[15], 1);
}

// ===== settings ===== //

TEST_F(AttackTest, StaysOnTheCurrentChannelByDefault) {
  Attack attack;

  ssids.add("one", true, 1, false);
  ssids.add("two", true, 1, false);
  setWifiChannel(7, true);
  begin(attack, allModes());

  run(attack, 6, 100);

  ASSERT_FALSE(fake::radio.frames.empty());
  for (const fake::Frame& frame : fake::radio.frames) EXPECT_EQ(frame.channel, 7);
}

TEST_F(AttackTest, AttackAllChannelsChangesTheChannelPerSsid) {
  Attack attack;

  changeAttackSettings([](attack_settings_t& a) { a.attack_all_ch = true; });
  for (int i = 0; i < 3; i++) ssids.add("net", true, 1, false);
  begin(attack, beaconMode());

  run(attack, 3, 40);

  std::set<uint8_t> channels;
  for (const fake::Frame& frame : fake::radio.frames) channels.insert(frame.channel);
  EXPECT_EQ(channels.size(), 3u);
}

TEST_F(AttackTest, AttackAllChannelsUsesTheChannelsOneToEleven) {
  Attack attack;

  changeAttackSettings([](attack_settings_t& a) { a.attack_all_ch = true; });
  for (int i = 0; i < 11; i++) ssids.add("net", true, 1, false);

  for (uint8_t i = 0; i < 11; i++) {
    attack.sendBeacon(i);
    attack.sendProbe(i);
  }

  std::set<uint8_t> channels;
  for (const fake::Frame& frame : fake::radio.frames) {
    channels.insert(frame.channel);
    if (frame.bytes[0] == BEACON_FRAME) {
      EXPECT_EQ(frame.bytes[38 + frame.bytes[37] + 12], frame.channel);
    }
  }
  EXPECT_EQ(channels, std::set<uint8_t>({ 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11 }));
}

TEST_F(AttackTest, UsesFullPowerByDefault) {
  Attack attack;

  begin(attack, beaconMode());

  EXPECT_EQ(fake::radio.txPowers, std::vector<uint8_t>({ 82 }));
}

TEST_F(AttackTest, RandomTxLowersThePowerForBeaconsAndProbes) {
  Attack attack;

  changeAttackSettings([](attack_settings_t& a) { a.random_tx = true; });
  begin(attack, beaconMode());

  ASSERT_EQ(fake::radio.txPowers.size(), 1u);
  EXPECT_LE(fake::radio.txPowers[0], 80);
}

TEST_F(AttackTest, RandomTxKeepsFullPowerForDeauths) {
  Attack attack;

  changeAttackSettings([](attack_settings_t& a) { a.random_tx = true; });
  begin(attack, deauthMode());

  EXPECT_EQ(fake::radio.txPowers, std::vector<uint8_t>({ 82 }));
}

// ===== send failures ===== //

TEST_F(AttackTest, SendPacketReportsAFailure) {
  Attack attack;
  uint8_t packet[4] = { 1, 2, 3, 4 };

  EXPECT_TRUE(attack.sendPacket(packet, 4, 1, true));

  fake::radio.sendFails = [](size_t) { return true; };
  EXPECT_FALSE(attack.sendPacket(packet, 4, 1, true));
}

TEST_F(AttackTest, FailedFramesAreNotCounted) {
  Attack attack;

  ssids.add("one", true, 1, false);
  ssids.add("two", true, 1, false);
  addAccesspoint("one", 1, 1);
  accesspoints.select(0);
  fake::radio.sendFails = [](size_t) { return true; };
  begin(attack, allModes());

  run(attack, 4, 100);
  const std::vector<fake::Frame> beacons = framesOfType(BEACON_FRAME);
  endSecond(attack);

  EXPECT_EQ(attack.getDeauthPkts(), 0u);
  EXPECT_EQ(attack.getBeaconPkts(), 0u);
  EXPECT_EQ(attack.getProbePkts(), 0u);
  EXPECT_EQ(attack.getPacketRate(), 0u);
  // the same SSID is retried until it is sent
  ASSERT_GT(beacons.size(), 1u);
  for (const fake::Frame& frame : beacons) EXPECT_EQ(beaconSSID(frame), "one");
}

TEST_F(AttackTest, DeauthSucceedsWhenOneFrameIsSent) {
  Attack attack;
  Mac ap      = macOf(1);
  Mac station = macOf(2);

  fake::radio.sendFails = [](size_t call) { return call != 3; };
  EXPECT_TRUE(attack.deauthDevice(ap.data(), station.data(), 1, 1));

  fake::radio.sendFails = [](size_t) { return true; };
  EXPECT_FALSE(attack.deauthDevice(ap.data(), station.data(), 1, 1));
}

// ===== frames ===== //

TEST_F(AttackTest, BroadcastDeauthSendsADeauthAndADisassociation) {
  Attack attack;
  Mac ap        = macOf(1);
  Mac broadcast = BROADCAST_MAC;

  ASSERT_TRUE(attack.deauthDevice(ap.data(), broadcast.data(), 7, 9));

  ASSERT_EQ(fake::radio.frames.size(), 2u);
  EXPECT_EQ(fake::radio.frames[0].bytes[0], DEAUTH_FRAME);
  EXPECT_EQ(fake::radio.frames[1].bytes[0], DISASSOC_FRAME);

  for (const fake::Frame& frame : fake::radio.frames) {
    ASSERT_EQ(frame.bytes.size(), 26u);
    EXPECT_EQ(macAt(frame, 4), BROADCAST_MAC);
    EXPECT_EQ(macAt(frame, 10), ap);
    EXPECT_EQ(macAt(frame, 16), ap);
    EXPECT_EQ(frame.bytes[24], 7);
    EXPECT_EQ(frame.channel, 9);
  }
}

TEST_F(AttackTest, StationDeauthSendsBothDirections) {
  Attack attack;
  Mac ap      = macOf(1);
  Mac station = macOf(2);

  ASSERT_TRUE(attack.deauthDevice(ap.data(), station.data(), 1, 4));

  ASSERT_EQ(fake::radio.frames.size(), 4u);
  const uint8_t types[] = { DEAUTH_FRAME, DISASSOC_FRAME, DEAUTH_FRAME, DISASSOC_FRAME };

  for (int i = 0; i < 4; i++) {
    const fake::Frame& frame = fake::radio.frames[i];
    const Mac& to            = i < 2 ? station : ap;
    const Mac& from          = i < 2 ? ap : station;

    EXPECT_EQ(frame.bytes[0], types[i]);
    ASSERT_EQ(frame.bytes.size(), 26u);
    EXPECT_EQ(macAt(frame, 4), to);
    EXPECT_EQ(macAt(frame, 10), from);
    EXPECT_EQ(macAt(frame, 16), from);
    EXPECT_EQ(frame.channel, 4);
  }
}

TEST_F(AttackTest, DeauthWithoutAStationMacSendsNothing) {
  Attack attack;
  Mac ap = macOf(1);

  EXPECT_FALSE(attack.deauthDevice(ap.data(), nullptr, 1, 1));
  EXPECT_TRUE(fake::radio.frames.empty());
}

TEST_F(AttackTest, DeauthNameOfAStationUsesItsAccesspoint) {
  Attack attack;

  names.add(macText(21), "a phone", macText(1), 8, false, false);

  ASSERT_TRUE(attack.deauthName(0));

  ASSERT_EQ(fake::radio.frames.size(), 4u);
  EXPECT_EQ(macAt(fake::radio.frames[0], 4), macOf(21));
  EXPECT_EQ(macAt(fake::radio.frames[0], 10), macOf(1));
  EXPECT_EQ(fake::radio.frames[0].channel, 8);
}

TEST_F(AttackTest, BuildsAWpa2Beacon) {
  Attack attack;
  Mac mac = macOf(5);

  ASSERT_TRUE(attack.sendBeacon(mac.data(), "fake net", 6, true));

  const fake::Frame& frame = fake::radio.frames.back();
  ASSERT_EQ(frame.bytes.size(), 77u + 8);
  EXPECT_EQ(frame.bytes[0], BEACON_FRAME);
  EXPECT_EQ(macAt(frame, 4), BROADCAST_MAC);
  EXPECT_EQ(macAt(frame, 10), mac);
  EXPECT_EQ(macAt(frame, 16), mac);
  EXPECT_EQ(frame.bytes[34], 0x31);
  EXPECT_EQ(beaconSSID(frame), "fake net");
  EXPECT_EQ(frame.bytes[38 + 8 + 12], 6);    // channel tag
  EXPECT_EQ(frame.bytes[38 + 8 + 13], 0x30); // RSN tag
  EXPECT_EQ(frame.channel, 6);
}

TEST_F(AttackTest, BuildsAnOpenBeaconWithoutTheRsnTag) {
  Attack attack;
  Mac mac = macOf(5);

  ASSERT_TRUE(attack.sendBeacon(mac.data(), "fake net", 6, false));

  const fake::Frame& frame = fake::radio.frames.back();
  ASSERT_EQ(frame.bytes.size(), 51u + 8);
  EXPECT_EQ(frame.bytes[34], 0x21);
  EXPECT_EQ(beaconSSID(frame), "fake net");
  EXPECT_EQ(frame.bytes.back(), 6);
}

TEST_F(AttackTest, ABeaconDoesNotKeepTheEndOfALongerSsid) {
  Attack attack;
  Mac mac = macOf(5);

  attack.sendBeacon(mac.data(), "a much longer name", 1, true);
  attack.sendBeacon(mac.data(), "ab", 1, true);

  const fake::Frame& frame = fake::radio.frames.back();
  ASSERT_EQ(frame.bytes.size(), 77u + 2);
  EXPECT_EQ(beaconSSID(frame), "ab");
  EXPECT_EQ(frame.bytes[40], 0x01); // the supported rates tag follows
}

TEST_F(AttackTest, BeaconTruncatesAnSsidLongerThan32) {
  Attack attack;
  Mac mac = macOf(5);

  attack.sendBeacon(mac.data(), "0123456789012345678901234567890123456789", 1, true);

  const fake::Frame& frame = fake::radio.frames.back();
  ASSERT_EQ(frame.bytes.size(), 77u + 32);
  EXPECT_EQ(beaconSSID(frame), "01234567890123456789012345678901");
}

TEST_F(AttackTest, BuildsAProbeRequest) {
  Attack attack;
  Mac mac = macOf(5);

  ASSERT_TRUE(attack.sendProbe(mac.data(), "fake net", 6));

  const fake::Frame& frame = fake::radio.frames.back();
  ASSERT_EQ(frame.bytes.size(), 68u);
  EXPECT_EQ(frame.bytes[0], PROBE_FRAME);
  EXPECT_EQ(macAt(frame, 4), BROADCAST_MAC);
  EXPECT_EQ(macAt(frame, 10), mac);
  EXPECT_EQ(macAt(frame, 16), BROADCAST_MAC);
  EXPECT_EQ(frame.bytes[25], 32);
  EXPECT_EQ(probeSSIDField(frame), padded("fake net"));
  EXPECT_EQ(frame.channel, 6);
}

TEST_F(AttackTest, ProbeTruncatesAnSsidLongerThan32) {
  Attack attack;
  Mac mac = macOf(5);

  attack.sendProbe(mac.data(), "0123456789012345678901234567890123456789", 1);

  const fake::Frame& frame = fake::radio.frames.back();
  ASSERT_EQ(frame.bytes.size(), 68u);
  EXPECT_EQ(probeSSIDField(frame), "01234567890123456789012345678901");
  EXPECT_EQ(frame.bytes[58], 0x01); // the supported rates tag follows
}

TEST_F(AttackTest, AProbeDoesNotKeepTheEndOfALongerSsid) {
  GTEST_SKIP() << "Known bug #148";

  Attack attack;
  Mac mac = macOf(5);

  attack.sendProbe(mac.data(), "a much longer name", 1);
  attack.sendProbe(mac.data(), "ab", 1);

  EXPECT_EQ(probeSSIDField(fake::radio.frames.back()), padded("ab"));
}

// ===== status ===== //

TEST_F(AttackTest, StatusJsonOfAnIdleAttack) {
  Attack attack;

  EXPECT_EQ(attack.getStatusJSON(), "[[false,0,0,0],[false,0,0,0],[false,0,0,0],0]");
}

TEST_F(AttackTest, StatusJsonOfARunningAttack) {
  Attack attack;

  ssids.add("one", true, 1, false);
  addAccesspoint("one", 1, 1);
  accesspoints.select(0);
  begin(attack, deauthMode());

  EXPECT_EQ(attack.getStatusJSON(), "[[true,1,0,25],[false,1,0,0],[false,1,0,0],0]");
}

TEST_F(AttackTest, StatusPrintsTheRates) {
  Attack attack;

  ssids.add("one", true, 1, false);
  begin(attack, beaconMode());

  testing::internal::CaptureStdout();
  attack.status();
  const std::string output = testing::internal::GetCapturedStdout();

  EXPECT_NE(output.find("Beacons:   0/10"), std::string::npos) << output;
}

TEST_F(AttackTest, PrintsTheStatusEachSecondOnlyWithOutputEnabled) {
  Attack attack;

  begin(attack, beaconMode());

  testing::internal::CaptureStdout();
  endSecond(attack);
  EXPECT_EQ(testing::internal::GetCapturedStdout().find("[Pkt/s]"), std::string::npos);

  attack.enableOutput();
  testing::internal::CaptureStdout();
  endSecond(attack);
  EXPECT_NE(testing::internal::GetCapturedStdout().find("[Pkt/s]"), std::string::npos);

  attack.disableOutput();
  testing::internal::CaptureStdout();
  endSecond(attack);
  EXPECT_EQ(testing::internal::GetCapturedStdout().find("[Pkt/s]"), std::string::npos);
}
