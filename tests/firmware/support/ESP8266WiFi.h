// Stand-in for the package's `ESP8266WiFi.h`. It provides the `ENC_TYPE_*`
// values the firmware compares against, and a fake `WiFi` object whose list
// of networks each test sets directly, instead of a real scan. The calls
// that would drive the radio are only recorded.
#pragma once

#include <vector>

#include <Arduino.h>
#include <IPAddress.h>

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

enum WiFiMode_t { WIFI_OFF = 0, WIFI_STA = 1, WIFI_AP = 2, WIFI_AP_STA = 3 };

struct FakeSoftAP {
  String ssid;
  String password;
  int channel;
  bool hidden;
};

struct FakeSoftAPConfig {
  IPAddress ip;
  IPAddress gateway;
  IPAddress netmask;
};

class FakeWiFiScan {
  public:
    std::vector<FakeNetwork> networks;

    // What scanComplete() answers: negative while the scan has not finished,
    // else the number of `networks` found.
    int8_t scanResult = -1;

    // Calls, in order.
    std::vector<WiFiMode_t> modes;
    std::vector<bool> scans;  // show_hidden of each scanNetworks(true, ...)
    std::vector<FakeSoftAPConfig> softAPConfigs;
    std::vector<FakeSoftAP> softAPs;
    std::vector<bool> persistentCalls;
    std::vector<bool> disconnects;  // wifioff of each disconnect()

    bool mode(WiFiMode_t m) {
      modes.push_back(m);
      return true;
    }

    int8_t scanNetworks(bool async, bool showHidden) {
      (void)async;
      scans.push_back(showHidden);
      return -1;
    }

    int8_t scanComplete() {
      return scanResult;
    }

    bool softAPConfig(IPAddress ip, IPAddress gateway, IPAddress netmask) {
      softAPConfigs.push_back({ ip, gateway, netmask });
      return true;
    }

    bool softAP(const char* ssid, const char* password, int channel, int hidden) {
      softAPs.push_back({ String(ssid), String(password), channel, hidden != 0 });
      return true;
    }

    void persistent(bool value) {
      persistentCalls.push_back(value);
    }

    bool disconnect(bool wifiOff) {
      disconnects.push_back(wifiOff);
      return true;
    }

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
