// The DS3231 members DisplayUI calls, on a clock that only moves when it is
// set. Empty on boards without RTC_DS3231.
#include "A_config.h"
#include "rtc_fakes.h"

namespace fake {
  Rtc rtc;
}  // namespace fake

#ifdef RTC_DS3231
#include "src/DS3231-1.0.3/DS3231.h"

DS3231::DS3231() {}

void DS3231::setClockMode(bool h12) {
  fake::rtc.clockModes.push_back(h12);
}

byte DS3231::getHour(bool& h12, bool& PM_time) {
  h12     = false;
  PM_time = false;
  return fake::rtc.hour;
}

byte DS3231::getMinute() {
  return fake::rtc.minute;
}

byte DS3231::getSecond() {
  return fake::rtc.second;
}

void DS3231::setHour(byte Hour) {
  fake::rtc.hour = Hour;
  fake::rtc.writes++;
}

void DS3231::setMinute(byte Minute) {
  fake::rtc.minute = Minute;
  fake::rtc.writes++;
}

void DS3231::setSecond(byte Second) {
  fake::rtc.second = Second;
  fake::rtc.writes++;
}
#endif
