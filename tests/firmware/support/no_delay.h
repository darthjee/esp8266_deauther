// Force-included into CLI.cpp only, in `cli_tests`: delay() returns at once and
// is recorded, so that the loop of `rice` does not take over a minute.
#pragma once

#ifdef __cplusplus
#include <vector>

namespace fake {
  extern std::vector<unsigned long> delays;
}

#define delay(ms) fake::delays.push_back(ms)
#endif
