#include <gtest/gtest.h>

#include "EEPROMHelper.h"

namespace {

const int ADDRESS = 1;

class EEPROMHelperTest : public ::testing::Test {
  protected:
    void SetUp() override {
      EEPROM.clear();
    }
};

boot storedBoot() {
  boot stored;

  EEPROM.get(ADDRESS, stored);
  return stored;
}

void storeBootNum(uint8_t bootNum) {
  boot stored = { BOOT_MAGIC_NUM, bootNum };

  EEPROM.put(ADDRESS, stored);
}

}  // namespace

TEST_F(EEPROMHelperTest, SavedObjectsAreReadBackBetweenBeginAndEnd) {
  const uint32_t saved = 0xCAFEBABE;
  uint32_t loaded      = 0;

  EEPROMHelper::begin(4095);
  EEPROMHelper::saveObject(10, saved);
  EEPROMHelper::end();

  EEPROMHelper::begin(4095);
  EEPROMHelper::getObject(10, loaded);
  EEPROMHelper::end();

  EXPECT_EQ(loaded, saved);
  EXPECT_EQ(EEPROM.commits(), 1u);
}

TEST_F(EEPROMHelperTest, CheckBootNumFailsWithoutTheMagicNumber) {
  EXPECT_FALSE(EEPROMHelper::checkBootNum(ADDRESS));
  EXPECT_EQ(EEPROM.commits(), 0u);
}

TEST_F(EEPROMHelperTest, CheckBootNumCountsTheBootsBelowTheLimit) {
  storeBootNum(1);

  EXPECT_TRUE(EEPROMHelper::checkBootNum(ADDRESS));
  EXPECT_EQ(storedBoot().boot_num, 2u);

  EXPECT_TRUE(EEPROMHelper::checkBootNum(ADDRESS));
  EXPECT_EQ(storedBoot().boot_num, 3u);
  EXPECT_EQ(EEPROM.commits(), 2u);
}

TEST_F(EEPROMHelperTest, CheckBootNumFailsAtTheLimit) {
  storeBootNum(3);

  EXPECT_FALSE(EEPROMHelper::checkBootNum(ADDRESS));
  EXPECT_EQ(storedBoot().boot_num, 3u);
  EXPECT_EQ(EEPROM.commits(), 0u);
}

TEST_F(EEPROMHelperTest, ResetBootNumStartsCountingAgain) {
  storeBootNum(3);

  EEPROMHelper::resetBootNum(ADDRESS);

  EXPECT_EQ(storedBoot().magic_num, static_cast<unsigned int>(BOOT_MAGIC_NUM));
  EXPECT_EQ(storedBoot().boot_num, 1u);
  EXPECT_EQ(EEPROM.commits(), 1u);
  EXPECT_TRUE(EEPROMHelper::checkBootNum(ADDRESS));
}

TEST_F(EEPROMHelperTest, FormatZeroesOnlyTheGivenSize) {
  EEPROM.clear(0xAA);

  EEPROMHelper::format(100);

  EXPECT_EQ(EEPROM.read(0), 0);
  EXPECT_EQ(EEPROM.read(99), 0);
  EXPECT_EQ(EEPROM.read(100), 0xAA);
  EXPECT_EQ(EEPROM.commits(), 1u);
}
