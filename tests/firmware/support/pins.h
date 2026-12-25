// Stand-ins for pinMode(), digitalWrite(), analogWrite() and
// analogWriteRange(), which record their calls for the tests to inspect.
#pragma once

#include <vector>

#include <Arduino.h>

namespace pins {
    enum class Function { PIN_MODE, DIGITAL_WRITE, ANALOG_WRITE, ANALOG_WRITE_RANGE };

    struct Call {
        Function function;
        int      pin;   // -1 for analogWriteRange()
        int      value; // mode, level, duty or range
    };

    inline bool operator==(const Call& a, const Call& b) {
        return a.function == b.function && a.pin == b.pin && a.value == b.value;
    }

    // Every call since the last reset(), in order.
    const std::vector<Call>& calls();

    void reset();
}
