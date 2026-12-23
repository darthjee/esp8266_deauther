#include <gtest/gtest.h>

#include <LittleFS.h>
#include <littlefs_mock.h>

#include "ESP8266WiFi.h"
#include "SSIDs.h"

extern uint32_t currentTime;
extern Accesspoints accesspoints;

namespace {

// Everything beyond the original name should be made only of plain spaces
// (0x20), the no-break space (U+00A0, 0xC2 0xA0) or the zero-width space
// (U+200B, 0xE2 0x80 0x8B), see SSIDs::randomize(). Returns false on any
// other byte sequence.
bool isValidPadding(const String& name, int prefixLen) {
  int i = prefixLen;
  int len = static_cast<int>(name.length());

  while (i < len) {
    unsigned char b = static_cast<unsigned char>(name[i]);

    if (b == 0x20) {
      i += 1;
    } else if (b == 0xC2 && i + 1 < len && static_cast<unsigned char>(name[i + 1]) == 0xA0) {
      i += 2;
    } else if (b == 0xE2 && i + 2 < len &&
               static_cast<unsigned char>(name[i + 1]) == 0x80 &&
               static_cast<unsigned char>(name[i + 2]) == 0x8B) {
      i += 3;
    } else {
      return false;
    }
  }
  return true;
}

void resetAccesspoints() {
  accesspoints.removeAll();
}

}  // namespace

// ===== add ===== //

TEST(SSIDsAddTest, AddWithoutClonesStoresTheNameUnchanged) {
  SSIDs ssids;

  ssids.add("MyNetwork", false, 1, false);

  ASSERT_EQ(ssids.count(), 1);
  EXPECT_EQ(ssids.getName(0), "MyNetwork");
  EXPECT_EQ(ssids.getLen(0), 9);
  EXPECT_FALSE(ssids.getWPA2(0));
}

TEST(SSIDsAddTest, AddWithWpa2SetsTheFlag) {
  SSIDs ssids;

  ssids.add("Secure", true, 1, false);

  ASSERT_EQ(ssids.count(), 1);
  EXPECT_TRUE(ssids.getWPA2(0));
}

TEST(SSIDsAddTest, AddWithMultipleClonesPadsEachNameTo32Bytes) {
  SSIDs ssids;

  ssids.add("Net", true, 3, false);

  ASSERT_EQ(ssids.count(), 3);

  for (int i = 0; i < 3; i++) {
    String name = ssids.getName(i);

    EXPECT_EQ(name.length(), 32u) << "clone " << i;
    EXPECT_EQ(name.substring(0, 3), "Net") << "clone " << i;
    EXPECT_TRUE(isValidPadding(name, 3)) << "clone " << i << ": " << name.c_str();
    EXPECT_EQ(ssids.getLen(i), 3) << "clone " << i;
    EXPECT_TRUE(ssids.getWPA2(i)) << "clone " << i;
  }
}

TEST(SSIDsAddTest, AddTruncatesANameLongerThan32Characters) {
  SSIDs ssids;

  String longName;

  for (int i = 0; i < 40; i++) longName += 'a';

  ssids.add(longName, false, 1, false);

  ASSERT_EQ(ssids.count(), 1);
  EXPECT_EQ(ssids.getName(0).length(), 32u);
}

// ===== the 60-item limit ===== //

TEST(SSIDsLimitTest, AddBeyondTheLimitWithoutForceIsRejected) {
  SSIDs ssids;

  for (int i = 0; i < SSID_LIST_SIZE; i++) {
    ssids.add(String("ssid-") + i, false, 1, false);
  }
  ASSERT_EQ(ssids.count(), SSID_LIST_SIZE);

  ssids.add("overflow", false, 1, false);

  EXPECT_EQ(ssids.count(), SSID_LIST_SIZE);
  EXPECT_EQ(ssids.getName(0), "ssid-0");
}

TEST(SSIDsLimitTest, AddBeyondTheLimitWithForceDropsTheOldestEntry) {
  SSIDs ssids;

  for (int i = 0; i < SSID_LIST_SIZE; i++) {
    ssids.add(String("ssid-") + i, false, 1, false);
  }
  ASSERT_EQ(ssids.count(), SSID_LIST_SIZE);

  ssids.add("newcomer", false, 1, true);

  EXPECT_EQ(ssids.count(), SSID_LIST_SIZE);
  EXPECT_EQ(ssids.getName(0), "ssid-1");
  EXPECT_EQ(ssids.getName(SSID_LIST_SIZE - 1), "newcomer");
}

// ===== remove ===== //

TEST(SSIDsRemoveTest, RemoveDropsTheEntry) {
  SSIDs ssids;

  ssids.add("a", false, 1, false);
  ssids.add("b", false, 1, false);
  ssids.remove(0);

  ASSERT_EQ(ssids.count(), 1);
  EXPECT_EQ(ssids.getName(0), "b");
}

// ===== replace ===== //

TEST(SSIDsReplaceTest, ReplacePadsTheNewNameAndSetsWpa2) {
  SSIDs ssids;

  ssids.add("old", false, 1, false);
  ssids.replace(0, "new", true);

  ASSERT_EQ(ssids.count(), 1);
  EXPECT_EQ(ssids.getName(0).substring(0, 3), "new");
  EXPECT_EQ(ssids.getName(0).length(), 32u);
  EXPECT_TRUE(ssids.getWPA2(0));
  EXPECT_EQ(ssids.getLen(0), 3);
}

// ===== random mode and its interval ===== //

TEST(SSIDsRandomModeTest, EnableRandomImmediatelyFillsTheListWithRandomNames) {
  SSIDs ssids;

  // enableRandom()'s own update() only fills the list once currentTime has
  // already moved past the interval (randomTime starts at 0, and the
  // interval argument is in seconds, compared in milliseconds).
  currentTime = 2001;
  ssids.enableRandom(2);

  EXPECT_TRUE(ssids.getRandom());
  ASSERT_EQ(ssids.count(), SSID_LIST_SIZE);

  for (int i = 0; i < SSID_LIST_SIZE; i++) {
    String name = ssids.getName(i);

    EXPECT_EQ(ssids.getLen(i), 32) << "entry " << i;
    EXPECT_EQ(name.length(), 32u) << "entry " << i;

    for (unsigned int j = 0; j < name.length(); j++) {
      unsigned char c = static_cast<unsigned char>(name[j]);
      EXPECT_GE(c, 32) << "entry " << i << " byte " << j;
      EXPECT_LE(c, 126) << "entry " << i << " byte " << j;
    }
  }
}

TEST(SSIDsRandomModeTest, UpdateDoesNothingBeforeTheIntervalElapses) {
  SSIDs ssids;

  currentTime = 2001;
  ssids.enableRandom(2); // fills now, and sets randomTime to 2001

  String first = ssids.getName(0);

  currentTime += 500; // well under the 2-second (2000ms) interval
  ssids.update();

  EXPECT_EQ(ssids.getName(0), first);
}

TEST(SSIDsRandomModeTest, UpdateRefillsTheListAfterTheIntervalElapses) {
  SSIDs ssids;

  currentTime = 2001;
  ssids.enableRandom(2); // fills now, and sets randomTime to 2001
  ASSERT_EQ(ssids.count(), SSID_LIST_SIZE);

  currentTime += 2001; // past the 2-second (2000ms) interval
  ssids.update();

  ASSERT_EQ(ssids.count(), SSID_LIST_SIZE);

  for (int i = 0; i < SSID_LIST_SIZE; i++) {
    EXPECT_EQ(ssids.getLen(i), 32) << "entry " << i;
    EXPECT_EQ(ssids.getName(i).length(), 32u) << "entry " << i;
  }
}

TEST(SSIDsRandomModeTest, DisableRandomClearsTheList) {
  SSIDs ssids;

  currentTime = 2001;
  ssids.enableRandom(2);
  ASSERT_GT(ssids.count(), 0);

  ssids.disableRandom();

  EXPECT_FALSE(ssids.getRandom());
  EXPECT_EQ(ssids.count(), 0);
}

// ===== cloning access points ===== //

TEST(SSIDsCloneSelectedTest, ClonesOnlySelectedAccessPoints) {
  resetAccesspoints();

  WiFi.networks.clear();

  // Both WPA2-capable, so this case stays clear of the #46 open-network
  // misclassification (covered on its own below).
  FakeNetwork unselected;

  unselected.ssid = "UnselectedNet";
  unselected.encryption = ENC_TYPE_CCMP;
  WiFi.networks.push_back(unselected);

  FakeNetwork secure;

  secure.ssid = "SecureNet";
  secure.encryption = ENC_TYPE_CCMP;
  WiFi.networks.push_back(secure);

  accesspoints.add(0, false);
  accesspoints.add(1, false);
  accesspoints.select(1); // only SecureNet selected

  SSIDs ssids;

  ssids.cloneSelected(false);

  // cloneSelected() fills up to SSID_LIST_SIZE, split across the selected
  // access points (one here), so every clone comes from SecureNet.
  ASSERT_EQ(ssids.count(), SSID_LIST_SIZE);

  for (int i = 0; i < SSID_LIST_SIZE; i++) {
    EXPECT_EQ(ssids.getName(i).substring(0, 9), "SecureNet") << "clone " << i;
    EXPECT_TRUE(ssids.getWPA2(i)) << "clone " << i;
  }

  resetAccesspoints();
}

// ===== save and load ===== //

TEST(SSIDsPersistenceTest, SaveAndLoadRoundTripTheList) {
  LITTLEFS_MOCK_DECLARE(64, 8, 512, "");
  ASSERT_TRUE(LittleFS.begin());

  SSIDs ssids;

  ssids.add("alpha", false, 1, false);
  ssids.add("beta", true, 1, false);
  ssids.save(true);

  SSIDs reloaded;

  reloaded.load();

  ASSERT_EQ(reloaded.count(), 2);
  EXPECT_EQ(reloaded.getName(0), "alpha");
  EXPECT_FALSE(reloaded.getWPA2(0));
  EXPECT_EQ(reloaded.getName(1), "beta");
  EXPECT_TRUE(reloaded.getWPA2(1));

  LittleFS.end();
}

// ===== #46 pending rows ===== //

// SSIDs::load() parses the saved "random" key but never assigns it back to
// randomMode, so getRandom() is always false after a load, regardless of
// what was saved. Written for the correct behavior.
TEST(SSIDsPendingTest, LoadRestoresRandomMode) {
  GTEST_SKIP() << "Known bug #46";

  LITTLEFS_MOCK_DECLARE(64, 8, 512, "");
  ASSERT_TRUE(LittleFS.begin());

  SSIDs ssids;

  currentTime = 0;
  ssids.enableRandom(2000);
  ssids.save(true);

  SSIDs reloaded;

  reloaded.load();

  EXPECT_TRUE(reloaded.getRandom());

  LittleFS.end();
}

// SSIDs::cloneSelected() passes accesspoints.getEnc(i) != 0 as the wpa2
// flag; ENC_TYPE_NONE is 7 (not 0), so an open network is misclassified as
// WPA2. Written for the correct behavior.
TEST(SSIDsPendingTest, CloneSelectedDoesNotMarkAnOpenNetworkAsWpa2) {
  GTEST_SKIP() << "Known bug #46";

  resetAccesspoints();

  WiFi.networks.clear();

  FakeNetwork open;

  open.ssid = "OpenNet";
  open.encryption = ENC_TYPE_NONE;
  WiFi.networks.push_back(open);

  accesspoints.add(0, false);
  accesspoints.select(0);

  SSIDs ssids;

  ssids.cloneSelected(false);

  ASSERT_EQ(ssids.count(), SSID_LIST_SIZE);
  EXPECT_FALSE(ssids.getWPA2(0));

  resetAccesspoints();
}
