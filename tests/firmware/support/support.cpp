#include "ESP8266WiFi.h"
#include "user_interface.h"

#include <Esp.h>
#include <sys/time.h>

FakeWiFiScan WiFi;

void wifi_set_channel(uint8_t channel) {
  (void)channel;
}

void system_phy_set_max_tpw(uint8_t power) {
  (void)power;
}

// HardwareSerial.cpp (needed for functions.h's prnt()/prntln(), which print
// to Serial) pulls in PolledTimeout.h, whose cycle-counting time policy
// calls ESP.getCycleCount(). With CORE_MOCK defined (see prelude.h),
// Esp.h declares that method without defining it, so it needs a definition
// here, along with the `ESP` global itself. Nothing else on EspClass is
// used by this test binary.
EspClass ESP;

uint32_t EspClass::getCycleCount() {
  timeval t;

  gettimeofday(&t, NULL);
  return (((uint64_t)t.tv_sec) * 1000000 + t.tv_usec) * (F_CPU / 1000000);
}
