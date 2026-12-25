// Constructing DisplayUI constructs its screen driver, SSD1306Wire, whose
// inline members need OLEDDisplay and Wire. Neither is ever used: the members
// that drive the screen are not called, so these stubs do nothing.
#include <Wire.h>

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

TwoWire::TwoWire() {}

void TwoWire::begin(int, int) {}

void TwoWire::setClock(uint32_t) {}

void TwoWire::beginTransmission(uint8_t) {}

uint8_t TwoWire::endTransmission() {
  return 0;
}

size_t TwoWire::write(uint8_t) {
  return 0;
}

size_t TwoWire::write(const uint8_t*, size_t) {
  return 0;
}

int TwoWire::available() {
  return 0;
}

int TwoWire::read() {
  return -1;
}

int TwoWire::peek() {
  return -1;
}

void TwoWire::flush() {}

TwoWire Wire;
