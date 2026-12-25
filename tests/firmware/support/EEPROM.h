// In-memory stand-in for the core's `EEPROM.h`. It is found before the
// package's `tests/host/common/EEPROM.h`, whose get()/put() ignore the
// address. The content is kept until a test calls clear().
#pragma once

#include <stddef.h>
#include <stdint.h>
#include <string.h>

class EEPROMClass {
  public:
    static constexpr size_t CAPACITY = 4096;

    // Kept across begin()/end(), as the flash sector is on the device.
    void begin(size_t size) {
      (void)size;
    }

    void end() {}

    uint8_t read(int address) {
      return inRange(address, 1) ? content[address] : 0;
    }

    void write(int address, uint8_t value) {
      if (inRange(address, 1)) content[address] = value;
    }

    bool commit() {
      ++commitCount;
      return true;
    }

    template<typename T>
    T& get(int address, T& t) {
      if (inRange(address, sizeof(T))) memcpy((void*)&t, content + address, sizeof(T));
      return t;
    }

    // EEPROMHelper::getObject() takes a const reference and still expects it
    // to be filled, as it is with the core's `EEPROMClass`.
    template<typename T>
    const T& get(int address, const T& t) {
      get(address, const_cast<T&>(t));
      return t;
    }

    template<typename T>
    const T& put(int address, const T& t) {
      if (inRange(address, sizeof(T))) memcpy(content + address, (const void*)&t, sizeof(T));
      return t;
    }

    // ===== Test controls ===== //

    // Fills the whole content and forgets the commits.
    void clear(uint8_t fill = 0) {
      memset(content, fill, CAPACITY);
      commitCount = 0;
    }

    unsigned commits() const {
      return commitCount;
    }

  private:
    uint8_t content[CAPACITY] = {};
    unsigned commitCount      = 0;

    static bool inRange(int address, size_t size) {
      return address >= 0 && static_cast<size_t>(address) + size <= CAPACITY;
    }
};

extern EEPROMClass EEPROM;
