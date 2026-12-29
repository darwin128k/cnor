OUTPUT_FORMAT(elf32-littlearm)
ENTRY(cnor_arm_start)
PHDRS
{
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}
SECTIONS
{
    . = 0x10000;
    cnor_arm_image_start = .;
    .text ALIGN(4) : { KEEP(*(.text.start)) *(.text*) } :text
    .rodata ALIGN(4) : { *(.rodata*) } :text
    . = ALIGN(4K);
    .data : { *(.data*) } :data
    .bss ALIGN(8) :
    {
        cnor_arm_bss_start = .;
        *(.bss*) *(COMMON)
        . = ALIGN(16K);
        cnor_arm_page_directory = .;
        . += 16K;
        cnor_arm_page_tables = .;
        . += 8K;
        cnor_arm_page_tables_end = .;
        . = ALIGN(16K);
        cnor_arm_process_directory = .;
        . += 16K;
        cnor_arm_process_tables = .;
        . += 8K;
        cnor_arm_process_tables_end = .;
        . = ALIGN(8);
        cnor_arm_bss_end = .;
    } :data
    cnor_arm_image_end = .;
    /DISCARD/ : { *(.comment) *(.note*) *(.ARM.exidx*) *(.ARM.extab*) }
}
