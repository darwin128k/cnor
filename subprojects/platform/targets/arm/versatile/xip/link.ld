OUTPUT_FORMAT(elf32-littlearm)
ENTRY(cnor_arm_versatile_xip_start)

MEMORY
{
    NOR (rx) : ORIGIN = 0x34000000, LENGTH = 64M
    RAM (rw) : ORIGIN = 0x00010000, LENGTH = 1M
}

PHDRS
{
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}

SECTIONS
{
    .text : ALIGN(4)
    {
        cnor_arm_versatile_xip_text_start = .;
        KEEP(*(.text.start))
        *(.text*)
        . = ALIGN(4);
        cnor_arm_versatile_xip_text_end = .;
    } > NOR :text
    .rodata : ALIGN(4) { *(.rodata*) } > NOR :text
    .xip_probe : ALIGN(4) { KEEP(*(.xip_probe)) } > NOR :text
    .data : ALIGN(4)
    {
        cnor_arm_versatile_xip_data_start = .;
        *(.data*)
        . = ALIGN(4);
        cnor_arm_versatile_xip_data_end = .;
    } > RAM AT> NOR :data
    cnor_arm_versatile_xip_data_load = LOADADDR(.data);
    .bss (NOLOAD) : ALIGN(4)
    {
        cnor_arm_versatile_xip_bss_start = .;
        *(.bss*) *(COMMON)
        . = ALIGN(4);
        cnor_arm_versatile_xip_bss_end = .;
    } > RAM :data
    cnor_arm_versatile_xip_stack_top = ORIGIN(RAM) + LENGTH(RAM);
    ASSERT(cnor_arm_versatile_xip_bss_end < cnor_arm_versatile_xip_stack_top - 4096, "XIP RAM exhausted")
    /DISCARD/ : { *(.comment) *(.note*) *(.ARM.exidx*) *(.ARM.extab*) }
}
