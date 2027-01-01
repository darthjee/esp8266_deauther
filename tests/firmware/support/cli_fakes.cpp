// Stand-ins for what CLI.cpp uses and the other sources do not provide: the
// sketch's `displayUI` and `autosaveTime`, ESP.reset() and two SDK functions.
// Of DisplayUI, only the members CLI.cpp calls are defined.
#include "cli_fakes.h"

#include <Esp.h>

#include "user_interface.h"

DisplayUI displayUI;
uint32_t autosaveTime = 0;

DisplayUI::DisplayUI() {}

DisplayUI::~DisplayUI() {}

void DisplayUI::setMode(DISPLAY_MODE newMode) {
  fake::screen.push_back(fake::screenMode(newMode));
}

void DisplayUI::on() {
  fake::screen.push_back("on");
}

void DisplayUI::off() {
  fake::screen.push_back("off");
}

void EspClass::reset() {
  throw fake::Reboot();
}

namespace fake {
  std::vector<std::string> screen;
  uint32_t freeHeap = 0;
  uint8_t softApMac[6];
  uint8_t stationMac[6];
  std::vector<unsigned long> delays;

  void resetCli() {
    const uint8_t ap[6]      = { 0x00, 0xaa, 0xbb, 0xcc, 0xdd, 0xa1 };
    const uint8_t station[6] = { 0x00, 0xaa, 0xbb, 0xcc, 0xdd, 0x51 };

    screen.clear();
    delays.clear();
    freeHeap = 40960;
    memcpy(softApMac, ap, 6);
    memcpy(stationMac, station, 6);
  }
}  // namespace fake

uint32_t system_get_free_heap_size(void) {
  return fake::freeHeap;
}

bool wifi_get_macaddr(uint8_t if_index, uint8_t* macaddr) {
  memcpy(macaddr, if_index == SOFTAP_IF ? fake::softApMac : fake::stationMac, 6);
  return true;
}
