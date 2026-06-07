This is a barebones toy OS for i686 architectures made to learn more about OS development.
It is loosely based on OSDev Wiki tutorial: https://wiki.osdev.org/Bare_Bones

# Current features
- Load kernel after bootloader passes control of CPU
- Basic terminal output in VGA Text Mode with printf() implementation
- Support for C++ global objects
- Skeleton for libc implementation, alongside a few basic functions

Currently, the OS boots and then shows an ASCII splash art alongside interesting multiboot information:

![NanoOS screenshot](./screenshot.png)

# Build
To build the OS you will need to:

1. Install all required packages:
(on Fedora) `gcc g++ make bison flex gmp-devel libmpc-devel mpfr-devel texinfo isl-devel build-essential cmake ninja grub2-tools xorriso qemu nasm`
2. Build the GDB and GCC cross-compilers: https://wiki.osdev.org/GCC_Cross-Compiler#The_Build
3. Then run:
```bash
cmake --preset default
cmake --build build --target iso
```
4. This will output a `.iso` file at `build/nanoos.iso` which can be booted afterwards on QEMU with: `qemu-system-i386 -cdrom build/nanoos.iso`
