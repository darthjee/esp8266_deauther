// The Wire members the screen drivers and DS3231.h need. Nothing is sent.
#include <Wire.h>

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
