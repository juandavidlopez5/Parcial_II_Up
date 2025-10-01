OUTPUT_FORMAT("elf32-littleriscv", "elf32-littleriscv", "elf32-littleriscv")
OUTPUT_ARCH(riscv)
ENTRY(_start)

MEMORY {
    ram (rwx) : ORIGIN = 0x80000000, LENGTH = 128M
}

SECTIONS {
    . = 0x80000000;

    .text : {
        *(.text .text.*)
    } > ram

    .rodata ALIGN(4) : {
        *(.rodata .rodata.*)
    } > ram

    .data ALIGN(4) : {
        *(.data .data.*)
    } > ram

    .sdata ALIGN(4) : {
        *(.sdata .sdata.*)
    } > ram

    .bss ALIGN(4) : {
        __bss_start__ = .;
        *(.bss .bss.*)
        *(COMMON)
        __bss_end__ = .;
    } > ram

    _end = .;
}
