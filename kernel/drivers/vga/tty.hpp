#pragma once

#include <stddef.h>
#include <stdint.h>

namespace VGA {
    enum class Color : uint8_t {
        BLACK         = 0,
        BLUE          = 1,
        GREEN         = 2,
        CYAN          = 3,
        RED           = 4,
        MAGENTA       = 5,
        BROWN         = 6,
        LIGHT_GREY    = 7,
        DARK_GREY     = 8,
        LIGHT_BLUE    = 9,
        LIGHT_GREEN   = 10,
        LIGHT_CYAN    = 11,
        LIGHT_RED     = 12,
        LIGHT_MAGENTA = 13,
        LIGHT_BROWN   = 14,
        WHITE         = 15,
    };

    class Terminal {
      public:
        Terminal();

        void set_color(Color foreground, Color background);
        void put_char(char c);
        void clear();
        void disable_cursor();
        void enable_cursor(uint8_t cursor_start, uint8_t cursor_end);

        // Prints a nonformatted string into the terminal
        void printf(const char* fmt) {
            this->write_string(fmt);
        }

        // Prints a string formatted according to `fmt`. Use `{}` for positional
        // arguments.
        template <typename T, typename... Types>
        void printf(const char* fmt, const T& first, const Types&... args) {
            while (*fmt != '\0') {
                if ((*fmt == '{') && (*(fmt + 1) == '}')) {
                    print_arg(first);

                    fmt += 2;
                    printf(fmt, args...);
                    return;
                }

                put_char(*fmt++);
            }
        }

      private:
        const static size_t   VGA_WIDTH{80};  // Standard VGA text mode width
        const static size_t   VGA_HEIGHT{25}; // Standard VGA text mode height
        const static uint32_t VGA_MEMORY_ADDRESS{
            0xB8000}; // Memory address for VGA text mode buffer

        size_t    row{0};
        size_t    column{0};
        Color     color;
        uint16_t* buffer{reinterpret_cast<uint16_t*>(VGA_MEMORY_ADDRESS)};
        bool      cursor_enabled{true};

        void put_entry_at(char c, Color color, size_t x, size_t y);
        void write(const char* data, size_t size);
        void write_string(const char* str);
        void write_uint(uint32_t num);
        void scroll();
        void set_cursor(uint16_t x, uint16_t y);

        void print_arg(uint32_t x) {
            write_uint(x);
        }
        void print_arg(const char* s) {
            write_string(s);
        }
    };
} // namespace VGA
