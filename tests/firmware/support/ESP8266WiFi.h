// Stand-in for the package's `ESP8266WiFi.h`. It provides the `ENC_TYPE_*`
// values the firmware compares against, and a fake `WiFi` object whose list
// of networks each test sets directly, instead of a real scan.
#pragma once

#include <vector>

#include <Arduino.h>

enum {
  ENC_TYPE_TKIP = 2,
  ENC_TYPE_CCMP = 4,
  ENC_TYPE_WEP  = 5,
  ENC_TYPE_NONE = 7,
  ENC_TYPE_AUTO = 8
};

struct FakeNetwork {
  String ssid;
  uint8_t bssid[6] = { 0, 0, 0, 0, 0, 0 };
  int32_t channel  = 0;
  int32_t rssi     = 0;
  uint8_t encryption = ENC_TYPE_NONE;
  bool hidden        = false;
};

class FakeWiFiScan {
  public:
    std::vector<FakeNetwork> networks;

    String SSID(uint8_t networkItem) {
      return networks[networkItem].ssid;
    }

    uint8_t* BSSID(uint8_t networkItem) {
      return networks[networkItem].bssid;
    }

    int32_t channel(uint8_t networkItem) {
      return networks[networkItem].channel;
    }

    int32_t RSSI(uint8_t networkItem) {
      return networks[networkItem].rssi;
    }

    uint8_t encryptionType(uint8_t networkItem) {
      return networks[networkItem].encryption;
    }

    bool isHidden(uint8_t networkItem) {
      return networks[networkItem].hidden;
    }
};

extern FakeWiFiScan WiFi;
