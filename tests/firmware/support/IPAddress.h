// Stand-in for the core's `IPAddress.h`, which needs the lwIP headers that do
// not compile on the host. Only the four bytes of an IPv4 address are kept.
#pragma once

#include <stdint.h>

class IPAddress {
  public:
    IPAddress() = default;
    IPAddress(uint8_t a, uint8_t b, uint8_t c, uint8_t d) : _bytes{ a, b, c, d } {}

    uint8_t operator[](int index) const {
      return _bytes[index];
    }

  private:
    uint8_t _bytes[4] = { 0, 0, 0, 0 };
};
