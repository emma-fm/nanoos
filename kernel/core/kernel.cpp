#include "kernel.hpp"

#include "core/multiboot.hpp"

static const char* KERNEL_SPLASH = ""
                                   " _______                       ________    _________\n"
                                   " \\      \\ _____    ____   ____ \\_____  \\  /   _____/\n"
                                   " /   |   \\\\__  \\  /    \\ /  _ \\ /   |   \\ \\_____  \\\n"
                                   "/    |    \\/ __ \\|   |  (  <_> )    |    \\/        \\\n"
                                   "\\____|__  (____  /___|  /\\____/\\_______  /_______  /\n"
                                   "        \\/     \\/     \\/               \\/        \\/\n";

extern "C" {

// Entry point of the kernel
void kernel_main(uint32_t magic_number, const multiboot_info* mbinfo) {
    VGA::Terminal terminal;

    rainbow_write_to_terminal(terminal, KERNEL_SPLASH);
    terminal.set_color(VGA::Color::LIGHT_GREY, VGA::Color::BLACK);

    terminal.printf("Welcome to NanoOS version {}.\n", NANOOS_PROJECT_VERSION);

    if (magic_number == MULTIBOOT_BOOTLOADER_MAGIC) {
        terminal.printf("Multiboot magic number OK.\n");
    } else {
        terminal.printf("ERROR! Wrong Multiboot magic number.\n");
    }

    print_multiboot_information(terminal, mbinfo);
    terminal.disable_cursor();

    while (true)
        ;
}
}

// Writes a string into the terminal with rainbow coloring
void rainbow_write_to_terminal(VGA::Terminal& terminal, const char* str) {
    uint32_t   line  = 0;
    VGA::Color color = VGA::Color::BLUE;
    uint32_t   iter  = 0;

    while (*str != '\0') {
        terminal.set_color(color, VGA::Color::BLACK);
        terminal.put_char(*str);

        if (*str == '\n') {
            line++;
            color = VGA::Color::BLUE;
            iter  = line;
        } else {
            iter++;
            if (iter > 5) {
                color = (color == VGA::Color::BROWN)
                            ? VGA::Color::BLUE
                            : static_cast<VGA::Color>(static_cast<uint8_t>(color) + 1);
                iter  = 0;
            }
        }

        str++;
    }
}

// Prints some interesting information from multiboot
void print_multiboot_information(VGA::Terminal& terminal, const multiboot_info* mbinfo) {
    terminal.printf("==== MULTIBOOT INFORMATION ====\n");
    terminal.printf("   - flags = {}\n", mbinfo->flags);
    if (get_flag(mbinfo->flags, 0)) {
        terminal.printf("   - mem_lower (KB): {}\n", mbinfo->mem_lower);
        terminal.printf("   - mem_upper (KB): {}\n", mbinfo->mem_upper);
    }
    if (get_flag(mbinfo->flags, 1)) {
        terminal.printf("   - boot_device: {}\n", mbinfo->boot_device);
    }
    if (get_flag(mbinfo->flags, 9)) {
        terminal.printf("   - boot_loader_name = {}\n",
                        reinterpret_cast<const char*>(mbinfo->boot_loader_name));
    }
}