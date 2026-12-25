// What the fake SDK functions were called with, and how they should answer.
// Nothing here touches a radio: frames are only copied into memory.
#pragma once

#include <functional>
#include <vector>

#include <Arduino.h>

namespace fake {
  struct Frame {
    uint8_t channel;             // channel set when the frame was sent
    std::vector<uint8_t> bytes;
    bool sent;                   // false when the fake was told to fail
  };

  struct MacAddr {
    uint8_t interface;
    std::vector<uint8_t> mac;
  };

  struct Radio {
    std::vector<Frame> frames;
    std::vector<uint8_t> channels;  // every wifi_set_channel() call
    uint8_t channel = 1;            // the last one set
    std::vector<bool> promiscuous;  // every wifi_promiscuous_enable() call
    std::vector<uint8_t> opmodes;
    std::vector<uint8_t> txPowers;  // every system_phy_set_max_tpw() call
    std::vector<MacAddr> macs;

    // Told the index of the frame being sent, true makes the send fail.
    std::function<bool(size_t)> sendFails;
  };

  extern Radio radio;

  // Resets every fake: `radio`, `WiFi` and, in `radio_tests`, the recorded
  // CLI input and the web, DNS and mDNS servers (radio_globals.cpp).
  void reset();
}  // namespace fake
