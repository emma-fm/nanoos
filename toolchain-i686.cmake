set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_SYSTEM_PROCESSOR i686)

set(CMAKE_C_COMPILER i686-elf-gcc)
set(CMAKE_CXX_COMPILER i686-elf-g++)
set(CMAKE_ASM_NASM_COMPILER nasm)

set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

set(CMAKE_C_FLAGS "-ffreestanding -nostdlib -O2 -Wall -Wextra")
set(CMAKE_CXX_FLAGS "-ffreestanding -nostdlib -O2 -fno-exceptions -fno-rtti -Wall -Wextra")