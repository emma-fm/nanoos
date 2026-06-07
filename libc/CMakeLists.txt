add_library(libc
    string/strlen.cpp
    unistd/sleep.cpp
)

target_include_directories(libc PUBLIC
    ${CMAKE_SOURCE_DIR}/libc/include
)