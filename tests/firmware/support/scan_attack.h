// Fakes the parts of `Attack` and `Scan` that led.cpp uses. The real headers
// are kept; scan_attack.cpp defines their members, driven by these flags, and
// the `attack` and `scan` globals.
#pragma once

#include "Attack.h"
#include "Scan.h"

extern Attack attack;
extern Scan scan;

namespace fake {
    extern bool attackRunning;
    extern bool scanning;
}
