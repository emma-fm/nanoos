/* Entry point is at entry.asm */
ENTRY(_start)

/* Define final executable object locations */
SECTIONS 
{
    /* Reserve 2MB of start offset */
    . = 2M; 

    /* Per multiboot specification, the header must be the earliest data. 
       The .text section itself can go next. */
    .text BLOCK(4K) : ALIGN(4K)
    {
        *(.multiboot)
        *(.text)
    }

    .rodata BLOCK(4K) : ALIGN(4K)
    {
        *(.rodata)
    }

    .data BLOCK(4K) : ALIGN(4K)
    {
        *(.data)
    }

    .bss BLOCK(4K) : ALIGN(4K)
    {
        *(COMMON)
        *(.bss)
    }
}

