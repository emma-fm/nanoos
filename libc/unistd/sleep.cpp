#include "unistd.h"

uint32_t sleep(uint32_t seconds) {
    const uint32_t clock_frequency = 10000000; // 100KHz (arbitrary placeholder)
    uint32_t       iters           = (clock_frequency * seconds);
    while (iters-- > 0) {
        __asm__ volatile("pause");
    }
    return 0;
}