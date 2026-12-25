// The fake `CLI` of `radio_tests`: exec() only records its input.
#include "radio_globals.h"

CLI::CLI() {}

CLI::~CLI() {}

void CLI::exec(String input) {
  fake::cliInputs.push_back(input);
}
