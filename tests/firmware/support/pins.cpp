#include "pins.h"

namespace {
    std::vector<pins::Call> recorded;
}

namespace pins {
    const std::vector<Call>& calls() {
        return recorded;
    }

    void reset() {
        recorded.clear();
    }
}

void pinMode(uint8_t pin, uint8_t mode) {
    recorded.push_back({ pins::Function::PIN_MODE, pin, mode });
}

void digitalWrite(uint8_t pin, uint8_t val) {
    recorded.push_back({ pins::Function::DIGITAL_WRITE, pin, val });
}

void analogWrite(uint8_t pin, int val) {
    recorded.push_back({ pins::Function::ANALOG_WRITE, pin, val });
}

void analogWriteRange(uint32_t range) {
    recorded.push_back({ pins::Function::ANALOG_WRITE_RANGE, -1, static_cast<int>(range) });
}
