// The OLEDDisplay members DisplayUI needs, which only record their calls. The
// screen drivers' inline display() is still compiled: with a geometry of 0x0 it
// reads no buffer and sends nothing.
#include "display_fakes.h"

namespace fake {
  Display display;
  uint32_t buttonClock = 0;
}  // namespace fake

OLEDDisplay::OLEDDisplay() {
  displayWidth  = 0;
  displayHeight = 0;
  buffer        = nullptr;
#ifdef OLEDDISPLAY_DOUBLE_BUFFER
  buffer_back = nullptr;
#endif
}

OLEDDisplay::~OLEDDisplay() {}

// Keeps the geometry at 0x0.
void OLEDDisplay::setGeometry(OLEDDISPLAY_GEOMETRY, uint16_t, uint16_t) {}

size_t OLEDDisplay::write(uint8_t) {
  return 0;
}

size_t OLEDDisplay::write(const char*) {
  return 0;
}

bool OLEDDisplay::init() {
  fake::display.inits++;
  return true;
}

void OLEDDisplay::setFont(const uint8_t* fontData) {
  fake::display.font = fontData;
}

void OLEDDisplay::setContrast(uint8_t contrast, uint8_t, uint8_t) {
  fake::display.contrast = contrast;
}

void OLEDDisplay::setTextAlignment(OLEDDISPLAY_TEXT_ALIGNMENT textAlignment) {
  fake::display.alignment = textAlignment;
}

void OLEDDisplay::flipScreenVertically() {
  fake::display.flips++;
}

void OLEDDisplay::clear() {
  fake::display.texts.clear();
  fake::display.lines.clear();
  fake::display.clears++;
}

void OLEDDisplay::displayOn() {
  fake::display.ons++;
}

void OLEDDisplay::displayOff() {
  fake::display.offs++;
}

void OLEDDisplay::drawString(int16_t x, int16_t y, String text) {
  fake::display.texts.push_back({ x, y, text.c_str(), fake::display.font, fake::display.alignment });
}

void OLEDDisplay::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1) {
  fake::display.lines.push_back({ x0, y0, x1, y1 });
}
