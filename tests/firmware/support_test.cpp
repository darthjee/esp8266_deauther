// Smoke test for the Arduino host library and the hand-written stand-ins:
// the fake `WiFi`, the SDK header, and the prelude header.
#include <gtest/gtest.h>

#include <ESP8266WiFi.h>
#include <LittleFS.h>
#include <littlefs_mock.h>
#include <user_interface.h>

TEST(Support, FakeWiFiReturnsItsNetworks) {
  WiFi.networks.clear();

  FakeNetwork network;

  network.ssid       = "deauther";
  network.bssid[0]    = 0xAA;
  network.bssid[5]    = 0xBB;
  network.channel     = 6;
  network.rssi        = -42;
  network.encryption  = ENC_TYPE_CCMP;
  network.hidden      = true;

  WiFi.networks.push_back(network);

  EXPECT_EQ(WiFi.SSID(0), "deauther");
  EXPECT_EQ(WiFi.BSSID(0)[0], 0xAA);
  EXPECT_EQ(WiFi.BSSID(0)[5], 0xBB);
  EXPECT_EQ(WiFi.channel(0), 6);
  EXPECT_EQ(WiFi.RSSI(0), -42);
  EXPECT_EQ(WiFi.encryptionType(0), ENC_TYPE_CCMP);
  EXPECT_TRUE(WiFi.isHidden(0));
}

TEST(Support, SdkFunctionsAreCallable) {
  wifi_set_channel(6);
  system_phy_set_max_tpw(82);
}

TEST(Support, LittleFsWritesAndReadsAFileInMemory) {
  LITTLEFS_MOCK_DECLARE(64, 8, 512, "");

  ASSERT_TRUE(LittleFS.begin());

  File writeFile = LittleFS.open("/support_test.txt", "w");

  ASSERT_TRUE(writeFile);
  writeFile.print("hello");
  writeFile.close();

  File readFile = LittleFS.open("/support_test.txt", "r");

  ASSERT_TRUE(readFile);
  EXPECT_EQ(readFile.readString(), "hello");
  readFile.close();

  LittleFS.end();
}
