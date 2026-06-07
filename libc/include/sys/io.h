#pragma once

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#if defined(__i386__)

    // Writes byte `val` into hardware port `port`
    inline void outb(uint16_t port, uint8_t val) {
        __asm__ volatile ( "outb %b0, %w1" : : "a"(val), "Nd"(port) : "memory");
    }

    // Reads byte of hardware port `port`
    inline uint8_t inb(uint16_t port) {
        uint8_t ret {0};
        __asm__ volatile ( "inb %w1, %b0"
                    : "=a"(ret)
                    : "Nd"(port)
                    : "memory");
        return ret;
    }

#endif

#ifdef __cplusplus
}
#endif