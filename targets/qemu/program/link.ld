ENTRY(cnor_qemu_program_start)
PHDRS
{
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}
SECTIONS
{
    . = 0x40000000;
    .text ALIGN(4) : { KEEP(*(.text.start)) *(.text*) *(.rodata*) } :text
    . = ALIGN(4K);
    .data : { *(.data*) } :data
    .bss ALIGN(4) : { *(.bss*) *(COMMON) } :data
    /DISCARD/ : { *(.comment) *(.note*) *(.ARM.exidx*) *(.ARM.extab*) *(.eh_frame*) }
}
