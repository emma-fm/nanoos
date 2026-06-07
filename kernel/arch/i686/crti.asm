section .init
global _init

; Will be executed at startup to run C++ global constructors
_init:
    push ebp
    mov ebp, esp

    ; crtbegin.o will enter constructors here
    ; global constructors are executed here 
    ; then crtend.o will close them afterwards

section .fini
global _fini

_fini:
    push ebp
    mov ebp, esp

    ; global destructors should be executed here
    ; should not happen in kernel code as it will never exit
