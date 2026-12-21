#include "ESP8266WiFi.h"
#include "user_interface.h"

FakeWiFiScan WiFi;

void wifi_set_channel(uint8_t channel) {
  (void)channel;
}

void system_phy_set_max_tpw(uint8_t power) {
  (void)power;
}
