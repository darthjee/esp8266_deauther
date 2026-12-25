#include "scan_attack.h"

namespace fake {
    bool attackRunning = false;
    bool scanning      = false;
}

Attack::Attack() {}

bool Attack::isRunning() {
    return fake::attackRunning;
}

Scan::Scan() {}

bool Scan::isScanning() {
    return fake::scanning;
}

Attack attack;
Scan scan;
