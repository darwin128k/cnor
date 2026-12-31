OUTPUT_FORMAT(elf32-i386)
ENTRY(cnor_multiboot_start)

PHDRS
{
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}

SECTIONS
{
    . = 1M;
    cnor_image_start = .;
    .multiboot ALIGN(4) : { KEEP(*(.multiboot)) } :text
    .text ALIGN(16) : { *(.text*) } :text
    .rodata ALIGN(16) : { *(.rodata*) } :text
    . = ALIGN(4K);
    .data : { *(.data*) } :data
    .bss ALIGN(16) : { *(.bss*) *(COMMON) } :data
    cnor_image_end = .;
    /DISCARD/ : { *(.comment) *(.eh_frame*) *(.note*) }
}
