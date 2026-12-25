#include "pins.h"

#include <map>

namespace {
    std::vector<pins::Call> recorded;
    std::map<int, uint8_t> levels;
}

namespace pins {
    const std::vector<Call>& calls() {
        return recorded;
    }

    void setLevel(uint8_t pin, uint8_t level) {
        levels[pin] = level;
    }

    void reset() {
        recorded.clear();
        levels.clear();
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

int digitalRead(uint8_t pin) {
    const auto level = levels.find(pin);

    return level == levels.end() ? HIGH : level->second;
}
