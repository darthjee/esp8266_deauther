// Stand-in for the SDK's `user_interface.h`, with only the two functions
// that `functions.h` calls. The firmware includes this file inside
// `extern "C"`, so it must not include any C++ header.
#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void wifi_set_channel(uint8_t channel);
void system_phy_set_max_tpw(uint8_t power);

#ifdef __cplusplus
}
#endif
