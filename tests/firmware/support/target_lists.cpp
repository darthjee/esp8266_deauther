// Defines the globals Names.cpp, SSIDs.cpp, Stations.cpp and Accesspoints.cpp
// share, as the sketch does. The tests use `extern` declarations, matching
// Names.h/SSIDs.h/Stations.h/Accesspoints.h themselves.
#include "Names.h"
#include "SSIDs.h"
#include "Stations.h"

Names names;
SSIDs ssids;
Accesspoints accesspoints;
Stations stations;
uint32_t currentTime = 0;

// Stations::add() reads the global `wifi_channel` for a new station's
// channel — missing from firmware-unit-tests.md's list of globals (see
// docs/agents/plans/88-test-names-ssids-and-stations-with-a-fake-wifi/
// firmware.md#notes). Unlike the others, functions.h already defines it
// (`uint8_t wifi_channel = 1;`), compiled once into functions_test.cpp's
// translation unit, which is always part of this executable; defining it
// again here would be a duplicate-symbol link error, so this file only
// relies on that existing definition through Stations.h's own `extern`.
