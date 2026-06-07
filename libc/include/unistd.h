#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Causes the current thread to sleep `seconds` seconds. 
// Returns 0.
// NOTE: Implementation not libc-compliant and approximate timing.
uint32_t sleep(uint32_t seconds);

#ifdef __cplusplus
}
#endif

