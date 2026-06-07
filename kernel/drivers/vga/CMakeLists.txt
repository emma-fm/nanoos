add_library(vga_driver STATIC
    tty.cpp
)

target_link_libraries(vga_driver PRIVATE
    libc
)