#include "tty.hpp"

#include <string.h>
#include <sys/io.h>

// Sets the correct color for the VGA text mode entry by combining the
// foreground and background colors
static inline VGA::Color vga_entry_color(VGA::Color foreground, VGA::Color background) {
    return static_cast<VGA::Color>(static_cast<uint8_t>(foreground) |
                                   (static_cast<uint8_t>(background) << 4));
}

// Combines the character and color into a single 16-bit value for the VGA text
// mode buffer
static inline uint16_t vga_entry(unsigned char chr, VGA::Color color) {
    return static_cast<uint16_t>(chr) | (static_cast<uint16_t>(color) << 8);
}

namespace VGA {
    /** -------------------------------------------------------
        TERMINAL PUBLIC METHODS
    ------------------------------------------------------- **/
    
    // Creates and initializes a terminal in VGA Text Mode
    Terminal::Terminal() : color(vga_entry_color(Color::LIGHT_GREY, Color::BLACK)) {

        clear();
    }

    // Sets the current color for the terminal output
    void Terminal::set_color(Color foreground, Color background) {
        this->color = vga_entry_color(foreground, background);
    }

    // Write a single character to the terminal at the current position
    void Terminal::put_char(char c) {
        if (c == '\n') {
            this->column = VGA_WIDTH;
        } else {
            put_entry_at(c, this->color, this->column, this->row);
        }

        // Line jump if we reach the end of the line
        if (++this->column >= VGA_WIDTH) {
            this->column = 0;
            if (++this->row == VGA_HEIGHT) {
                scroll();
            }
        }
    }

    // Clears the terminal with the configured color
    void Terminal::clear() {
        for (size_t y = 0; y < VGA_HEIGHT; y++) {
            for (size_t x = 0; x < VGA_WIDTH; x++) {
                const size_t index = (y * VGA_WIDTH) + x;
                buffer[index]      = vga_entry(' ', color);
            }
        }
    }

    // Disables the VGA Text cursor
    void Terminal::disable_cursor() {
        if (!cursor_enabled) {
            return;
        }

        outb(0x3D4, 0x0A);
        outb(0x3D5, 0x20);

        this->cursor_enabled = false;
    }

    // Enables the VGA Text cursor with the specified start and end scanlines
    void Terminal::enable_cursor(uint8_t cursor_start, uint8_t cursor_end) {
        if (cursor_enabled) {
            return;
        }

        outb(0x3D4, 0x0A);
        outb(0x3D5, (inb(0x3D5) & 0xC0) | cursor_start);

        outb(0x3D4, 0x0B);
        outb(0x3D5, (inb(0x3D5) & 0xE0) | cursor_end);

        this->cursor_enabled = true;
    }

    /** -------------------------------------------------------
        TERMINAL PRIVATE METHODS
    ------------------------------------------------------- **/

    // Writes a character into a specific position in the buffer with the specified
    // color
    void Terminal::put_entry_at(char c, Color color, size_t x, size_t y) {
        const size_t index = (y * VGA_WIDTH) + x;
        buffer[index]      = vga_entry(c, color);
    }

    // Writes a string of a given size to the terminal
    void Terminal::write(const char* data, size_t size) {
        for (size_t i = 0; i < size; i++) {
            put_char(data[i]);
        }
    }

    // Writes a C-string into the terminal. Functionally the same as calling
    // `put_char` for each character
    void Terminal::write_string(const char* str) {
        write(str, strlen(str));
        set_cursor(column, row);
    }

    // Writes an unsigned integer number into the terminal in decimal format
    void Terminal::write_uint(uint32_t num) {
        if (num < 10) {
            put_char(num + 48);
        } else {
            write_uint(num / 10);
            write_uint(num % 10);
        }
        set_cursor(column, row);
    }

    // Scrolls the screen down, moving every line up one row. The cursor moves to
    // the new row.
    void Terminal::scroll() {
        // For each row starting from the 1st until the last, write its value into the
        // row above
        for (size_t y = 1; y < VGA_HEIGHT; y++) {
            for (size_t x = 0; x < VGA_WIDTH; x++) {
                const size_t oldpos = (y * VGA_WIDTH) + x;
                const size_t newpos = ((y - 1) * VGA_WIDTH) + x;
                buffer[newpos]      = buffer[oldpos];
            }
        }

        // Clear the last line
        for (size_t x = 0; x < VGA_WIDTH; x++) {
            put_entry_at(' ', this->color, x, VGA_HEIGHT - 1);
        }
        this->column = 0;
        this->row    = VGA_HEIGHT - 1;
        set_cursor(column, row);
    }

    // Sets an enabled cursor position to the specified row and column
    void Terminal::set_cursor(uint16_t x, uint16_t y) {
        if (!this->cursor_enabled) {
            return;
        }
        uint16_t pos = (y * VGA_WIDTH) + x;

        outb(0x3D4, 0x0F);
        outb(0x3D5, (uint8_t)(pos & 0xFF));
        outb(0x3D4, 0x0E);
        outb(0x3D5, (uint8_t)((pos >> 8) & 0xFF));
    }
} // namespace VGA