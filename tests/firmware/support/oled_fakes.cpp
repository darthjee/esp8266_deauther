// Constructing DisplayUI constructs its screen driver, SSD1306Wire, whose
// inline members need OLEDDisplay and Wire (wire_fakes.cpp). Neither is ever
// used: the members that drive the screen are not called, so these stubs do
// nothing.
#include "DisplayUI.h"

OLEDDisplay::OLEDDisplay() {}

OLEDDisplay::~OLEDDisplay() {}

void OLEDDisplay::setGeometry(OLEDDISPLAY_GEOMETRY, uint16_t, uint16_t) {}

size_t OLEDDisplay::write(uint8_t) {
  return 0;
}

size_t OLEDDisplay::write(const char*) {
  return 0;
}
