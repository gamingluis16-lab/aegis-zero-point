ENTRY(_aegis_el2_entry)
MEMORY {
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 32M
}
SECTIONS {
    . = ORIGIN(RAM);
    .text : {
        KEEP(*(.text.vectors))
        *(.text*)
    } > RAM
    .rodata : { *(.rodata*) } > RAM
    .data : { *(.data*) } > RAM
    .bss : {
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        __bss_end = .;
    } > RAM
    .stack (NOLOAD) : {
        . = ALIGN(16);
        __stack_limit = .;
        . += 256 * 64K;
        __stack_top = .;
    } > RAM
}
