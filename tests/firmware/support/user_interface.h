// Stand-in for the SDK's `user_interface.h`, with only the functions and
// constants that the compiled firmware sources use. What they are called with
// is read back through `radio_fakes.h`. The firmware includes this file
// inside `extern "C"`, so it must not include any C++ header.
#pragma once

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define STATION_MODE 0x01
#define STATION_IF   0x00
#define SOFTAP_IF    0x01

void wifi_set_channel(uint8_t channel);
int wifi_send_pkt_freedom(uint8_t* buf, int len, bool sys_seq);
void wifi_promiscuous_enable(uint8_t promiscuous);
bool wifi_set_opmode(uint8_t opmode);
bool wifi_set_macaddr(uint8_t if_index, uint8_t* macaddr);
void system_phy_set_max_tpw(uint8_t power);
uint32_t system_get_free_heap_size(void);                  // cli_fakes.cpp
bool wifi_get_macaddr(uint8_t if_index, uint8_t* macaddr);  // cli_fakes.cpp

#ifdef __cplusplus
}
#endif
