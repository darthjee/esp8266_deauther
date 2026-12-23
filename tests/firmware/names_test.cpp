#include <gtest/gtest.h>

#include <LittleFS.h>
#include <littlefs_mock.h>

#include "Names.h"

namespace {

String macStr(int n) {
  char buf[18];

  snprintf(buf, sizeof(buf), "00:11:22:33:44:%02x", n);
  return String(buf);
}

}  // namespace

// ===== add ===== //

TEST(NamesAddTest, AddInsertsADeviceWithoutABssid) {
  Names names;

  names.add(macStr(1), "laptop", String(), 6, false, false);

  ASSERT_EQ(names.count(), 1);
  EXPECT_EQ(names.getMacStr(0), macStr(1));
  EXPECT_EQ(names.getName(0), "laptop");
  EXPECT_EQ(names.getCh(0), 6);
  EXPECT_FALSE(names.getSelected(0));
  EXPECT_FALSE(names.isStation(0));
  EXPECT_EQ(names.getBssidStr(0), "");
}

TEST(NamesAddTest, AddWithABssidMarksTheDeviceAsAStation) {
  Names names;

  names.add(macStr(1), "phone", macStr(2), 6, true, false);

  ASSERT_EQ(names.count(), 1);
  EXPECT_TRUE(names.isStation(0));
  EXPECT_EQ(names.getBssidStr(0), macStr(2));
  EXPECT_TRUE(names.getSelected(0));
}

TEST(NamesAddTest, AddTruncatesANameLongerThanTheMaximumLength) {
  Names names;

  String longName = "123456789012345678901234567890";  // way over NAME_MAX_LENGTH

  names.add(macStr(1), longName, String(), 1, false, false);

  ASSERT_EQ(names.count(), 1);
  EXPECT_EQ(names.getName(0).length(), static_cast<unsigned int>(NAME_MAX_LENGTH));
  EXPECT_EQ(names.getName(0), longName.substring(0, NAME_MAX_LENGTH));
}

TEST(NamesAddTest, AddWithAnInvalidMacIsSilentlyIgnored) {
  Names names;

  names.add(String("not-a-mac"), "ghost", String(), 1, false, false);

  EXPECT_EQ(names.count(), 0);
}

// ===== the 25-item limit ===== //

TEST(NamesLimitTest, AddBeyondTheLimitWithoutForceIsRejected) {
  Names names;

  for (int i = 0; i < NAME_LIST_SIZE; i++) {
    names.add(macStr(i), "dev", String(), 1, false, false);
  }
  ASSERT_EQ(names.count(), NAME_LIST_SIZE);

  names.add(macStr(NAME_LIST_SIZE), "overflow", String(), 1, false, false);

  EXPECT_EQ(names.count(), NAME_LIST_SIZE);

  uint8_t overflowMac[6];

  strToMac(macStr(NAME_LIST_SIZE), overflowMac);
  EXPECT_EQ(names.findID(overflowMac), -1);
}

TEST(NamesLimitTest, AddBeyondTheLimitWithForceDropsTheOldestEntry) {
  Names names;

  for (int i = 0; i < NAME_LIST_SIZE; i++) {
    names.add(macStr(i), "dev", String(), 1, false, false);
  }
  ASSERT_EQ(names.count(), NAME_LIST_SIZE);

  uint8_t oldestMac[6];

  strToMac(macStr(0), oldestMac);

  names.add(macStr(NAME_LIST_SIZE), "newcomer", String(), 1, false, true);

  EXPECT_EQ(names.count(), NAME_LIST_SIZE);
  EXPECT_EQ(names.findID(oldestMac), -1);
}

// ===== order by MAC address ===== //

TEST(NamesSortTest, EntriesAreOrderedByMacAddressAscending) {
  Names names;

  names.add(macStr(9), "c", String(), 1, false, false);
  names.add(macStr(1), "a", String(), 1, false, false);
  names.add(macStr(5), "b", String(), 1, false, false);

  ASSERT_EQ(names.count(), 3);
  EXPECT_EQ(names.getMacStr(0), macStr(1));
  EXPECT_EQ(names.getMacStr(1), macStr(5));
  EXPECT_EQ(names.getMacStr(2), macStr(9));
}

// ===== edit ===== //

TEST(NamesEditTest, SetNameChangesOnlyTheName) {
  Names names;

  names.add(macStr(1), "old", String(), 1, false, false);
  names.setName(0, "new");

  ASSERT_EQ(names.count(), 1);
  EXPECT_EQ(names.getName(0), "new");
  EXPECT_EQ(names.getMacStr(0), macStr(1));
}

TEST(NamesEditTest, SetMacChangesTheMacAndKeepsOtherFields) {
  Names names;

  names.add(macStr(1), "dev", String(), 3, true, false);
  names.setMac(0, macStr(2));

  ASSERT_EQ(names.count(), 1);
  EXPECT_EQ(names.getMacStr(0), macStr(2));
  EXPECT_EQ(names.getName(0), "dev");
  EXPECT_EQ(names.getCh(0), 3);
  EXPECT_TRUE(names.getSelected(0));
}

TEST(NamesEditTest, SetChChangesTheChannel) {
  Names names;

  names.add(macStr(1), "dev", String(), 1, false, false);
  names.setCh(0, 11);

  ASSERT_EQ(names.count(), 1);
  EXPECT_EQ(names.getCh(0), 11);
}

TEST(NamesEditTest, SetBSSIDChangesTheLinkedAccessPoint) {
  Names names;

  names.add(macStr(1), "dev", String(), 1, false, false);
  names.setBSSID(0, macStr(3));

  ASSERT_EQ(names.count(), 1);
  EXPECT_TRUE(names.isStation(0));
  EXPECT_EQ(names.getBssidStr(0), macStr(3));
}

TEST(NamesEditTest, ReplaceOverwritesEveryField) {
  Names names;

  names.add(macStr(1), "old", String(), 1, false, false);
  names.replace(0, macStr(2), "new", macStr(3), 9, true);

  ASSERT_EQ(names.count(), 1);
  EXPECT_EQ(names.getMacStr(0), macStr(2));
  EXPECT_EQ(names.getName(0), "new");
  EXPECT_EQ(names.getBssidStr(0), macStr(3));
  EXPECT_EQ(names.getCh(0), 9);
  EXPECT_TRUE(names.getSelected(0));
}

// ===== remove ===== //

TEST(NamesRemoveTest, RemoveDropsTheEntry) {
  Names names;

  names.add(macStr(1), "a", String(), 1, false, false);
  names.add(macStr(2), "b", String(), 1, false, false);
  names.remove(0);

  ASSERT_EQ(names.count(), 1);
  EXPECT_EQ(names.getName(0), "b");
}

// ===== select/deselect ===== //

TEST(NamesSelectTest, SelectAndDeselectByIndex) {
  Names names;

  names.add(macStr(1), "a", String(), 1, false, false);
  names.select(0);
  EXPECT_TRUE(names.getSelected(0));

  names.deselect(0);
  EXPECT_FALSE(names.getSelected(0));
}

TEST(NamesSelectTest, SelectAndDeselectByName) {
  Names names;

  names.add(macStr(1), "unique-name", String(), 1, false, false);
  names.select(String("unique-name"));
  EXPECT_TRUE(names.getSelected(0));

  names.deselect(String("unique-name"));
  EXPECT_FALSE(names.getSelected(0));
}

// ===== save and load ===== //

TEST(NamesPersistenceTest, SaveAndLoadRoundTripTheList) {
  LITTLEFS_MOCK_DECLARE(64, 8, 512, "");
  ASSERT_TRUE(LittleFS.begin());

  Names names;

  names.add(macStr(1), "alpha", String(), 4, false, false);
  names.add(macStr(2), "beta", macStr(3), 7, true, false);
  names.save(true);

  Names reloaded;

  reloaded.load();

  ASSERT_EQ(reloaded.count(), 2);
  EXPECT_EQ(reloaded.getMacStr(0), macStr(1));
  EXPECT_EQ(reloaded.getName(0), "alpha");
  EXPECT_EQ(reloaded.getCh(0), 4);
  EXPECT_FALSE(reloaded.getSelected(0));

  EXPECT_EQ(reloaded.getMacStr(1), macStr(2));
  EXPECT_EQ(reloaded.getName(1), "beta");
  EXPECT_EQ(reloaded.getBssidStr(1), macStr(3));
  EXPECT_EQ(reloaded.getCh(1), 7);

  LittleFS.end();
}

// ===== #43 pending row ===== //

// Names::replace() calls remove(num) before internal_add(); when macStr is
// invalid, internal_add(String, ...)'s strToMac() guard returns early, so
// the old entry is gone and nothing replaces it. Written for the correct
// behavior: the entry should survive unchanged.
TEST(NamesPendingTest, ReplaceWithAnInvalidMacLeavesTheEntryUnchanged) {
  GTEST_SKIP() << "Known bug #43";

  Names names;

  names.add(macStr(1), "keep-me", String(), 1, false, false);
  names.replace(0, "not-a-mac", "renamed", String(), 1, false);

  ASSERT_EQ(names.count(), 1);
  EXPECT_EQ(names.getMacStr(0), macStr(1));
  EXPECT_EQ(names.getName(0), "keep-me");
}
