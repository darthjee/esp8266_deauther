// The fakes that only `cli_tests` needs: the screen, the reboot and the SDK
// functions that `sysinfo` reads.
#pragma once

#include <string>
#include <vector>

#include <Arduino.h>

#include "DisplayUI.h"

namespace fake {
  // Thrown by ESP.reset(), so that the test regains control.
  struct Reboot {};

  // Every DisplayUI call: "mode <number>", "on" or "off".
  extern std::vector<std::string> screen;

  extern uint32_t freeHeap;      // answer of system_get_free_heap_size()
  extern uint8_t softApMac[6];   // answer of wifi_get_macaddr(SOFTAP_IF)
  extern uint8_t stationMac[6];  // answer of wifi_get_macaddr(STATION_IF)
  extern std::vector<unsigned long> delays;  // every delay() in CLI.cpp

  // Resets the fakes above; reset() resets the radio ones.
  void resetCli();

  inline std::string screenMode(DISPLAY_MODE mode) {
    return "mode " + std::to_string(static_cast<int>(mode));
  }
}  // namespace fake
