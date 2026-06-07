#pragma once

#include "drivers/vga/tty.hpp"
#include "multiboot.hpp"

// Sanity checks
#if defined(__linux__)
#error "This kernel is not meant to be compiled on a Linux system"
#endif
#if !defined(__i386__)
#error "Kernel must be compiled with a cross-compiler targeting i686-elf"
#endif

extern "C" {
void kernel_main(uint32_t magic_number, const multiboot_info* mbinfo);
}

void rainbow_write_to_terminal(VGA::Terminal& terminal, const char* str);
void print_multiboot_information(VGA::Terminal& terminal, const multiboot_info* mbinfo);