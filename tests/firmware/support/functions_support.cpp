// Defines writeFile(), getRandomMac() and macValid(), which settings.cpp uses,
// for the LED test executables. `firmware_tests` gets them from
// functions_test.cpp instead: functions.h has no include guard and can only be
// included once per executable.
#include "language.h"
#include "oui.h"
#include "functions.h"
