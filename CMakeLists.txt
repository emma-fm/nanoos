cmake_minimum_required(VERSION 3.30)

project(NanoOS 
    VERSION "0.0.1"
    LANGUAGES CXX ASM_NASM
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# ---------------------------------------
# ASSEMBLY CONFIGURATION
# ----------------------------------------
enable_language(ASM_NASM)
set(CMAKE_ASM_NASM_OBJECT_FORMAT elf32)
set(CMAKE_ASM_NASM_FLAGS "-f elf32")

# ---------------------------------------
# SUBDIRECTORIES
# ----------------------------------------
add_subdirectory(kernel/drivers/vga)
add_subdirectory(libc)

# ---------------------------------------
# BUILD OBJECT FILES
# ----------------------------------------
execute_process(
    COMMAND ${CMAKE_CXX_COMPILER}
            --print-file-name=crtbegin.o 
    OUTPUT_VARIABLE CRTBEGIN_OBJ 
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

execute_process(
    COMMAND ${CMAKE_CXX_COMPILER}
            --print-file-name=crtend.o
    OUTPUT_VARIABLE CRTEND_OBJ 
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

message(CRTBEGIN_OBJ="${CRTBEGIN_OBJ}")
message(CRTEND_OBJ="${CRTEND_OBJ}")

add_library(crti.o OBJECT
    kernel/arch/i686/crti.asm
)

add_library(crtn.o OBJECT
    kernel/arch/i686/crtn.asm
)

add_library(kernel.o OBJECT
    kernel/arch/i686/entry.asm
    kernel/core/kernel.cpp
)

target_include_directories(kernel.o PUBLIC
    ${CMAKE_SOURCE_DIR}/kernel
    ${CMAKE_SOURCE_DIR}/libc/include
)

target_compile_definitions(kernel.o
    PUBLIC NANOOS_PROJECT_VERSION="${CMAKE_PROJECT_VERSION}"
)

# ---------------------------------------
# KERNEL EXECUTABLE
# ----------------------------------------
add_executable(nanoos
    $<TARGET_OBJECTS:crti.o>
    ${CRTBEGIN_OBJ}
    $<TARGET_OBJECTS:kernel.o>
    ${CRTEND_OBJ}
    $<TARGET_OBJECTS:crtn.o>
)

target_link_libraries(nanoos PRIVATE
    libc
    vga_driver
)

target_link_options(nanoos PRIVATE
    -T ${CMAKE_SOURCE_DIR}/linker/linker.ld
    -nostdlib
)

# ---------------------------------------
# KERNEL ISO
# ----------------------------------------
find_program(GRUB_MKRESCUE_EXECUTABLE grub2-mkrescue REQUIRED)

set(ISO_ROOT ${CMAKE_BINARY_DIR}/iso)
set(ISO_FILE ${CMAKE_BINARY_DIR}/nanoos.iso)

add_custom_target(iso
    DEPENDS nanoos

    COMMAND ${CMAKE_COMMAND} -E rm -rf ${ISO_ROOT}

    COMMAND ${CMAKE_COMMAND} -E make_directory
        ${ISO_ROOT}/boot/grub
    
    COMMAND ${CMAKE_COMMAND} -E copy
        $<TARGET_FILE:nanoos>
        ${ISO_ROOT}/boot/nanoos
    
    COMMAND ${CMAKE_COMMAND} -E copy
        ${CMAKE_SOURCE_DIR}/boot/grub.cfg
        ${ISO_ROOT}/boot/grub/grub.cfg
    
    COMMAND ${GRUB_MKRESCUE_EXECUTABLE}
        -o ${ISO_FILE}
        ${ISO_ROOT}
    
    COMMENT "Building NanoOS bootable ISO"
)
