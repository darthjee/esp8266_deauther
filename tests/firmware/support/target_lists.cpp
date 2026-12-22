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

// Missing from firmware-unit-tests.md's list of globals (see
// docs/agents/plans/88-test-names-ssids-and-stations-with-a-fake-wifi/
// firmware.md#notes), but required to link Stations::add(), which reads it
// for a new station's channel.
uint8_t wifi_channel = 0;
