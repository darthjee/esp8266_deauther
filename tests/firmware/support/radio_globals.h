// The globals defined by radio_globals.cpp.
#pragma once

#include <vector>

#include "Attack.h"
#include "CLI.h"
#include "Scan.h"

extern Attack attack;
extern Scan scan;
extern CLI cli;

namespace fake {
  extern std::vector<String> cliInputs;  // every input of the fake CLI::exec()
}
