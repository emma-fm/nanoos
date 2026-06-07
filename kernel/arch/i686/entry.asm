; Constants for Multiboot
MBALIGN equ 1 << 0 ; Flag: Align modules on page boundaries
MEMINFO  equ  1 << 1 ; Flag: Must pass memory information to OS
MBFLAGS  equ  MBALIGN | MEMINFO
MAGIC    equ  0x1BADB002 ; Multiboot 1 magic number     
CHECKSUM equ -(MAGIC + MBFLAGS)

; Declare the Multiboot header
section .multiboot
align 4
	dd MAGIC
	dd MBFLAGS
	dd CHECKSUM

; Declare a 16 KiB stack for the kernel
; The stack grows downwards, so we start reserving space from the bottom
; And then create a symbol to the top of this reserved space
; Align to 16 bytes to satisfy System V ABI requirements for stack alignment
section .bss
align 16 
stack_bottom:
resb 16384
stack_top:

; Linker specifies _start as the entry point, so we define it here
; We reserve the necessary space for the start function 
section .text
global _start:function (_start.end - _start)
_start:
	; After the bootloader jumps to our kernel, we have the processor in 32-bit protected mode
	; with interrupts and paging disabled. The machine state is setup according to the Multiboot specification:
	; (https://www.gnu.org/software/grub/manual/multiboot/multiboot.html#Machine-state)

	; We set the stack pointer to the top of our reserved stack.
	; We have to do this in assembly because most programming languages cannot function without a stack.
	mov esp, stack_top

	; Note that the processor here isn't still fully initialized, some features are missing like floating point support or paging.
	; == RESERVE SPACE FOR KERNEL INITIALIZATION ==

	; Save multiboot data before calling _init
	push ebx
	push eax

	; First we call init for global constructors and then the kernel itself
	extern _init
	extern kernel_main
	call _init

	; Restore pushed multiboot data
	pop eax 
	pop ebx

	; Pass multiboot information to kernel_main
	push ebx
	push eax
	call kernel_main ; kernel_main(uint32_t magic_number, const multiboot_info *mbinfo)

	; If the kernel returns the system has nothing more to do so we halt the CPU infinitely.
	; cli disables interrupts and hlt halts until next interrupt (which shouldn't happen)
	; In case of a non-maskable interrupt, we jump again to the halt loop
	cli
.hang:	hlt
	jmp .hang
.end:
