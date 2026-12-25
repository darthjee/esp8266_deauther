#include "ESP8266WiFi.h"
#include "radio_fakes.h"
#include "user_interface.h"

#include <Esp.h>
#include <sys/time.h>

FakeWiFiScan WiFi;

namespace fake {
  Radio radio;
}

void wifi_set_channel(uint8_t channel) {
  fake::radio.channels.push_back(channel);
}

int wifi_send_pkt_freedom(uint8_t* buf, int len, bool sys_seq) {
  (void)sys_seq;

  const bool fails = fake::radio.sendFails && fake::radio.sendFails(fake::radio.frames.size());
  const uint8_t channel = fake::radio.channels.empty() ? 0 : fake::radio.channels.back();

  fake::radio.frames.push_back({ channel, std::vector<uint8_t>(buf, buf + len), !fails });
  return fails ? -1 : 0;
}

void wifi_promiscuous_enable(uint8_t promiscuous) {
  fake::radio.promiscuous.push_back(promiscuous != 0);
}

bool wifi_set_opmode(uint8_t opmode) {
  fake::radio.opmodes.push_back(opmode);
  return true;
}

bool wifi_set_macaddr(uint8_t if_index, uint8_t* macaddr) {
  fake::radio.macs.push_back({ if_index, std::vector<uint8_t>(macaddr, macaddr + 6) });
  return true;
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
