// Prelude included before every translation unit (`-include`), replacing the
// `deauther:esp8266` package's `tests/host/common/mock.h`, which does not
// compile with recent C libraries (they already declare `strlcpy`/`strlcat`,
// which is what the package's own declaration breaks on).
#pragma once

#ifdef __cplusplus
// Include the host's STL before anything else: core definitions such as
// max() get in the way otherwise.
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#endif

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

// Exotic typedefs used by the SDK headers.
typedef uint8_t uint8;
typedef uint32_t uint32;

#define CORE_MOCK 1
#define ARDUINO 267
#define ESP8266 1
#define F_CPU 80000000

// Normally defined by the SDK's c_types.h, which nothing on the host build
// includes (PolledTimeout.h, pulled in by HardwareSerial.h for Serial,
// uses IRAM_ATTR directly). Placement in IRAM has no meaning on the host.
#define ICACHE_RAM_ATTR
#define IRAM_ATTR ICACHE_RAM_ATTR

#ifdef __cplusplus
extern "C" {
#endif
char *itoa(int val, char *s, int radix);
char *ltoa(long val, char *s, int radix);
int ets_printf(const char *fmt, ...) __attribute__((format(printf, 1, 2)));
#ifdef __cplusplus
}
#endif

#define os_printf_plus printf
#define ets_vsnprintf vsnprintf

#include <Arduino.h>

#undef abs
#undef round
#undef W_OK
